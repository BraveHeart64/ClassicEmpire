#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <random>
#include <string>
#include <vector>
#include <array>
#include <queue>
#include <limits>
#include <cstdio>
#include <filesystem>
#include <unistd.h>
#include <sys/wait.h>
#include <limits.h>
#include <cerrno>
#include <fstream>
#include <iomanip>
#include <sstream>
constexpr int MW=64, MH=48, TW=64, TH=32;
constexpr int FULL_MOVE=3;
// movement measured in thirds, not floats
constexpr int PANEL=280;
enum Terrain  {
  Ocean,Grassland,Plains,Forest,Hills,Mountains
};
struct Tile  {
  Terrain terrain=Ocean;
  bool explored=false, road=false, river=false, irrigated=false, mined=false;
};
struct Unit  {
  int x=MW/2,y=MH/2,moves=FULL_MOVE;
  bool alive=true;
  bool fortified=false;
  bool sleeping=false;
  bool ordersDone=false;
  int kind=0;
  int hp=3,maxHp=3;
  uint64_t animStart=0;
  int fromX=MW/2,fromY=MH/2;
  bool attacking=false,hostile=false;
  bool veteran=false;
  int civilization=-1; // -1: player, 0..12: explicit cultural identity
  int homeX=-1,homeY=-1; // Caravan origin
  int improvement=0, improvementTurns=0; // 1 road, 2 irrigation, 3 mine
  int missionaryFaith=-1; // faith represented by a missionary, persisted in v16
};
struct Item  {
  const char* name;
  int cost;
  int tech;
  bool building;
};
static constexpr Item ITEMS[]= {
  {
    "Settlers",30,-1,false
  }, {
    "Warriors",10,-1,false
  }, {
    "Phalanx",20,0,false
  }, {
    "Archers",30,1,false
  }, {
    "Swordsmen",40,2,false
  }, {
    "Granary",60,-1,true
  }, {
    "Barracks",40,-1,true
  }, {
    "Temple",40,3,true
  }, {
    "Marketplace",80,13,true
  }, {
    "Library",80,18,true
  }, {
    "Aqueduct",100,17,true
  }, {
    "Colosseum",100,17,true
  }, {
    "Caravan",50,13,false
  }, {
    "War Elephants",60,5,false
  }, {
    "Wealth",0,-1,false
  }, {
    "Luxury",0,-1,false
  }, {
    "Science",0,-1,false
  }, {
    "Grand Bazaar",150,14,true // World wonder: Currency unlocks it.
  }, {
    "Knights",70,33,false // Chivalry unlocks mounted heavy troops.
  }, {
    "Pikemen",45,31,false // Feudalism unlocks anti-cavalry infantry.
  }, {
    "University",120,29,true
  }, {
    "Research Lab",180,23,true // Industrialization, plus University in this city
  }, {
    "Missionary",35,3,false // Mysticism, state faith, and matching temple
  }, {
    "City Walls",80,16,true // Masonry; prevents city-garrison combat population loss
  }, {
    "Prophet",50,4,false // Founds a religion in a city after unlocking its theology
  }, {"Trireme",40,35,false}, {"Caravel",60,36,false}, {"Chariot",35,25,false}, {"Horsemen",40,32,false}, {"Bank",120,21,true}
};
static constexpr int WEALTH_FOCUS=14, LUXURY_FOCUS=15, SCIENCE_FOCUS=16, BAZAAR_WONDER=17;
// The city production carousel contains only researched unit types.
// Keep this list separate from the fixed item IDs used by saves and combat.
static constexpr int MISSIONARY=22, CITY_WALLS=23, PROPHET=24, TRIREME=25, CARAVEL=26, CHARIOT=27, HORSEMEN=28;
static constexpr int CITY_UNIT_ITEMS[] = {0,1,2,3,4,12,13,18,19,MISSIONARY,PROPHET,TRIREME,CARAVEL,CHARIOT,HORSEMEN};
static constexpr int BANK=29;
static constexpr int CITY_BUILDING_ITEMS[] = {5,6,7,8,9,10,11,20,21,CITY_WALLS,BANK,14,15,16,17};
static bool isCityFocus(int production){return production>=WEALTH_FOCUS&&production<=SCIENCE_FOCUS;}
// First 12 ids preserved to keep unit and government references stable.
static constexpr const char* TECHS[]= {
  "Bronze Working","Warrior Code","Iron Working","Ceremonial Burial","Mysticism","Polytheism","Code of Laws","Monarchy","The Republic","Democracy","Communism","Fundamentalism","Alphabet","Trade","Currency","Pottery","Masonry","Construction","Writing","Literacy","Philosophy","Banking","Invention","Industrialization","Railroad","The Wheel","Engineering","Mathematics","Astronomy","University","Economics","Feudalism","Horseback Riding","Chivalry","Monotheism","Map Making","Navigation"
};
constexpr int TECH_COUNT=37;
// Two prerequisites per tech, as in the Freeciv classic ruleset.
// Some late-government dependencies are provisional pending the full ruleset import.
static constexpr int TECH_PREREQ[]= {
  -1,-1,0,-1,3,4,12,6,6,21,20,5,-1,14,0,-1,-1,16,12,18,19,13,26,24,25,-1,17,4,4,19,21,33,-1,19,5,12,35
};
static constexpr int TECH_PREREQ2[]= {
  -1,-1,1,-1,-1,-1,-1,-1,-1,22,23,-1,-1,18,-1,-1,-1,14,-1,-1,-1,8,19,21,17,-1,17,27,27,20,29,-1,-1,-1,-1,-1,-1
};
struct City  {
  int x,y,population=1,food=0,shields=0,trade=0,production=1;
  unsigned buildings=0;
  int farmers=1,scientists=0,taxCollectors=0;
  std::string name;
  int owner=-1; // -1 player, 0..12 AI civilization; independent of editable name
  std::vector<int> workedTiles;
  unsigned religions=0; // presence bits, synchronized with religionPercent
  // Percentage points per religion. Total is at most 100; remainder is secular.
  std::array<int,8> religionPercent{};
  unsigned sanctuaries=0; // one independent building per faith
  std::array<int,8> conversionProgress{}; // successful missionary actions per faith
  int sanctuaryReligion=-1; // faith selected when the sanctuary was constructed
  int unrestUntilTurn=0; // unrest caused by troops demolishing city improvements
  int plannedSanctuaryFaith=-1; // player-selected faith for the next temple
  int lastCompletedTurn=-1; // at most one completed project per city per turn
  int gamesTurns=0; // 15 turns of gold income after hosting games
  int gamesCooldown=0; // prevents continuous games
  int parentX=-1,parentY=-1; // original founding city; -1 means independent founding
  int foundedColonies=0; // lifetime successful settlements originating here
  std::vector<std::pair<int,int>> tradeDestinations; // persistent destination coordinates
};
enum Government  {
  Despotism,Monarchy,Republic,Democracy,Communism,Fundamentalism,Anarchy,DivineRight
};
static constexpr const char* GOVERNMENT_NAMES[]= {
  "Despotism","Monarchy","Republic","Democracy","Communism","Fundamentalism","Anarchy","Divine Right"
};
static constexpr int GOV_TECH[]= {
  -1,7,8,9,10,11,-1,7
};
class Game  {
  static constexpr const char* CIV_NAMES[13]={"Japan","America","Russia","China","Korea","India","Aztec","England","France","Germany","Spain","Brazil","El Salvador"};
  bool philosophyFirstClaimed=false; // global one-time first discovery reward
  bool philosophyBonusOpen=false;
  int philosophyBonusPage=0;
  bool conquestChoiceOpen=false;
  int conquestTechSource=-1; // defeated AI civ, pending until keep/raze decision
  bool conquestTechOpen=false;
  int conquestTechPage=0;

