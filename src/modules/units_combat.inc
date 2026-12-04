// Classic Empire: units combat methods
// Included inside class Game by main.cpp.

  SDL_Texture* unitSprite(int kind,int frame,const Unit* unit=nullptr) const {
    frame=std::clamp(frame,0,15);
    if(kind==MISSIONARY && unit && unit->missionaryFaith>=0 && unit->missionaryFaith<8 && faithFrames[unit->missionaryFaith][frame])
      return faithFrames[unit->missionaryFaith][frame];
    if(kind>=0&&kind<29&&upgradedFrames[kind][frame])return upgradedFrames[kind][frame];

    // Dedicated map sprites for the five previously missing unit types.
    int newIndex=kind==TRIREME?0:kind==12?1:kind==CHARIOT?2:
                 kind==HORSEMEN?3:kind==18?4:-1;
    if(newIndex>=0&&newUnitSprites[newIndex])return newUnitSprites[newIndex];
    if(kind==13)return elephantTexture;
    // Until dedicated medieval art is available, use culturally matched
    // sword/infantry frames as a visual placeholder.
    if(kind==CHARIOT||kind==HORSEMEN)kind=3; // temporary mounted unit artwork
    if(kind==18)kind=4; // Knight / Japanese Samurai
    if(kind==19)kind=2; // Pikeman
    if(kind==TRIREME||kind==CARAVEL)kind=12; // placeholder until ship art is supplied
    if(kind==MISSIONARY||kind==PROPHET)kind=1; // temporary religious unit sprite
    kind=std::clamp(kind,0,4);frame=std::clamp(frame,0,15);
    int civ=unit&&unit->civilization>=0?unit->civilization:playerCivilization;
    if(civ>=0&&civ<13&&culturalFrames[civ][kind][frame])return culturalFrames[civ][kind][frame];
    return unitFrames[kind][frame];
  }

  std::string unitDisplayName(int kind,int civ=-1) const {
    if(kind==18 && (civ>=0?civ:playerCivilization)==0)return "Samurai";
    return ITEMS[kind].name;
  }

  static int unitMoveAllowance(int kind){
    return kind==TRIREME?3:kind==CARAVEL?4:(kind==MISSIONARY||kind==PROPHET)?3:(kind==CHARIOT||kind==HORSEMEN||kind==13)?2:1;
  }
  static int unitAttackPower(int kind){
    if(kind==CHARIOT||kind==HORSEMEN)return 2;
    if(kind==TRIREME)return 1;
    if(kind==CARAVEL)return 2;
    if(kind==18)return 5; // Heavy cavalry / Samurai
    if(kind==19)return 2; // Pike formation
    return kind==13?4:kind==4?3:kind==3?2:1;
  }
  static int unitDefensePower(int kind,int attackerKind){
    if(kind==CHARIOT||kind==HORSEMEN)return 1;
    if(kind==4)return 2;
    if(kind==TRIREME)return 1;
    if(kind==CARAVEL)return 2;
    if(kind==19)return attackerKind==18?7:3; // Pikemen counter Knights
    if(kind==18)return 3;
    return kind==13?2:kind==2?2:1;
  }

  int governmentCombatBonus(const Unit& u) const {
    if(!militaryUnit(u))return 0;
    const Government gov=u.hostile&&u.civilization>=0&&u.civilization<13?aiGovernments[u.civilization]:government;
    return gov==Fundamentalism?1:0;
  }

  // Additive terrain defense: applies equally to player and AI defenders.
  // Water, grassland and plains provide no bonus; mountains give +2.
  int terrainDefenseBonus(int x,int y) const {
    if(!valid(x,y))return 0;
    switch(at(x,y).terrain){
      case Mountains:return 2;
      case Hills:return 1;
      case Forest:return 1;
      default:return 0;
    }
  }

  static bool civilianUnit(const Unit& u) {
    return u.kind==0 || u.kind==12 || u.kind==MISSIONARY || u.kind==PROPHET;
  }
  static bool militaryUnit(const Unit& u) { return !civilianUnit(u); }
  // Escorting is based on occupying the SAME tile, not adjacency. The
  // escort fights first; civilians are only captured when none remains.
  Unit* protectingEscort(const Unit& target) {
    for(Unit& guard:army)
      if(guard.alive && &guard!=&target && guard.hostile==target.hostile &&
         (!guard.hostile || guard.civilization==target.civilization) &&
         militaryUnit(guard) && guard.x==target.x && guard.y==target.y)
        return &guard;
    return nullptr;
  }

  // Only a military unit killed while physically defending a city can cause
  // a civilian casualty. City Walls protect its population completely.
  // Units lost in the field, even if supported by a city, do not affect it.
  // This checks the fallen unit's CURRENT tile and owner, not its home city.
  void recordMilitaryCasualty(const Unit& fallen) {
    if(!militaryUnit(fallen))return;
    auto& owned=fallen.hostile?aiCities:cities;
    for(City& city:owned) {
      if(city.x!=fallen.x||city.y!=fallen.y)continue;
      if(fallen.hostile&&aiOwnerOfCity(city)!=fallen.civilization)continue;
      if(!fallen.hostile&&city.owner!=fallen.civilization)continue;
      if(city.buildings&(1u<<CITY_WALLS))return;
      city.population=std::max(1,city.population-1);
      city.farmers=std::min(city.farmers,city.population);
      return;
    }
  }


  int activeColonies(const City& parent,bool ai,int civ=-1) const {
    // Permanent lifetime count: lost/captured/razed colonies do not lower it.
    // Active Settlers reserve an additional slot until they found a city.
    int count=parent.foundedColonies;
    for(const Unit& u:army)
      if(u.alive&&u.kind==0&&u.homeX==parent.x&&u.homeY==parent.y&&
         u.hostile==ai&&(!ai||u.civilization==civ))++count;
    if(!ai&&settler.alive&&settler.homeX==parent.x&&settler.homeY==parent.y)
      ++count;
    return count;
  }

  Unit* active() {
    if(activeUnit==-1)return settler.alive?&settler:nullptr;
    return activeUnit>=0&&activeUnit<(int)army.size()&&army[activeUnit].alive?&army[activeUnit]:nullptr;
  }

  void selectUnitAt(int x,int y) {
    std::vector<int> candidates;
    if(settler.alive&&(settler.fortified||settler.sleeping||(settler.moves>0&&!settler.ordersDone))&&settler.x==x&&settler.y==y)candidates.push_back(-1);
    for(int i=0;i<(int)army.size();++i)if(army[i].alive&&!army[i].hostile&&(army[i].fortified||army[i].sleeping||(army[i].moves>0&&!army[i].ordersDone))&&army[i].x==x&&army[i].y==y)candidates.push_back(i);
    if(candidates.empty())return;
    auto it=std::find(candidates.begin(),candidates.end(),activeUnit);
    activeUnit=(it==candidates.end()||++it==candidates.end())?candidates.front():*it;
    selectedX=x;
    selectedY=y;
    updateTitle();
  }

  void cycleUnit() {
    selectNextReady();
  }

  void selectNextReady() {
    std::vector<int> ids;
    if(settler.alive&&!settler.fortified&&!settler.sleeping&&settler.moves>0&&!settler.ordersDone)ids.push_back(-1);
    for(int i=0;i<(int)army.size();++i) {
      const auto& a=army[i];
      if(a.alive&&!a.hostile&&!a.fortified&&!a.sleeping&&a.moves>0&&!a.ordersDone)ids.push_back(i);
    }
    if(ids.empty()) {
      activeUnit=-2;
      message="All available units finished. Press Enter to end turn.";
      updateTitle();
      return;
    }
    auto it=std::find(ids.begin(),ids.end(),activeUnit);
    activeUnit=(it==ids.end()||++it==ids.end())?ids.front():*it;
    Unit* next=active();
    if(!next)return;
    selectedX=next->x;
    selectedY=next->y;
    int w=1280,h=800;
    SDL_GetRenderOutputSize(renderer,&w,&h);
    centerOn(next->x,next->y,w,h);
    updateTitle();
  }

  void showCombatWindow(const Unit& attacker, const Unit& defender) {
    if(civilianUnit(attacker)||civilianUnit(defender))return;
    SDL_Window* battleWindow = SDL_CreateWindow("Classic Empire - Battle", 620, 320,
                                              SDL_WINDOW_ALWAYS_ON_TOP);
    if (!battleWindow) return;
    SDL_Renderer* battleRenderer = SDL_CreateRenderer(battleWindow, nullptr);
    if (!battleRenderer) {
      SDL_DestroyWindow(battleWindow);
      return;
    }
    auto loadFrame = [&](int kind, int frame) -> SDL_Texture* {
      char filename[64];
      std::snprintf(filename, sizeof(filename), "unit_%d_f%02d.bmp",
                    std::clamp(kind, 0, 28), frame);
      const auto upgradedPath=videoDir.parent_path()/"units"/"v4055"/filename;
      SDL_Surface* upgraded=SDL_LoadBMP(upgradedPath.string().c_str());
      if(upgraded){
        SDL_Texture* t=SDL_CreateTextureFromSurface(battleRenderer,upgraded);
        SDL_DestroySurface(upgraded);
        if(t){SDL_SetTextureScaleMode(t,SDL_SCALEMODE_NEAREST);return t;}
      }
      const auto path = videoDir.parent_path() / "units" / filename;
      SDL_Surface* surface = SDL_LoadBMP(path.string().c_str());
      if (!surface) return nullptr;
      SDL_SetSurfaceColorKey(surface, true, SDL_MapSurfaceRGB(surface, 255, 0, 255));
      SDL_Texture* texture = SDL_CreateTextureFromSurface(battleRenderer, surface);
      SDL_DestroySurface(surface);
      if (texture) SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
      return texture;
    };
    std::array<SDL_Texture*, 4> attackerFrames{};
    std::array<SDL_Texture*, 4> defenderFrames{};
    for (int i = 0; i < 4; ++i) {
      attackerFrames[i] = loadFrame(attacker.kind, 8 + i);
      defenderFrames[i] = loadFrame(defender.kind, 8 + i);
    }
    const uint64_t start = SDL_GetTicks();
    bool keepPlaying = true;
    while (keepPlaying && SDL_GetTicks() - start < 1500) {
      SDL_Event event;
      while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
          keepPlaying = false;
          running = false;
        } else if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED &&
                   event.window.windowID == SDL_GetWindowID(battleWindow)) {
          keepPlaying = false;
        }
      }
      const uint64_t elapsed = SDL_GetTicks() - start;
      const int frame = static_cast<int>((elapsed / 150) % 4);
      const float swing = std::sin(static_cast<float>(elapsed) * 0.014f) * 24.0f;
      SDL_SetRenderDrawColor(battleRenderer, 16, 23, 35, 255);
      SDL_RenderClear(battleRenderer);
      SDL_SetRenderDrawColor(battleRenderer, 49, 62, 71, 255);
      SDL_FRect ground{20, 238, 580, 38};
      SDL_RenderFillRect(battleRenderer, &ground);
      SDL_FRect left{145 + swing, 82, 110, 150};
      SDL_FRect right{355 - swing, 82, 110, 150};
      if (attackerFrames[frame]) SDL_RenderTexture(battleRenderer, attackerFrames[frame], nullptr, &left);
      if (defenderFrames[frame]) SDL_RenderTexture(battleRenderer, defenderFrames[frame], nullptr, &right);
      // Health bars show starting HP; damage is applied when the animation ends.
      SDL_SetRenderDrawColor(battleRenderer, 36, 40, 44, 255);
      SDL_FRect leftBar{95, 35, 180, 12}, rightBar{345, 35, 180, 12};
      SDL_RenderFillRect(battleRenderer, &leftBar);
      SDL_RenderFillRect(battleRenderer, &rightBar);
      SDL_SetRenderDrawColor(battleRenderer, 60, 211, 85, 255);
      SDL_FRect leftHP{95, 35, 180.f * attacker.hp / std::max(1, attacker.maxHp), 12};
      SDL_RenderFillRect(battleRenderer, &leftHP);
      SDL_SetRenderDrawColor(battleRenderer, 225, 74, 65, 255);
      SDL_FRect rightHP{345, 35, 180.f * defender.hp / std::max(1, defender.maxHp), 12};
      SDL_RenderFillRect(battleRenderer, &rightHP);
      SDL_RenderPresent(battleRenderer);
      SDL_Delay(16);
    }
    for (SDL_Texture* t : attackerFrames) if (t) SDL_DestroyTexture(t);
    for (SDL_Texture* t : defenderFrames) if (t) SDL_DestroyTexture(t);
    SDL_DestroyRenderer(battleRenderer);
    SDL_DestroyWindow(battleWindow);
  }

  void move(int dx,int dy) {
    Unit* u=active();
    if(!u||u->moves<=0)return;
    if(u->fortified) {
      message="Unit fortified: W to unfortify";
      return;
    }
    if(u->sleeping) {
      message="Unit sleeping: click it and press W to wake";
      return;
    }
    u->ordersDone=false;
    if(u->improvement){u->improvement=0;u->improvementTurns=0;message="Construction canceled";}
    int nx=u->x+dx,ny=u->y+dy;
    if(!valid(nx,ny))return;
    if(navalUnit(u->kind)) {
      if(at(nx,ny).terrain!=Ocean){message="Ships can travel only on ocean tiles";return;}
    } else if(at(nx,ny).terrain==Ocean){message="Land units cannot enter ocean";return;}
    // Military units may attack an undefended foreign city even during peace:
    // entering the city is a declaration of war on its actual civilization.
    // Settlers cannot conquer cities, and Caravans can trade only during peace.
    auto foreignCity=std::find_if(aiCities.begin(),aiCities.end(),
      [&](const City& c){return c.x==nx&&c.y==ny;});
    if(foreignCity!=aiCities.end()) {
      const int owner=aiOwnerOfCity(*foreignCity);
      if(u->kind==12) {
        if(atWarWith(owner))message="Cannot trade in an enemy city during war";
        // Caravans retain their existing peaceful city-entry behavior below.
        if(atWarWith(owner))return;
      } else if(u->kind==MISSIONARY){
        message="Missionaries cannot conquer cities. Use M to convert followers.";return;
      } else if(u->kind==0) {
        message="Settlers cannot conquer foreign cities";
        return;
      } else if(owner<0||owner>=13) {
        message="Cannot attack: foreign city's civilization is unknown";
        return;
      } else if(!atWarWith(owner)) {
        wars[owner]=true;
        message=std::string("War declared on ")+CIV_NAMES[owner]+"!";
      }
    }
    // Opposing units cannot occupy the same tile, even during a peace treaty.
    // During war, moving into an enemy starts a combat exchange instead.
    // Attack hostile unit; resolve one exchange. Defender's HP persists.
    for(int ei=0;ei<(int)army.size();++ei) {
      Unit& enemy=army[ei];
      if(!enemy.alive||!enemy.hostile||enemy.x!=nx||enemy.y!=ny)continue;
      if(civilianUnit(enemy) && protectingEscort(enemy))continue;
      if (!atWarWith(enemy.civilization)) {
        message="Peace treaty: cannot enter an opposing unit's tile";
        return;
      }
      if(u->kind==12||u->kind==MISSIONARY||u->kind==PROPHET){message="Civilian units cannot attack enemy units";return;}
      // An unescorted civilian never enters the battle window or rolls
      // combat dice; the attacker captures it immediately.
      if(civilianUnit(enemy)) {
        enemy.alive=false;enemy.hp=0;
        u->moves=0;u->ordersDone=true;
        message="Undefended enemy civilian captured!";
        updateTitle();selectNextReady();return;
      }
      showCombatWindow(*u, enemy);
      u->attacking=true;
      u->animStart=SDL_GetTicks();
      u->moves=0;
      u->ordersDone=true;
      // Veteran units hit reliably; Phalanx have defense 2 (attack 1).
      const int attackPower=unitAttackPower(u->kind)+(u->veteran?1:0)+governmentCombatBonus(*u);
      const int defensePower=unitDefensePower(enemy.kind,u->kind)+(enemy.veteran?1:0)+terrainDefenseBonus(enemy.x,enemy.y)+governmentCombatBonus(enemy);
      const bool hit=std::uniform_int_distribution<int>(1,attackPower+defensePower)(rng)<=attackPower;
      if(hit)--enemy.hp;
      if(enemy.hp<=0) {
        if(!u->veteran && std::uniform_int_distribution<int>(1,4)(rng)==1)u->veteran=true;
        enemy.hp=0;
        enemy.alive=false;
        recordMilitaryCasualty(enemy);
        message="Enemy defeated!";
      }
      else  {
        if(!hit)--u->hp;
        message="Battle: enemy HP "+std::to_string(enemy.hp)+"/"+std::to_string(enemy.maxHp)+", your HP "+std::to_string(std::max(0,u->hp));
        if(u->hp<=0) {
          u->hp=0;
          u->alive=false;
          recordMilitaryCasualty(*u);
          activeUnit=-2;
          message="Your unit was defeated!";
        }
      }
      updateTitle();
      selectNextReady();
      return;
    }
    // Do not move onto another civilization's occupied tile.
    // Friendly units may share city tiles as garrisons.
    u->fromX=u->x;
    u->fromY=u->y;
    u->animStart=SDL_GetTicks();
    u->attacking=false;
    int expense=cost(nx,ny);
    u->moves=std::max(0,u->moves-expense);
    u->x=nx;
    u->y=ny;
    if(u->kind!=12)captureCity(nx,ny,false,u->kind);
    selectedX=nx;
    selectedY=ny;
    reveal(nx,ny);
    if(u->moves==0) {
      u->ordersDone=true;
      updateTitle();
      selectNextReady();
    }
    else updateTitle();
  }

  void pillage() {
    Unit* u=active();
    if(!u||!u->alive||u->hostile||u->kind==0||u->kind==12||u->moves<=0||u->fortified||u->sleeping) {
      message="Select a ready military unit to pillage";return;
    }
    // Until independent ownership is implemented, AI cities define hostile territory.
    bool enemyTerritory=false;
    for(const City& c:aiCities)
      if(std::abs(c.x-u->x)<=2 && std::abs(c.y-u->y)<=2)enemyTerritory=true;
    if(!enemyTerritory) {
      message="Pillage requires war and enemy city territory";return;
    }
    Tile& t=at(u->x,u->y);
    if(t.road) {t.road=false;message="Enemy road pillaged";}
    else if(t.irrigated) {t.irrigated=false;message="Enemy irrigation pillaged";}
    else {message="No road or irrigation to pillage here";return;}
    u->moves=0;u->ordersDone=true;
    updateTitle();selectNextReady();
  }

  void irrigate(){beginImprovement(2);}

  void road(){beginImprovement(1);}

  void mine(){beginImprovement(3);}

  void sleepUnit() {
    Unit* u=active();
    if(!u) {
      message="No unit selected";
      return;
    }
    if(u->hostile||!u->alive)return;
    if(u->fortified) {
      message="Unfortify with F before sleeping";
      return;
    }
    if(u->sleeping) {
      u->sleeping=false;
      u->ordersDone=(u->moves<=0);
      message=u->moves>0?"Unit awakened: ready to move":"Unit awakened: movement available next turn";
      updateTitle();
      return;
    }
    u->sleeping=true;
    u->ordersDone=true;
    // Preserve remaining movement for same-turn wake-up.
    message=std::string(ITEMS[u->kind].name)+" sleeping (W to wake). Heals one HP per turn.";
    updateTitle();
    selectNextReady();
  }

  void fortify() {
    Unit* u=active();
    if(!u)return;
    if(u->fortified) {
      u->fortified=false;
      u->ordersDone=(u->moves==0);
      message="Unit unfortified";
      updateTitle();
      return;
    }
    if(u->sleeping) {
      message="Wake unit with H first";
      return;
    }
    if(u->kind==0) {
      message="Settlers cannot fortify";
      return;
    }
    u->fortified=true;
    u->ordersDone=true;
    u->moves=0;
    message=std::string(ITEMS[u->kind].name)+" fortified: click unit and W to unfortify";
    updateTitle();
    selectNextReady();
  }

  bool allUnitsDone()const {
    if(settler.alive&&!settler.fortified&&!settler.sleeping&&settler.moves>0&&!settler.ordersDone)return false;
    for(const auto& u:army)if(u.alive&&!u.hostile&&!u.fortified&&!u.sleeping&&u.moves>0&&!u.ordersDone)return false;
    return true;
  }

  void disbandUnit(int id) {
    Unit* unit=id==-1?&settler:(id>=0&&id<(int)army.size()?&army[id]:nullptr);
    if(!unit||!unit->alive||unit->hostile) {message="No friendly unit to disband";return;}
    std::string name=unitDisplayName(unit->kind,unit->civilization);
    // A unit can retire into ANY player-owned city on its current tile.
    // This also removes the unit from military upkeep and the empire-wide
    // troop-to-population unrest calculation immediately after disbanding.
    City* destination=cityAt(unit->x,unit->y);
    const bool rejoins=destination!=nullptr;
    std::string destinationName;
    if(rejoins) {
      ++destination->population;
      ++destination->farmers;
      destinationName=destination->name;
    }
    unit->alive=false;
    unit->ordersDone=true;
    unit->moves=0;
    if(activeUnit==id) {activeUnit=-2;selectNextReady();}
    message=rejoins ? name+" rejoined "+destinationName+" (+1 citizen; military unrest recalculated)" : name+" disbanded (no population returned)";
    updateTitle();
  }

  std::filesystem::path slotPath() const {
    return saveDir/("classic_empire_slot_"+std::to_string(menuSlot)+".sav");
  }
