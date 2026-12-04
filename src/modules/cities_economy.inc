// Classic Empire: cities economy methods
// Included inside class Game by main.cpp.

  bool inCityRadius(int dx,int dy)const {
    return std::abs(dx)<=2&&std::abs(dy)<=2&&!(std::abs(dx)==2&&std::abs(dy)==2);
  }

  Yield tileYield(int tx,int ty)const {
    if(!valid(tx,ty))return  {
    };
    const Tile& t=world[ty*MW+tx];
    Yield y;
    switch(t.terrain) {
      case Grassland:y.food=2;
      y.shields=1;
      break;
      case Plains:y.food=1;
      y.shields=1;
      break;
      case Forest:y.food=1;
      y.shields=2;
      break;
      case Hills:y.food=1;
      y.shields=2;
      break;
      case Mountains:y.shields=1;
      break;
      case Ocean:y.food=1;
      y.trade=2;
      break;
    }
    if(t.river)++y.trade;
    if(t.road)++y.trade;
    if(t.irrigated&&t.terrain!=Ocean)++y.food;
    if(t.mined&&t.terrain!=Ocean)y.shields+= (t.terrain==Hills||t.terrain==Mountains)?2:1;
    // Apply the Despotism/Anarchy penalty per tile, not to city-wide totals.
    if(government==Despotism||government==Anarchy) {
      if(y.food>=3)--y.food;
      if(y.shields>=3)--y.shields;
      if(y.trade>=3)--y.trade;
    }
    return y;
  }

  int activeSettlerFoodCost(const City& city,bool ai=false,int civ=-1) const {
    int cost=0;
    for(const Unit& u:army)if(u.alive&&u.kind==0&&u.hostile==ai&&
      u.homeX==city.x&&u.homeY==city.y&&(!ai||u.civilization==civ))++cost;
    return cost;
  }

  static void draftCitizen(City& c) {
    if(c.population<=1)return;
    --c.population;
    if(c.farmers>0)--c.farmers;
    else if(c.scientists>0)--c.scientists;
    else if(c.taxCollectors>0)--c.taxCollectors;
    c.food=std::min(c.food,10*c.population);
  }

  int unhappyCitizens(const City& city) const {
    const int naturallyUnhappy=std::max(0,city.population-2);
    const int templeRelief=(city.buildings&(1u<<7))?2:0;
    const int colosseumRelief=(city.buildings&(1u<<11))?3:0;
    // Empire-wide excess troops distribute unrest across cities in proportion
    // to population; each city receives at least one point if there is excess.
    const int excess=playerArmyExcess();
    const int unrest=excess==0?0:std::max(1,(excess*city.population+std::max(1,playerPopulation())-1)/std::max(1,playerPopulation()));
    const int luxuryRelief=city.production==LUXURY_FOCUS?city.population:0;
    const int demolitionUnrest=turn<city.unrestUntilTurn?city.population:0;
    return std::max(0,naturallyUnhappy+unrest+demolitionUnrest-templeRelief-colosseumRelief-luxuryRelief);
  }

  bool cityDisorder(const City& city) const {
    return unhappyCitizens(city)>city.population/2;
  }

  Yield cityYield(City& c) {
    // The city center is free; specialists do not work tiles.
    Yield total=tileYield(c.x,c.y);
    total.food=std::max(2,total.food);
    total.shields=std::max(1,total.shields);
    total.trade=std::max(1,total.trade);
    int slots=std::max(0,c.farmers);
    std::vector<int> validWork;
    for(int index:c.workedTiles) {
      int dx=index%5-2,dy=index/5-2;
      int tx=c.x+dx,ty=c.y+dy;
      if(!inCityRadius(dx,dy)||(dx==0&&dy==0)||!valid(tx,ty)||workedElsewhere(c,tx,ty))continue;
      if(std::find(validWork.begin(),validWork.end(),index)!=validWork.end())continue;
      if((int)validWork.size()<slots)validWork.push_back(index);
    }
    c.workedTiles=validWork;
    // Automatically assign spare workers to the best food-producing free tiles.
    while((int)c.workedTiles.size()<slots) {
      int best=-1,bestScore=-100000;
      for(int index=0;index<25;index++) {
        int dx=index%5-2,dy=index/5-2,tx=c.x+dx,ty=c.y+dy;
        if(!inCityRadius(dx,dy)||(dx==0&&dy==0)||!valid(tx,ty)||workedElsewhere(c,tx,ty))continue;
        if(std::find(c.workedTiles.begin(),c.workedTiles.end(),index)!=c.workedTiles.end())continue;
        Yield v=tileYield(tx,ty);
        int score=v.food*100+v.shields*12+v.trade*8;
        if(score>bestScore) {
          bestScore=score;
          best=index;
        }
      }
      if(best<0)break;
      c.workedTiles.push_back(best);
    }
    for(int index:c.workedTiles) {
      Yield y=tileYield(c.x+index%5-2,c.y+index/5-2);
      total.food+=y.food;
      total.shields+=y.shields;
      total.trade+=y.trade;
    }
    if(c.buildings&(1u<<5)) {
      total.food+=2+(int)c.workedTiles.size();
    }
    return total;
  }

  void toggleCityTile(City& c,int index) {
    int dx=index%5-2,dy=index/5-2,tx=c.x+dx,ty=c.y+dy;
    if(!inCityRadius(dx,dy)||(dx==0&&dy==0)||!valid(tx,ty)) {
      message="City center works automatically; corner tiles are unavailable";
      return;
    }
    if(workedElsewhere(c,tx,ty)) {
      message="Tile already assigned to another city";
      return;
    }
    auto it=std::find(c.workedTiles.begin(),c.workedTiles.end(),index);
    if(it!=c.workedTiles.end()) {
      c.workedTiles.erase(it);
      // Leave the worker unassigned until another tile is selected.
      // Automatic allocation on turn processing will fill vacancies.
      message="Worker removed from tile (auto-assigned next turn)";
    }
    else {
      if((int)c.workedTiles.size()>=c.farmers) {
        if(c.workedTiles.empty()) {
          message="No farmers available: reassign a specialist first";
          return;
        }
        c.workedTiles.erase(c.workedTiles.begin());
      }
      c.workedTiles.push_back(index);
      message="Citizen assigned to tile: irrigation and roads affect yields";
    }
    updateTitle();
  }

  int cityDistance(const City& c)const {
    return std::abs(c.x-MW/2)+std::abs(c.y-MH/2);
  }

  std::vector<int> conquestTechOptions(int defeatedCiv) const {
    std::vector<int> result;
    if(defeatedCiv<0||defeatedCiv>=13)return result;
    for(int tech=0;tech<TECH_COUNT;tech++)
      if(aiKnown[defeatedCiv][tech]&&!known[tech])result.push_back(tech);
    return result;
  }

  void finishConquestTech(int tech){
    const auto options=conquestTechOptions(conquestTechSource);
    if(std::find(options.begin(),options.end(),tech)==options.end())return;
    known[tech]=true;
    message=std::string("Captured knowledge: ")+TECHS[tech];
    conquestTechOpen=false;conquestTechSource=-1;conquestTechPage=0;
    // Religion founding remains a separate choice: stolen knowledge does not
    // automatically found a religion or transfer a holy city.
  }

  void offerConquestTech(){
    conquestTechOpen=!conquestTechOptions(conquestTechSource).empty();
    conquestTechPage=0;
    if(!conquestTechOpen)conquestTechSource=-1;
  }

  bool captureCity(int x,int y,bool byAi,int unitKind) {
    if(unitKind==0||unitKind==12)return false;
    auto& source=byAi?cities:aiCities;
    auto& destination=byAi?aiCities:cities;
    auto it=std::find_if(source.begin(),source.end(),[&](const City& c){return c.x==x&&c.y==y;});
    if(it==source.end())return false;
    if(!byAi&&!atWarWith(aiOwnerOfCity(*it)))return false;
    // No surviving opposing garrison may remain, including the starting settler.
    if(byAi && settler.alive && settler.x==x && settler.y==y)return false;
    for(const Unit& defender:army)
      if(defender.alive && defender.hostile!=byAi && defender.x==x && defender.y==y)return false;
    const int defeatedCiv=byAi?-1:aiOwnerOfCity(*it);
    City conquered=std::move(*it);
    source.erase(it);
    const std::string name=conquered.name;
    // Conquest does not inherit the defeated owner's expansion restrictions.
    // Losing this colony automatically frees one slot at its old parent.
    conquered.parentX=-1;
    conquered.parentY=-1;
    conquered.owner=byAi?-2:-1; // captured AI city owner is assigned below
    if(byAi){
      for(const Unit& attacker:army)if(attacker.alive&&attacker.hostile&&attacker.x==x&&attacker.y==y){conquered.owner=attacker.civilization;break;}
    }
    // AI takes one missing player technology; do this before transferring city.
    if(byAi){
      int attackerCiv=conquered.owner;
      if(attackerCiv>=0&&attackerCiv<13){
        int best=-1;
        for(int tech=0;tech<TECH_COUNT;tech++)
          if(known[tech]&&!aiKnown[attackerCiv][tech] &&
             (best<0||tech>best))best=tech;
        if(best>=0){aiKnown[attackerCiv][best]=true;
          if(aiResearch[attackerCiv]==best)aiResearch[attackerCiv]=-1;}
      }
    }else{
      conquestTechSource=conquestTechOptions(defeatedCiv).empty()?-1:defeatedCiv;
    }
    destination.push_back(std::move(conquered));
    if(!byAi){
      conquestChoiceOpen=true;
      conquestChoiceX=x;conquestChoiceY=y;
      selectedX=x;selectedY=y;
    }
    message=(byAi?"AI captured ":"You captured ")+name+"!";
    return true;
  }

  // Permanently remove a player-owned city. Captured cities can be razed too.
  // The tile becomes ordinary terrain and surviving units remain on the map.
  bool razeSelectedCity() {
    auto it=std::find_if(cities.begin(),cities.end(),[&](const City& c){
      return c.x==selectedX && c.y==selectedY && c.owner==-1;
    });
    if(it==cities.end()){message="You can only raze a city you control";return false;}
    const int x=it->x,y=it->y;
    const std::string name=it->name;
    // Child settlements no longer refer to a destroyed parent.
    for(City& other:cities)if(other.parentX==x&&other.parentY==y){other.parentX=-1;other.parentY=-1;}
    for(City& other:aiCities)if(other.parentX==x&&other.parentY==y){other.parentX=-1;other.parentY=-1;}
    // Units assigned to this city become independent of their former home.
    for(Unit& u:army)if(u.homeX==x&&u.homeY==y){u.homeX=-1;u.homeY=-1;}
    if(settler.homeX==x&&settler.homeY==y){settler.homeX=-1;settler.homeY=-1;}
    cities.erase(it);
    holyCityDestroyed(x,y,name);
    cityScreen=false;
    cityViewMode=false;
    pendingRazeX=pendingRazeY=-1;
    message="City razed: "+name+". All buildings and population were lost.";
    updateTitle();
    return true;
  }

  int caravanTradeValue(const City& c) const {
    return c.population>=10?4:(c.population>=5?2:1);
  }

  void establishTradeRoute() {
    Unit* u=active();
    if(!u||!u->alive||u->hostile||u->kind!=12||u->moves<=0) {
      message="Select an active Caravan and press T in a destination city";return;
    }
    City* origin=cityAt(u->homeX,u->homeY);
    if(!origin) {message="Caravan's home city no longer belongs to you";return;}
    if(origin->x==u->x&&origin->y==u->y) {message="Caravan must travel to another city";return;}
    City* destination=cityAt(u->x,u->y);
    if(!destination) {
      auto it=std::find_if(aiCities.begin(),aiCities.end(),[&](const City& c){return c.x==u->x&&c.y==u->y;});
      if(it!=aiCities.end()&&!atWarWith(aiOwnerOfCity(*it)))destination=&*it;
    }
    if(!destination) {message="Enter a friendly city or a peaceful foreign city to trade";return;}
    auto pos=std::make_pair(destination->x,destination->y);
    if(std::find(origin->tradeDestinations.begin(),origin->tradeDestinations.end(),pos)!=origin->tradeDestinations.end()) {
      message="This trade route already exists";return;
    }
    if(origin->tradeDestinations.size()>=3) {message="Home city already has 3 trade routes";return;}
    origin->tradeDestinations.push_back(pos);
    u->alive=false;u->moves=0;u->ordersDone=true;
    message="Trade route: "+origin->name+" to "+destination->name+" (+"+std::to_string(caravanTradeValue(*destination))+" gold/turn)";
    selectNextReady();updateTitle();
  }

  City* cityAt(int x,int y) {
    for(auto& c:cities)if(c.x==x&&c.y==y)return &c;
    return nullptr;
  }

  static std::string defaultCityName(int civ,int number){
    static constexpr const char* names[13][8]={
      {"Tokyo","Kyoto","Osaka","Nara","Yokohama","Nagoya","Kobe","Sapporo"},
      {"Washington","New York","Boston","Philadelphia","Chicago","Seattle","Denver","Atlanta"},
      {"Moscow","Saint Petersburg","Novgorod","Kazan","Vladimir","Smolensk","Tula","Pskov"},
      {"Beijing","Shanghai","Nanjing","Xi'an","Guangzhou","Hangzhou","Chengdu","Wuhan"},
      {"Seoul","Busan","Incheon","Daegu","Daejeon","Gwangju","Suwon","Jeonju"},
      {"Delhi","Mumbai","Kolkata","Chennai","Jaipur","Agra","Pune","Varanasi"},
      {"Tenochtitlan","Texcoco","Tlacopan","Cholula","Tlatelolco","Tlaxcala","Xochimilco","Cuernavaca"},
      {"London","York","Oxford","Bristol","Canterbury","Bath","Norwich","Winchester"},
      {"Paris","Lyon","Marseille","Bordeaux","Toulouse","Lille","Rouen","Nice"},
      {"Berlin","Hamburg","Munich","Cologne","Frankfurt","Dresden","Leipzig","Bremen"},
      {"Madrid","Barcelona","Seville","Toledo","Valencia","Granada","Cordoba","Zaragoza"},
      {"Brasilia","Rio de Janeiro","Sao Paulo","Salvador","Recife","Manaus","Belem","Curitiba"},
      {"San Salvador","Santa Ana","San Miguel","Sonsonate","Ahuachapan","Usulutan","La Union","Zacatecoluca"}
    };
    civ=std::clamp(civ,0,12);
    if(number<8)return names[civ][number];
    return std::string(names[civ][number%8])+" "+std::to_string(number/8+1);
  }

  void beginCityRename(){
    City* c=cityAt(selectedX,selectedY);
    if(!c)return;
    cityNameDraft=c->name;
    namingCity=true;
    SDL_StartTextInput(window);
    message="Enter city name; Enter confirms, Escape cancels";
  }

  void finishCityRename(bool accept){
    if(accept){
      City* c=cityAt(selectedX,selectedY);
      if(c&&!cityNameDraft.empty()){
        c->name=cityNameDraft;
        message="City renamed to "+c->name;
      }
    }
    namingCity=false;
    SDL_StopTextInput(window);
  }

  void beginImprovement(int kind) {
    Unit* u=active();
    if(!u||!u->alive||u->kind!=0||u->fortified||u->moves<=0){message="Select an available Settler";return;}
    Tile& t=at(u->x,u->y);
    if(t.terrain==Ocean){message="Cannot improve ocean";return;}
    if(kind==1&&t.road){message="Road already exists";return;}
    if(kind==2){
      if(t.irrigated||t.mined||!(t.terrain==Grassland||t.terrain==Plains)){message="Irrigation needs unmined grassland or plains";return;}
      bool water=t.river;
      const int dx[]={-1,1,0,0},dy[]={0,0,-1,1};
      for(int i=0;i<4;i++){int x=u->x+dx[i],y=u->y+dy[i];if(valid(x,y)&&(at(x,y).terrain==Ocean||at(x,y).irrigated||at(x,y).river))water=true;}
      if(!water){message="Irrigation requires adjacent water, river, or irrigation";return;}
    }
    if(kind==3&&(t.mined||t.irrigated||!(t.terrain==Grassland||t.terrain==Plains||t.terrain==Hills||t.terrain==Mountains))){message="Cannot mine this tile";return;}
    u->improvement=kind;u->improvementTurns=0;u->moves=0;u->ordersDone=true;
    message=std::string(kind==1?"Road":kind==2?"Irrigation":"Mine")+" started ("+std::to_string(kind==1?3:kind==2?5:8)+" turns)";
    updateTitle();selectNextReady();
  }

  void progressImprovement(Unit& u){
    if(!u.alive||u.kind!=0||u.improvement==0)return;
    const int needed=u.improvement==1?3:u.improvement==2?5:8;
    ++u.improvementTurns;
    if(u.improvementTurns>=needed){
      Tile& t=at(u.x,u.y);
      if(u.improvement==1)t.road=true;
      if(u.improvement==2)t.irrigated=true;
      if(u.improvement==3)t.mined=true;
      message=std::string(u.improvement==1?"Road":u.improvement==2?"Irrigation":"Mine")+" completed";
      u.improvement=0;u.improvementTurns=0;
    }
  }

  // Science focus is gated by local research infrastructure.
  // Library: +1, University: +2, Research Lab: +4 science per citizen.
  int scienceFocusRate(const City& city) const {
    int rate=0;
    if(city.buildings & (1u<<9)) rate+=1;
    if(city.buildings & (1u<<20)) rate+=2;
    if(city.buildings & (1u<<21)) rate+=4;
    return rate;
  }

  // Sell or demolish the selected improvement. Wonders and continuous projects cannot be removed.
  bool removeSelectedImprovement(bool byTroops) {
    City* c=cityAt(selectedX,selectedY);
    if(!c){message="Select one of your cities";return false;}
    const int id=selectedImprovement;
    if(id<5||id>=24||id==BAZAAR_WONDER||id==WEALTH_FOCUS||id==LUXURY_FOCUS||id==SCIENCE_FOCUS||
       id==MISSIONARY||id==18||id==19){message="Select an ordinary completed building first";return false;}
    if(byTroops){
      bool troops=false;
      for(const Unit& u:army)if(u.alive&&!u.hostile&&u.x==c->x&&u.y==c->y&&militaryUnit(u)){troops=true;break;}
      if(!troops){message="A friendly military unit must be stationed in this city";return false;}
    }
    if(id==7){
      const int faith=c->sanctuaryReligion;
      if(faith<0||!(c->sanctuaries&(1u<<faith))){message="No temple selected";return false;}
      c->sanctuaries&=~(1u<<faith);
      c->sanctuaryReligion=-1;
      for(int r=0;r<RELIGION_COUNT;r++)if(c->sanctuaries&(1u<<r)){c->sanctuaryReligion=r;break;}
      if(!c->sanctuaries)c->buildings&=~(1u<<7);
    }else{
      if(!(c->buildings&(1u<<id))){message="Building not present";return false;}
      c->buildings&=~(1u<<id);
    }
    if(id==7){
      // Removing a sanctuary creates a domestic religious grievance.
      c->unrestUntilTurn=std::max(c->unrestUntilTurn,turn+2);
    }
    if(byTroops){
      c->unrestUntilTurn=std::max(c->unrestUntilTurn,turn+5);
      message="Building demolished by troops: five turns of unrest";
    }else{
      gold+=std::max(1,ITEMS[id].cost/4);
      message="Building sold for "+std::to_string(std::max(1,ITEMS[id].cost/4))+" gold";
    }
    selectedImprovement=-1;
    return true;
  }

  // Orthogonal coastal access only: ships must launch into adjacent ocean.
  bool isCoastalCity(const City& city) const {
    constexpr int dx[4]={1,-1,0,0},dy[4]={0,0,1,-1};
    for(int k=0;k<4;++k){
      int x=city.x+dx[k],y=city.y+dy[k];
      if(valid(x,y)&&at(x,y).terrain==Ocean)return true;
    }
    return false;
  }
  bool navalUnit(int kind) const {return kind==TRIREME||kind==CARAVEL;}
  // Render within a bounded rectangle, retaining native proportions and margins.
  void drawContainedUnit(SDL_Texture* texture,float cx,float bottom,float maxW,float maxH) {
    if(!texture)return;
    float w=0,h=0;
    if(!SDL_GetTextureSize(texture,&w,&h)||w<=0||h<=0)return;
    float scale=std::min(maxW/w,maxH/h);
    SDL_FRect dest{cx-w*scale*.5f,bottom-h*scale,w*scale,h*scale};
    SDL_RenderTexture(renderer,texture,nullptr,&dest);
  }
  bool canBuildInCity(const City& city, int item) const {
    if (item==BAZAAR_WONDER && bazaarExists()) return false;
    if (item==SCIENCE_FOCUS && scienceFocusRate(city)==0) return false;
    if (item==BANK && !(city.buildings & (1u<<8))) return false;
    if (navalUnit(item) && !isCoastalCity(city)) return false;
    if (item==20 && !(city.buildings & (1u<<9))) return false;
    if (item==21 && !(city.buildings & (1u<<20))) return false;
    if (!unlocked(item)) return false;
    // A city of population one may construct buildings or focuses, but no units.
    if (!ITEMS[item].building && !isCityFocus(item) && city.population<=1) return false;
    if(item==PROPHET && pendingProphetFaith[0]<0)return false;
    if(item==MISSIONARY && (stateReligion<0 || !(city.sanctuaries&(1u<<stateReligion))))return false;
    if (item == 7 && nextSanctuaryReligion(city) < 0) return false;
    if (ITEMS[item].building && item!=7 && (city.buildings & (1u << item))) return false;
    return item != 0 || canTrainSettler(city);
  }

  // Each eligible faith gets its own normal production card. Encoded IDs
  // are UI-only; the underlying construction item remains temple (7).
  static constexpr int TEMPLE_CARD_BASE=100;
  std::vector<int> cityBuildingCards(const City& city) const {
    std::vector<int> cards;
    for(int id:CITY_BUILDING_ITEMS){
      if(id==7){
        for(int r=0;r<RELIGION_COUNT;++r)
          if(city.religionPercent[r]>0 && !(city.sanctuaries&(1u<<r)))
            cards.push_back(TEMPLE_CARD_BASE+r);
      } else if(!ITEMS[id].building || !(city.buildings&(1u<<id)))cards.push_back(id);
    }
    return cards;
  }
  void selectCityBuildingCard(City& city,int card){
    if(card>=TEMPLE_CARD_BASE && card<TEMPLE_CARD_BASE+RELIGION_COUNT){
      int faith=card-TEMPLE_CARD_BASE;
      if(city.religionPercent[faith]<=0 || (city.sanctuaries&(1u<<faith)))return;
      city.plannedSanctuaryFaith=faith;
      city.production=7;
      message=city.name+" producing "+religiousBuildingName(faith);
    } else if(canBuildInCity(city,card)){
      city.plannedSanctuaryFaith=-1;
      city.production=card;
      message=city.name+" producing "+ITEMS[card].name;
    }
  }
  void drawTempleCardIcon(int faith,float x,float y){
    // Distinct architectural silhouettes and faith symbols; no shared sprite.
    const SDL_FColor stone[8]={{.82f,.78f,.61f,1},{.75f,.53f,.32f,1},
      {.78f,.73f,.60f,1},{.70f,.72f,.83f,1},{.69f,.83f,.77f,1},{.87f,.61f,.42f,1},{.86f,.31f,.27f,1},{.81f,.68f,.42f,1}};
    rect(x+5,y+24,42,23,stone[faith]);
    if(faith==0){ // Greek columns and pediment
      rect(x+2,y+20,48,5,{.88f,.81f,.59f,1});
      for(int i=0;i<4;i++)rect(x+9+i*10,y+26,4,20,{.97f,.92f,.76f,1});
    }else if(faith==1){ // Aztec stepped pyramid
      rect(x+2,y+38,48,9,{.62f,.39f,.20f,1});rect(x+9,y+29,34,9,{.75f,.49f,.24f,1});
      rect(x+17,y+19,18,10,{.91f,.68f,.34f,1});
    }else if(faith==2){ // Synagogue roof and entrance
      rect(x+3,y+17,46,8,{.59f,.56f,.66f,1});rect(x+21,y+31,10,16,{.28f,.29f,.39f,1});
    }else if(faith==3){ // Church steeple
      rect(x+21,y+8,10,19,{.79f,.79f,.86f,1});rect(x+25,y+2,2,11,{.98f,.88f,.57f,1});
      rect(x+14,y+31,8,12,{.30f,.43f,.68f,1});
    }else if(faith==4){ // Mosque dome and minaret
      rect(x+11,y+15,30,15,{.36f,.68f,.62f,1});rect(x+2,y+9,5,38,{.85f,.81f,.61f,1});
      rect(x+43,y+9,5,38,{.85f,.81f,.61f,1});
    }else if(faith==6){ // Shinto shrine with red torii gate
      rect(x+7,y+15,38,5,{.83f,.16f,.14f,1});
      rect(x+4,y+20,44,4,{.95f,.23f,.17f,1});
      rect(x+12,y+20,5,28,{.83f,.16f,.14f,1});
      rect(x+36,y+20,5,28,{.83f,.16f,.14f,1});
    }else if(faith==7){ // Buddhist pagoda
      for(int level=0;level<3;level++){
        int yy=y+13+level*11;
        rect(x+17-level*5,yy,18+level*10,8,{.73f,.49f,.27f,1});
        rect(x+13-level*5,yy+7,26+level*10,3,{.34f,.25f,.22f,1});
      }
      rect(x+25,y+5,2,10,{.92f,.76f,.44f,1});
    }else{ // Mandir tiered shikhara
      rect(x+17,y+10,18,9,{.94f,.66f,.32f,1});rect(x+12,y+19,28,8,{.94f,.73f,.40f,1});
      rect(x+8,y+27,36,8,{.88f,.58f,.27f,1});
    }
    drawReligionSymbol(faith,x+26,y+6,.60f);
  }

  std::string cityProductionName(const City& city, int item) const {
    if (item == 7) return religiousBuildingName(nextSanctuaryReligion(city));
    return unitDisplayName(item,city.owner);
  }

  void assignCitizen(int job) {
    City* c=cityAt(selectedX,selectedY);
    if(!c)return;
    // Cycle a single citizen into the requested profession; keep counts consistent.
    if(job==0) {
      if(c->scientists>0) {
        --c->scientists;
        ++c->farmers;
      }
      else if(c->taxCollectors>0) {
        --c->taxCollectors;
        ++c->farmers;
      }
    }
    else if(job==1) {
      if(c->farmers>0) {
        --c->farmers;
        ++c->scientists;
      }
      else if(c->taxCollectors>0) {
        --c->taxCollectors;
        ++c->scientists;
      }
    }
    else if(job==2) {
      if(c->farmers>0) {
        --c->farmers;
        ++c->taxCollectors;
      }
      else if(c->scientists>0) {
        --c->scientists;
        ++c->taxCollectors;
      }
    }
    message=c->name+" jobs: "+std::to_string(c->farmers)+" farmers, "+std::to_string(c->scientists)+" scientists, "+std::to_string(c->taxCollectors)+" tax collectors";
  }

  int supportingCityIndex(int ux,int uy) const {
    if(cities.empty())return -1;
    int best=0;
    int distance=std::abs(ux-cities[0].x)+std::abs(uy-cities[0].y);
    for(int i=1;i<(int)cities.size();++i) {
      int d=std::abs(ux-cities[i].x)+std::abs(uy-cities[i].y);
      if(d<distance) {distance=d;best=i;}
    }
    return best;
  }

  int unitSupportForCity(int cityIndex) const {
    if(cityIndex<0||cityIndex>=(int)cities.size())return 0;
    int units=0;
    if(settler.alive&&supportingCityIndex(settler.x,settler.y)==cityIndex)++units;
    for(const auto& u:army)
      if(u.alive&&!u.hostile&&supportingCityIndex(u.x,u.y)==cityIndex)++units;
    // Government-specific free unit allowances, then one shield per excess unit.
    // Despotism: city size; Monarchy/Communism: three; Fundamentalism: ten.
    // Republic/Democracy: every supported unit consumes a shield.
    int freeUnits=0;
    switch(government) {
      case Despotism: freeUnits=cities[cityIndex].population;break;
      case Monarchy: case Communism: freeUnits=3;break;
      case Fundamentalism: freeUnits=10;break;
      case Republic: case Democracy: case Anarchy: freeUnits=0;break;
    }
    return std::max(0,units-freeUnits);
  }

  int rushBuyCost(const City& c) const {
    if(isCityFocus(c.production))return 0; // Continuous focuses cannot be rush-bought.
    const Item& item=ITEMS[c.production];
    const int missing=std::max(0,item.cost-c.shields);
    const int goldPerShield=(!item.building&&c.shields==0)?4:2;
    return missing*goldPerShield;
  }

  void rushBuyProduction() {
    City* c=cityAt(selectedX,selectedY);
    if(!c) {message="Select one of your cities first";return;}
    if(c->lastCompletedTurn==turn){message="Only one project may finish per city per turn";return;}
    const int choice=c->production;
    if(isCityFocus(choice)){message="Wealth, Luxury and Science are continuous projects; no rush buying";return;}
    const Item& item=ITEMS[choice];
    if(!canBuildInCity(*c,choice)) {message="Production requirements not met";return;}
    if(choice==BAZAAR_WONDER && bazaarExists()){message="The Grand Bazaar already exists in the world";return;}
    if(choice==7&&nextSanctuaryReligion(*c)<0) {message="A religion must be present to build a religious sanctuary";return;}
    if(item.building&&choice!=7&&(c->buildings&(1u<<choice))) {message="Improvement already built";return;}
    if(choice==0&&!canTrainSettler(*c)) {message="Settlers locked: requires population "+std::to_string(expansionThreshold(*c))+"";return;}
    if(!item.building&&c->population<=1) {message="City needs population 2 to train units";return;}
    const int cost=rushBuyCost(*c);
    if(gold<cost) {message="Not enough gold: need "+std::to_string(cost)+", have "+std::to_string(gold);return;}
    gold-=cost;
    c->lastCompletedTurn=turn;
    // Shields invested in this project are consumed when it is completed.
    c->shields=0;
    const std::string cityName=c->name;
    if(item.building) {
      c->buildings|=1u<<choice;
      if(choice==7)completeSanctuary(*c);
      if(choice==BAZAAR_WONDER){
        bazaarMoviePlaying=true;
        bazaarMovieStarted=SDL_GetTicks();
        completedProjects.push({c->x,c->y,c->name,"Grand Bazaar",BAZAAR_WONDER});
      }
      c->production=1; // Finished improvements cannot be queued again.
      message=cityName+" purchased "+cityProductionName(*c,choice)+" for "+std::to_string(cost)+" gold";
    } else {
      if(choice!=12)for(int n=0;n<(choice==0?settlerPopulationCost():1);++n)draftCitizen(*c);
      Unit u;
      u.x=c->x;u.y=c->y;u.kind=choice;u.homeX=c->x;u.homeY=c->y;
      if(choice==MISSIONARY)u.missionaryFaith=stateReligion;
      u.veteran=(c->buildings&(1u<<6))!=0;
      u.moves=0; // Purchased troops cannot move until the next turn.
      army.push_back(u);
      if(activeUnit==-2)activeUnit=(int)army.size()-1;
      message=cityName+" purchased "+cityProductionName(*c,choice)+" for "+std::to_string(cost)+" gold";
    }
    updateTitle();
  }

  std::string improvementDescription(int id,const City& c)const {
    if(id==5)return "GRANARY: +2 food/turn and +1 per worked tile ("+
      std::to_string(2+(int)c.workedTiles.size())+" bonus now).";
    if(id==6)return "BARRACKS: newly trained units start as veterans (+1 combat power).";
    if(id==7)return "TEMPLE: makes up to 2 unhappy citizens content.";
    if(id==8)return "MARKETPLACE: +50% gold from this city's taxable trade.";
    if(id==9)return "LIBRARY: +50% science from this city's research trade.";
    if(id==10)return "AQUEDUCT: +2 food/turn; population limit increases from 8 to 15.";
    if(id==11)return "COLOSSEUM: makes 3 unhappy citizens content; host games for gold.";
    if(id==BAZAAR_WONDER)return "GRAND BAZAAR (WONDER): removes Marketplace upkeep in your empire.";
    return "Select a completed improvement to view its effect.";
  }

  void hostGames() {
    City* c=cityAt(selectedX,selectedY);
    if(!c||!(c->buildings&(1u<<11))) {message="Build a Colosseum to host games";return;}
    if(c->gamesTurns>0) {message="Games already running ("+std::to_string(c->gamesTurns)+" turns left)";return;}
    if(c->gamesCooldown>0) {message="Games cooldown: "+std::to_string(c->gamesCooldown)+" turns";return;}
    c->gamesTurns=15;c->gamesCooldown=30;
    message=c->name+" hosts games: 15 turns of extra gold";
  }

  std::vector<int> cityGarrison(const City& c)const {
    std::vector<int> result;
    if(settler.alive&&settler.x==c.x&&settler.y==c.y)result.push_back(-1);
    for(int i=0;i<(int)army.size();++i)    if(army[i].alive&&!army[i].hostile&&army[i].x==c.x&&army[i].y==c.y)result.push_back(i);
    return result;
  }

  std::vector<int> cityAwayUnits(const City& c)const {
    std::vector<int> result;
    if(settler.alive&&(settler.x!=c.x||settler.y!=c.y))result.push_back(-1);
    for(int i=0;i<(int)army.size();++i)    if(army[i].alive&&!army[i].hostile&&(army[i].x!=c.x||army[i].y!=c.y))result.push_back(i);
    return result;
  }

  void cityGarrisonAction(int index,bool unfortify,int w,int h) {
    City* c=cityAt(selectedX,selectedY);
    if(!c)return;
    auto ids=showAwayUnits?cityAwayUnits(*c):cityGarrison(*c);
    if(index<0||index>=(int)ids.size())return;
    int id=ids[index];
    Unit* u=id==-1?&settler:&army[id];
    activeUnit=id;
    if(unfortify) {
      if(u->fortified) {
        u->fortified=false;
        u->ordersDone=(u->moves<=0);
        message=std::string(ITEMS[u->kind].name)+" unfortified";
      }
      else message="This unit is not fortified";
    }
    else {
      cityScreen=false;
      centerOn(u->x,u->y,w,h);
      message=std::string("Located ")+ITEMS[u->kind].name+" on the map";
    }
    updateTitle();
  }

  // Civ-style illustrated city panorama, generated from completed improvements.
  // This is a read-only overlay; no external artwork or save changes are needed.
  void drawCityPanorama(const City& c,int w,int h) {
    const float x=std::max(12.f,(w-PANEL-950)*.5f);
    const float y=std::max(8.f,(h-710)*.5f);
    const float bw=std::min(950.f,(float)(w-PANEL-24));
    const float bh=std::min(710.f,(float)(h-16));
    rect(x,y,bw,bh,{.10f,.12f,.16f,1});
    rect(x+6,y+6,bw-12,44,{.26f,.28f,.34f,1});
    label(x+22,y+18,"VIEW CITY: "+c.name+"  |  POPULATION "+std::to_string(c.population),{1.f,.87f,.52f,1});
    rect(x+bw-165,y+12,148,30,{.36f,.31f,.19f,1});
    label(x+bw-152,y+21,"BACK TO CITY",{1.f,.93f,.65f,1});
    const float sx=x+22,sy=y+65,sw=bw-44,sh=bh-215;
    // Sky, landscape and city walls. Building silhouettes are deliberately
    // original procedural art rather than borrowed Civilization assets.
    rect(sx,sy,sw,sh*.66f,{.35f,.56f,.71f,1});
    rect(sx,sy+sh*.66f,sw,sh*.34f,{.41f,.48f,.32f,1});
    rect(sx,sy+sh*.77f,sw,sh*.08f,{.57f,.53f,.42f,1});
    for(int k=0;k<7;k++){
      const float hx=sx+25+k*(sw-65)/6.f;
      const float roof=sy+sh*.51f-(k%3)*18;
      rect(hx,roof,68,sh*.25f,{.63f,.57f,.45f,1});
      rect(hx-6,roof-13,80,14,{.52f,.30f,.23f,1});
      rect(hx+26,roof+31,15,24,{.25f,.22f,.20f,1});
    }
    // Completed buildings appear as distinct miniature monuments, labeled
    // with their real game names and using their own existing icons.
    int displayed=0;
    // All religious sanctuaries are independent buildings, not one generic
    // Temple slot. Show each constructed faith in the city panorama.
    auto monumentPosition=[&](int index,float& bx,float& by){
      bx=sx+24+(index%5)*(sw-90)/5.f;
      by=sy+sh*.18f+(index/5)*106.f;
    };
    for(int id=5;id<=BAZAAR_WONDER;id++){
      if(id>11&&id!=BAZAAR_WONDER)continue;
      if(id==7)continue; // handled individually from city.sanctuaries
      if(!(c.buildings&(1u<<id)))continue;
      float bx,by;monumentPosition(displayed,bx,by);
      rect(bx-4,by-4,118,99,{.16f,.19f,.23f,.94f});
      rect(bx,by,110,70,{.69f,.62f,.48f,1});
      rect(bx+5,by+8,100,8,{.48f,.32f,.22f,1});
      rect(bx+42,by+37,24,33,{.29f,.27f,.25f,1});
      if(id<12&&itemTextures[id]){
        SDL_FRect dst{bx+30,by+3,48,48};
        SDL_RenderTexture(renderer,itemTextures[id],nullptr,&dst);
      } else if(id==BAZAAR_WONDER&&bazaarSpriteSheet){
        SDL_FRect frame{0,0,320,180},dst{bx+5,by+5,98,55};
        SDL_RenderTexture(renderer,bazaarSpriteSheet,&frame,&dst);
      }
      label(bx,by+77,ITEMS[id].name,{1.f,.92f,.68f,1});
      displayed++;
    }
    for(int faith=0;faith<RELIGION_COUNT;faith++){
      if(!(c.sanctuaries&(1u<<faith)))continue;
      float bx,by;monumentPosition(displayed,bx,by);
      rect(bx-4,by-4,118,99,{.16f,.19f,.23f,.94f});
      rect(bx,by,110,70,{.25f,.30f,.34f,1});
      drawTempleCardIcon(faith,bx+28,by+8);
      label(bx,by+77,religiousBuildingName(faith),{1.f,.92f,.68f,1});
      displayed++;
    }
    if(!displayed)label(sx+28,sy+27,"No completed city improvements yet.",{1.f,.95f,.75f,1});
    rect(sx,sy+sh+12,sw,95,{.19f,.23f,.27f,1});
    label(sx+15,sy+sh+24,"COMPLETED BUILDINGS: "+std::to_string(displayed),{1.f,.86f,.51f,1});
    label(sx+15,sy+sh+49,"Each miniature represents a building actually constructed in this city.");
    label(sx+15,sy+sh+70,"Press ESC or click BACK TO CITY to return to production.");
  }

  void drawCity(int w,int h) {
    if(!cityScreen)return;
    City* c=cityAt(selectedX,selectedY);
    if(!c) {
      cityScreen=false;
      return;
    }
    if(cityViewMode){drawCityPanorama(*c,w,h);return;}
    float x=std::max(12.f,(w-PANEL-950)*.5f),y=std::max(8.f,(h-710)*.5f);
    float bw=std::min(950.f,(float)(w-PANEL-24)),bh=std::min(710.f,(float)(h-16));
    rect(x,y,bw,bh,{.12f,.14f,.17f,1});
    rect(x+5,y+5,bw-10,38,{.27f,.33f,.43f,1});
    label(x+18,y+17,"CITY OF "+c->name+"  |  Population "+std::to_string(c->population),{1,.91f,.61f,1});
    rect(x+bw-167,y+9,150,29,{.42f,.35f,.19f,1});
    label(x+bw-157,y+18,"VIEW CITY [V]",{1.f,.94f,.68f,1});
    label(x+18,y+47,"R twice: RAZE CITY (permanent destruction)",{1.f,.55f,.44f,1});
    label(x+18,y+47,namingCity?"Name: "+cityNameDraft+"_  [Enter confirm / Esc cancel]":"Press N to rename city",{.9f,.9f,.8f,1});
    // Multiple religions can coexist; render every faith present in this city.
    // These badges represent city faiths, not merely the empire's state religion.
    int cityFaithCount=0;
    for(int r=0;r<RELIGION_COUNT;++r)if(c->religions&(1u<<r))++cityFaithCount;
    if(cityFaithCount) {
      float badgeStart=x+bw-24.f-30.f*(cityFaithCount-1);
      for(int r=0,shown=0;r<RELIGION_COUNT;++r)if(c->religions&(1u<<r)) {
        float bx=badgeStart+30.f*shown++;
        drawReligionSymbol(r,bx,y+24.f,.85f);
        if(holyX[r]==c->x&&holyY[r]==c->y)
          rect(bx-8,y+37,16,2,{1.f,.82f,.23f,1});
      }
    }
    float left=x+18,top=y+58;
    rect(left,top,270,345,{.27f,.23f,.18f,1});
    label(left+12,top+12,"CITY OVERVIEW",{1,.89f,.56f,1});
    // Interactive 21-tile city radius; yellow outline = worked, cyan = irrigated.
    label(left+14,top+32,"CLICK TILES TO ASSIGN WORKERS",{1,.88f,.55f,1});
    for(int row=0;row<5;row++)for(int col=0;col<5;col++) {
      int dx=col-2,dy=row-2,tx=c->x+dx,ty=c->y+dy;
      if(!inCityRadius(dx,dy)||!valid(tx,ty))continue;
      float px=left+18+col*46,py=top+49+row*27;
      SDL_FColor base=color(at(tx,ty).terrain);
      rect(px,py,43,24,base);
      int index=row*5+col;
      bool center=dx==0&&dy==0;
      bool worked=center||std::find(c->workedTiles.begin(),c->workedTiles.end(),index)!=c->workedTiles.end();
      if(worked) {
        SDL_FColor edge {
          1,.91f,.25f,1
        };
        line(px,py,px+42,py,edge);
        line(px,py+23,px+42,py+23,edge);
        line(px,py,px,py+23,edge);
        line(px+42,py,px+42,py+23,edge);
      }
      if(center)label(px+5,py+3,"CITY",{1,1,1,1});
      else {
        Yield v=tileYield(tx,ty);
        label(px+2,py+2,std::to_string(v.food)+"F"+std::to_string(v.shields)+"S",{1,1,1,1});
        label(px+2,py+12,std::to_string(v.trade)+"T"+(at(tx,ty).irrigated?" I":""),{1,1,1,1});
      }
    }
    label(left+14,top+187,"YELLOW: WORKED   I: IRRIGATED",{.94f,.90f,.66f,1});
    Yield current=cityYield(*c);
    label(left+12,top+204,"Food stored: "+std::to_string(c->food)+"/"+std::to_string(c->population*10));
    rect(left+12,top+220,240,9,{.09f,.11f,.13f,1});
    rect(left+13,top+221,238.f*std::clamp((float)c->food/std::max(1,10*c->population),0.f,1.f),7,{.27f,.76f,.32f,1});
    label(left+12,top+235,"Growth: "+std::to_string(std::max(0,10*c->population-c->food))+" food to next citizen");
    label(left+12,top+251,"Per turn: "+std::to_string(current.food+((c->buildings&(1u<<10))?2:0))+" food - "+std::to_string(2*c->population)+" eaten");
    label(left+12,top+388,"Population cap: "+std::to_string((c->buildings&(1u<<10))?15:8));
    label(left+12,top+268,"Shields: "+std::to_string(current.shields)+" gross / "+
      std::to_string(unitSupportForCity((int)(c-&cities[0])))+" unit upkeep / "+
      std::to_string(std::max(0,current.shields-unitSupportForCity((int)(c-&cities[0]))))+" net");
    label(left+12,top+284,"CITIZENS",{1,.90f,.55f,1});
    label(left+12,top+400,"Army: "+std::to_string(playerMilitaryCount())+" / Pop: "+
      std::to_string(playerPopulation())+" | Gold upkeep: "+std::to_string(playerGoldUpkeep()));
    label(left+12,top+367,"Happiness: "+std::to_string(c->population-unhappyCitizens(*c))+" content / "+
      std::to_string(unhappyCitizens(*c))+" unhappy"+(cityDisorder(*c)?" - DISORDER":""),
      cityDisorder(*c)?SDL_FColor{1,.42f,.38f,1}:SDL_FColor{.60f,.94f,.65f,1});
    // Each citizen has an assigned profession; clicking job buttons reassigns one.
    for(int j=0;j<std::min(c->population,12);j++) {
      float cx=left+12+(j%10)*23,cy=top+303+(j/10)*24;
      int job=j<c->farmers?0:j<c->farmers+c->scientists?1:2;
      SDL_FColor tunic=job==0?SDL_FColor {
        .31f,.61f,.28f,1
      }
      :job==1?SDL_FColor {
        .27f,.43f,.86f,1
      }
      :SDL_FColor {
        .80f,.65f,.22f,1
      };
      rect(cx,cy+11,16,11,tunic);
      rect(cx+3,cy+3,10,10,{.91f,.70f,.48f,1});
      rect(cx+2,cy,12,5,{.37f,.26f,.18f,1});
    }
    const char* jobs[]= {
      "FARMER","SCIENTIST","TAX COLLECTOR"
    };
    for(int j=0;j<3;j++) {
      float bx=left+j*89,by=top+328;
      rect(bx,by,85,25,{.32f,.36f,.40f,1});
      label(bx+3,by+3,jobs[j],{1,.89f,.60f,1});
      int n=j==0?c->farmers:j==1?c->scientists:c->taxCollectors;
      label(bx+3,by+14,std::to_string(n)+" assigned");
    }
    float rx=left+286;
    rect(rx,top,bw-322,270,{.21f,.23f,.25f,1});
    label(rx+12,top+12,"CITY IMPROVEMENTS",{1,.90f,.60f,1});
    // Completed improvements: scroll through one at a time in the right panel.
    std::vector<int> completed;
    for(int i=5;i<=BAZAAR_WONDER;i++)if(i<=11||i==BAZAAR_WONDER)if(c->buildings&(1u<<i))completed.push_back(i);
    if(c->buildings&(1u<<CITY_WALLS))completed.push_back(CITY_WALLS);
    if(c->buildings&(1u<<20))completed.push_back(20);
    if(c->buildings&(1u<<21))completed.push_back(21);
    if(c->buildings&(1u<<BANK))completed.push_back(BANK);
    if(c->buildings&(1u<<BANK))completed.push_back(BANK);
    if(c->sanctuaries && std::find(completed.begin(),completed.end(),7)==completed.end())completed.push_back(7);
    if(completed.empty()) {
      label(rx+14,top+53,"No completed improvements yet.");
    } else {
      if(std::find(completed.begin(),completed.end(),selectedImprovement)==completed.end())
        selectedImprovement=completed.front();
      const int index=int(std::find(completed.begin(),completed.end(),selectedImprovement)-completed.begin());
      const float ix=rx+20,iy=top+43;
      rect(ix,iy,320,120,{.31f,.32f,.33f,1});
      if((selectedImprovement<12 && itemTextures[selectedImprovement]) ||
         (selectedImprovement==BAZAAR_WONDER && bazaarSpriteSheet)) {
        SDL_FRect dst{ix+8,iy+8,83,83};
        if(selectedImprovement<12 && itemTextures[selectedImprovement])SDL_RenderTexture(renderer,itemTextures[selectedImprovement],nullptr,&dst);
        else if(selectedImprovement==BAZAAR_WONDER && bazaarSpriteSheet){
          SDL_FRect src{0,0,320,180};
          SDL_RenderTexture(renderer,bazaarSpriteSheet,&src,&dst);
        }
      }
      label(ix+100,iy+16,selectedImprovement==7?religiousBuildingName(c->sanctuaryReligion):ITEMS[selectedImprovement].name,{1,.89f,.46f,1});
      label(ix+100,iy+38,"Improvement "+std::to_string(index+1)+" / "+std::to_string(completed.size()));
      label(ix+100,iy+68,"< PREVIOUS    NEXT >",{1,.89f,.46f,1});
      label(rx+12,top+171,improvementDescription(selectedImprovement,*c),{.81f,1.f,.77f,1});
    }

    label(rx+12,top+182,"SELL [L]   TROOP DEMOLISH [J]   CYCLE TEMPLE [H]",{1.f,.85f,.55f,1});
    label(rx+12,top+197,"Current production: (upkeep "+std::to_string(cityMaintenance(*c))+" gold/turn)",{1,.85f,.58f,1});
    if(c->buildings&(1u<<11)) {
      rect(rx+350,top+185,180,36,{.40f,.31f,.12f,1});
      label(rx+357,top+192,c->gamesTurns>0?"GAMES: "+std::to_string(c->gamesTurns)+" turns":
        c->gamesCooldown>0?"WAIT: "+std::to_string(c->gamesCooldown)+" turns":"HOST GAMES [G]",{1,.92f,.59f,1});
    }
    label(rx+12,top+216,isCityFocus(c->production)?
      cityProductionName(*c,c->production)+" (continuous)":
      cityProductionName(*c,c->production)+"  "+std::to_string(c->shields)+"/"+std::to_string(ITEMS[c->production].cost));
    rect(rx+12,top+236,280,27,{.39f,.32f,.17f,1});
    label(rx+20,top+242,"BUY [B]: "+std::to_string(rushBuyCost(*c))+" gold  |  Treasury "+std::to_string(gold),{1,.94f,.63f,1});
    // Two tabs: units on the city tile and all friendly units elsewhere.
    rect(rx,top+273,bw-322,76,{.16f,.21f,.25f,1});
    float tabWidth=110.f;
    rect(rx+5,top+275,tabWidth,17,showAwayUnits?SDL_FColor{.26f,.29f,.33f,1}:SDL_FColor{.50f,.41f,.21f,1});
    rect(rx+120,top+275,tabWidth,17,showAwayUnits?SDL_FColor{.50f,.41f,.21f,1}:SDL_FColor{.26f,.29f,.33f,1});
    label(rx+10,top+278,"IN CITY",{1,.91f,.61f,1});
    label(rx+125,top+278,"AWAY UNITS",{1,.91f,.61f,1});
    auto shownUnits=showAwayUnits?cityAwayUnits(*c):cityGarrison(*c);
    int pages=std::max(1,((int)shownUnits.size()+2)/3);
    garrisonPage=std::clamp(garrisonPage,0,pages-1);
    label(rx+244,top+278,std::to_string(shownUnits.size())+" UNITS  "+std::to_string(garrisonPage+1)+"/"+std::to_string(pages),{1,.90f,.59f,1});
    label(rx+bw-392,top+278,"<  >",{1,.90f,.59f,1});
    if(shownUnits.empty())label(rx+12,top+305,showAwayUnits?"No units away from city":"No units stationed here");
    for(int slot=0;slot<3;slot++) {
      int index=garrisonPage*3+slot;
      if(index>=(int)shownUnits.size())break;
      int id=shownUnits[index];
      const Unit& u=id==-1?settler:army[id];
      float gx=rx+10+slot*((bw-345)/3.f),gy=top+294;
      rect(gx,gy,(bw-354)/3.f,51,{.28f,.31f,.33f,1});
      if(unitSprite(u.kind,0,&u)) {

        if(u.sleeping)SDL_SetTextureColorMod(unitSprite(u.kind,0,&u),115,115,115);
        drawContainedUnit(unitSprite(u.kind,0,&u),gx+20,gy+43,34,39);
        if(u.sleeping)SDL_SetTextureColorMod(unitSprite(u.kind,0,&u),255,255,255);
      }
      label(gx+39,gy+2,ITEMS[u.kind].name);
      label(gx+39,gy+13,std::string(u.veteran?"VETERAN ":"")+(u.fortified?"FORTIFIED":u.sleeping?"SLEEPING":"ACTIVE"));
      label(gx+4,gy+39,"LOCATE",{1,.88f,.55f,1});
      label(gx+62,gy+39,"UNFORTIFY",u.fortified?SDL_FColor{1,.88f,.55f,1}:SDL_FColor{.55f,.56f,.57f,1});
      label(gx+132,gy+39,"DISBAND",{1,.52f,.48f,1});
    }
    // Two independent horizontal carousels: units above, buildings below.
    const float py=top+352;
    const float panelW=bw-36;
    rect(left,py,panelW,218,{.18f,.20f,.24f,1});
    label(left+12,py+7,"TRAIN UNITS  [<] [>]  (Trade: Caravan)",{1,.91f,.60f,1});
    label(left+12,py+112,"BUILD IMPROVEMENTS  [<] [>]  (6-0)",{1,.91f,.60f,1});
    const float cardW=150, step=156;
    for(int section=0;section<2;section++) {
      std::vector<int> entries;
      if(section==0){
        for(int id:CITY_UNIT_ITEMS)if(unlocked(id))entries.push_back(id);
      }else{
        entries=cityBuildingCards(*c);
      }
      const int count=(int)entries.size();
      const int scroll=section==0?productionUnitScroll:productionBuildingScroll;
      const float baseY=py+(section==0?28:133);
      const int visible=std::max(1,std::min(3,int((panelW-60)/step)));
      for(int slot=0;slot<visible;slot++) {
        const int entryIndex=scroll+slot;
        if(entryIndex>=count)break;
        const int card=entries[entryIndex];
        const bool templeCard=card>=TEMPLE_CARD_BASE;
        const int faith=templeCard?card-TEMPLE_CARD_BASE:-1;
        const int i=templeCard?7:card;
        const float ix=left+30+slot*step;
        const bool available=templeCard?canBuildInCity(*c,7):canBuildInCity(*c,i);
        rect(ix,baseY,cardW,73,(c->production==i&&(!templeCard||c->plannedSanctuaryFaith==faith))?SDL_FColor{.42f,.34f,.17f,1}:SDL_FColor{.26f,.29f,.31f,1});
        SDL_Texture* texture=(isCityFocus(i)||i==BAZAAR_WONDER)?nullptr:((!ITEMS[i].building)?unitSprite(i,0):(i<(int)itemTextures.size()?itemTextures[i]:nullptr));
        if(templeCard)drawTempleCardIcon(faith,ix+4,baseY+6);
        else if(texture) {
          drawContainedUnit(texture,ix+30,baseY+59,48,50);
        }else if(i==BAZAAR_WONDER && bazaarSpriteSheet){
          SDL_FRect src{0,0,320,180};
          SDL_FRect dst{ix+4,baseY+6,52,52};
          SDL_RenderTexture(renderer,bazaarSpriteSheet,&src,&dst);
        }
        label(ix+57,baseY+9,templeCard?religiousBuildingName(faith):cityProductionName(*c,i),available?SDL_FColor{1,1,1,1}:SDL_FColor{.65f,.63f,.61f,1});
        label(ix+57,baseY+26,available?(isCityFocus(i)?"CONTINUOUS":std::to_string(ITEMS[i].cost)+" shields"):(section==0&&c->population<=1?"POP 2 NEEDED":(navalUnit(i)&&!isCoastalCity(*c)?"COASTAL CITY NEEDED":(i==0?"POP "+std::to_string(std::max(expansionThreshold(*c),settlerPopulationCost()+1))+" NEEDED":"LOCKED"))));
        if(i==14)label(ix+57,baseY+43,"50% SHIELDS -> GOLD");
        else if(i==15)label(ix+57,baseY+43,"CITIZENS HAPPY");
        else if(i==16)label(ix+57,baseY+43,"+"+std::to_string(scienceFocusRate(*c))+" SCIENCE / CITIZEN");
        else if(i==12)label(ix+57,baseY+43,"T: TRADE ROUTE");
        else if(section==0)label(ix+57,baseY+43,"ATK "+std::to_string(unitAttackPower(i))+" / DEF "+std::to_string(unitDefensePower(i,-1))+" / MOV "+std::to_string(unitMoveAllowance(i)));
        else if(i==6)label(ix+57,baseY+43,"VETERAN UNITS");
        else if(i==8)label(ix+57,baseY+43,"+50% GOLD");
        else if(i==9)label(ix+57,baseY+43,"+50% SCIENCE");
        else if(i==10)label(ix+57,baseY+43,"+2 FOOD / CAP 15");
        else if(i==11)label(ix+57,baseY+43,"HAPPY / GAMES");
        else if(i==BAZAAR_WONDER)label(ix+57,baseY+43,"WONDER / FREE MARKETS");
      }
      label(left+7,baseY+30,"<",{1,.90f,.60f,1});
      label(left+panelW-19,baseY+30,">",{1,.90f,.60f,1});
    }
    label(left+10,y+bh-22,"Production cards: scroll right for Wealth / Luxury / Science | B: buy | ESC: close",{1,.89f,.60f,1});
  }