  int conquestChoiceX=-1,conquestChoiceY=-1;
  int pendingRazeX=-1,pendingRazeY=-1; // double-press R confirmation in city view
  int playerCivilization=0;
  int civilizationCursor=0;
  bool civilizationSelection=false;
  std::array<std::array<std::array<SDL_Texture*,16>,5>,13> culturalFrames{};


  SDL_Texture* elephantTexture=nullptr;
  SDL_Window* window=nullptr;
  SDL_Renderer* renderer=nullptr;
  std::filesystem::path videoDir,terrainDir;
  bool unitContextMenu=false;
  int contextUnit=-2;
  float contextX=0,contextY=0;
  std::array<SDL_Texture*,6> terrainTextures {
  };
  std::array<std::array<SDL_Texture*,3>,3> cityTextures {
  };
  std::array<std::array<SDL_Texture*,16>,29> upgradedFrames{};
  std::array<std::array<SDL_Texture*,16>,8> faithFrames{};
  std::array<SDL_Texture*,5> newUnitSprites{}; // trireme, caravan, chariot, horseman, knight
  std::array<SDL_Texture*,5> unitTextures {
  };
  std::array<std::array<SDL_Texture*,16>,5> unitFrames {
  };
  std::array<SDL_Texture*,22> itemTextures {
  };
  std::array<SDL_Texture*,TECH_COUNT> techTextures {
  };
  // In-window video: frame sequences extracted from the supplied MP4s at packaging time.
  // SDL3 alone does not decode MP4, so frames are loaded as ordinary BMP textures.
  static constexpr int FRAME_COUNT=8;
  static constexpr int ERA_COUNT=4;
  std::array<std::array<std::array<SDL_Texture*,FRAME_COUNT>,ERA_COUNT>,5> advisorFrames {
  };
  bool advisorPlaying=false;
  uint64_t advisorStart=0;




  std::vector<Tile> world=std::vector<Tile>(MW*MH);
  std::vector<City> cities;
  Unit settler;
  std::vector<Unit> army;
  int combatDefender=-2;
  bool combatPending=false;
  uint64_t combatStart=0;
  int combatAttacker=-2;
  int activeUnit=-1;
  // -1 selects starting settler; >=0 selects army index
  int turn=1;
  int selectedX=MW/2, selectedY=MH/2;
  int citySerial=1;
  int techPage=0;
  int techScrollX=0, techScrollY=0;
  int gold=20,tax=40,science=50,beakers=0,research=0;
  std::array<bool,TECH_COUNT> known {
  };
  int advisor=0;
  bool advisorScreen=false,researchScreen=false,taxScreen=false,governmentScreen=false;
  Government government=Despotism, pendingGovernment=Despotism;
  int anarchyTurns=0;
  std::string message="Welcome, ruler!";
  float cameraX=0,cameraY=0;
  bool running=true,cityScreen=false,cityViewMode=false;
  struct CompletionNotice {int x,y;std::string city,product;int item;};
  std::queue<CompletionNotice> completedProjects;
  // 30-second, skippable sprite-sheet wonder celebration (24 frames, 6 x 4).
  SDL_Texture* bazaarSpriteSheet=nullptr;
  bool bazaarMoviePlaying=false;
  uint64_t bazaarMovieStarted=0;
  static constexpr uint64_t BAZAAR_MOVIE_MS=30000;




  bool namingCity=false;
  std::string cityNameDraft;
  int garrisonPage=0;
  bool showAwayUnits=false;
  bool mainMenu=true;
  int menuSlot=1;
  bool fileMenuOpen=false;
  int requestedOpponents=1;
  int selectedImprovement=-1;
  int productionUnitScroll=0;
  int productionBuildingScroll=0;
  int aiCivilizations=0;
  // One shared treaty for the current AI opponents (individual treaties come later).
  std::array<bool,13> wars{}; // each AI civilization has its own treaty


  // Independent technology progress per cultural AI, even before full ownership/diplomacy refactor.
  std::array<std::array<bool,TECH_COUNT>,13> aiKnown{};
  std::array<int,13> aiBeakers{};
  std::array<int,13> aiResearch{};
  std::array<int,13> aiGold{};
  std::array<Government,13> aiGovernments{};
  std::array<int,13> aiStateReligions{};
  std::array<bool,13> contacted{};
  std::array<bool,13> embassies{};
  std::array<int,13> warSince{}; // 0 when not at war
  std::array<int,13> diplomaticTrust{}; // negative for aggression
  std::array<int,13> audienceCooldown{};
  bool diplomacyScreen=false;
  bool victoryDismissed=false;
  // Consecutive turns with a majority of cities following a non-state faith.
  std::array<int,14> faithPressureTurns{};
  std::array<int,14> faithPressureReligion{};
  int pendingFaithDemand=-1;
  bool faithDemandOpen=false;
  bool missionaryTargetOpen=false;
  int missionaryCityX=-1, missionaryCityY=-1;
  int missionaryTargetChoice=-1;
  int diplomaticCivilization=-1;
  int aiSettlementSerial=1;
  // -------------------------------------------------------------------------
  // RELIGION FOUNDING
  // -------------------------------------------------------------------------
  // Each religion can have only one founder across the entire game.
  // Founder ID: -1 = unclaimed, 0 = human, 1..13 = AI civilization + 1.
  // Polytheism unlocks the two mythologies; Monotheism unlocks the three
  // Abrahamic faiths. Discovering the technology does NOT consume all choices.
  static constexpr int RELIGION_COUNT = 8;
  static constexpr const char* RELIGION_NAMES[RELIGION_COUNT] = {
    "Greek Mythology", "Aztec Mythology", "Judaism", "Christianity", "Islam", "Hinduism", "Shinto", "Buddhism"
  };
  std::array<int,RELIGION_COUNT> religionFounders{};
  std::array<int,RELIGION_COUNT> holyX{};
  std::array<int,RELIGION_COUNT> holyY{};
  int stateReligion = -1;
  bool religionScreen = false;
  std::array<int,14> pendingProphetFaith{}; // -1 = none; owner 0 player, 1..13 AI
  int religionChoiceTech = -1; // 4 Mysticism, 5 Polytheism, 34 Monotheism









  // Every AI civilization independently gets one founding opportunity for
  // each of the two technologies. Other civilizations can still found the
  // remaining faiths after the first religion in that group is claimed.


  // An AI may found at most one religion per technology. This also handles
  // the case where it discovered the technology before founding its first city.




  std::vector<City> aiCities;
  // Save slots are kept beside the executable in the "saves" directory.
  std::filesystem::path saveDir="saves";
  std::mt19937 rng {
    42
  };
  // Mutable access for terrain updates (roads, irrigation, exploration).


  // Read-only access for const game operations such as AI pathfinding.









  // Civ II's 21-tile city radius: a 5x5 square without the four corners.


  struct Yield  {
    int food=0,shields=0,trade=0;
  };

  // One citizen is drafted when a military unit is trained. Each living
  // military unit requires one citizen of support; excess causes unrest.






  // Expansion pressure is based on colonies still held by the same civilization.
  // Conquest/destruction removes a colony from the count automatically.



  // Active settlers consume food from their original home city until founding.





    // Early-game happiness: temples make two unhappy citizens content.
  // A simplified city disorder model, rather than the full Freeciv ruleset.


  // Layout the dependency graph in columns, one row per technology.
  // Existing technology IDs stay unchanged for unit/building unlocks.










  // Civ-II-like final-move rule: a positive fractional remainder permits one legal
  // move to ordinary terrain, which then exhausts the unit's remaining movement.




  // A short-lived, independent SDL window for battle presentation.
  // Textures are created for its renderer because SDL textures cannot be shared
  // between renderers. Combat damage is resolved after the animation closes.

  // Conquest transfers the existing city object, preserving its improvements,
  // population, food and production. Only military units may capture cities.

















  // Temple is the internal building ID (7). Its visible name and eligibility
  // depend on the religions present in the individual city.
  // The five faiths share the same cost, building slot and happiness effects.











  // Civ II-inspired shield upkeep. Each surviving player unit belongs to exactly
  // one supporting city (nearest city until explicit home-city orders are added).
  // This avoids charging the same unit to multiple nearby cities.


  // Civ-inspired rush buying: spend treasury gold to finish the selected item immediately.
  // Only the uncompleted shields are purchased; starting a unit from zero costs extra.


  // Maintenance costs apply to completed improvements, not projects in progress.
  // Index matches ITEMS. Religious buildings remain affordable in small towns.







  // An existing unit is retired, never erased: indices referenced by UI remain stable.




  // Plain-text, versioned save format. Read into temporary objects before committing.



  // Breadth-first search over traversable land. Unlike greedy diagonal
  // movement, this can navigate around bays, mountain-sized oceans and peninsulas.
  // Returns the first step of the shortest route, or the best reachable approach
  // if the target is on a disconnected landmass.
  // Settler-specific BFS: every living unit (including friendly units and
  // the human Settler) blocks movement. A blocked goal is NEVER traversable.
  // A failed route returns the start, so callers can try another site.


  // AI research and expansion continue during peace; combat is handled separately.







  // Distinctive, original vector symbols drawn with SDL primitives. No font or image
  // dependency; city faiths are displayed even if the font lacks Unicode glyphs.








  // A city may follow multiple faiths. Until individual citizen faiths are modeled,
  // distribute its population evenly across religions present in that city.











  // Feature modules. These are method definitions included within Game.
  #include "modules/ai_diplomacy.inc"
  #include "modules/cities_economy.inc"
  #include "modules/game_core.inc"
  #include "modules/persistence_menus.inc"
  #include "modules/religion.inc"
  #include "modules/render_ui.inc"
  #include "modules/research_government.inc"
  #include "modules/units_combat.inc"

};
int main() {
  Game g;
  if(!g.init())return 1;
  g.run();
  return 0;
}
