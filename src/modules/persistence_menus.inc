// Classic Empire: persistence menus methods
// Included inside class Game by main.cpp.

  void saveGame() {
    std::error_code ec;
    std::filesystem::create_directories(saveDir,ec);
    std::ofstream f(slotPath(),std::ios::trunc);
    if(!f) {message="Unable to write save file";return;}
    f<<"CLASSIC_EMPIRE_SAVE 25\n";
    f<<turn<<' '<<citySerial<<' '<<gold<<' '<<tax<<' '<<science<<' '<<beakers<<' '<<research<<' '
     <<int(government)<<' '<<int(pendingGovernment)<<' '<<anarchyTurns<<' '<<activeUnit<<' '
     <<selectedX<<' '<<selectedY<<' '<<aiCivilizations<<' '<<std::any_of(wars.begin(),wars.end(),[](bool v){return v;})<<' '<<playerCivilization<<'\n';
    for(bool v:known)f<<int(v)<<' ';f<<'\n';
    f<<stateReligion<<' '<<religionChoiceTech<<'\n';
    for(int i=0;i<RELIGION_COUNT;i++)f<<religionFounders[i]<<' '<<holyX[i]<<' '<<holyY[i]<<' ';
    f<<'\n';
    auto writeUnit=[&](const Unit& u){
      f<<u.x<<' '<<u.y<<' '<<u.moves<<' '<<u.alive<<' '<<u.fortified<<' '
       <<u.sleeping<<' '<<u.ordersDone<<' '<<u.kind<<' '<<u.hp<<' '<<u.maxHp<<' '
       <<u.fromX<<' '<<u.fromY<<' '<<u.attacking<<' '<<u.hostile<<' '<<u.veteran<<' '<<u.civilization<<' '<<u.homeX<<' '<<u.homeY<<' '<<u.improvement<<' '<<u.improvementTurns<<' '<<u.missionaryFaith<<'\n';
    };
    auto writeCity=[&](const City& c){
      f<<c.x<<' '<<c.y<<' '<<c.population<<' '<<c.food<<' '<<c.shields<<' '
       <<c.trade<<' '<<c.production<<' '<<c.buildings<<' '<<c.farmers<<' '
       <<c.scientists<<' '<<c.taxCollectors<<' '<<std::quoted(c.name)<<' '
       <<c.workedTiles.size();
      for(int tile:c.workedTiles)f<<' '<<tile;
      f<<' '<<c.religions<<' '<<c.gamesTurns<<' '<<c.gamesCooldown<<' '<<c.tradeDestinations.size();
      for(const auto& d:c.tradeDestinations)f<<' '<<d.first<<' '<<d.second;
      f<<' '<<c.parentX<<' '<<c.parentY<<' '<<c.owner<<' '<<c.sanctuaryReligion;
      f<<' '<<c.sanctuaries;
      for(int v:c.religionPercent)f<<' '<<v;
      for(int v:c.conversionProgress)f<<' '<<v;
      f<<' '<<c.lastCompletedTurn<<' '<<c.unrestUntilTurn<<' '<<c.plannedSanctuaryFaith<<' '<<c.foundedColonies;
      f<<'\n';
    };
    f<<world.size()<<'\n';
    for(const auto& t:world)f<<int(t.terrain)<<' '<<t.explored<<' '<<t.road<<' '<<t.river<<' '<<t.irrigated<<' '<<t.mined<<'\n';
    writeUnit(settler);
    f<<army.size()<<'\n';for(const auto& u:army)writeUnit(u);
    f<<cities.size()<<'\n';for(const auto& c:cities)writeCity(c);
    f<<aiCities.size()<<'\n';for(const auto& c:aiCities)writeCity(c);
    f<<aiSettlementSerial<<'\n';
    for(int civ=0;civ<13;civ++){
      f<<aiBeakers[civ]<<' '<<aiResearch[civ]<<' '<<aiGold[civ]<<' '<<contacted[civ]<<' '<<embassies[civ];
      for(bool discovered:aiKnown[civ])f<<' '<<int(discovered);
      f<<' '<<int(aiGovernments[civ])<<' '<<aiStateReligions[civ]<<'\n';
    }
    for(bool war:wars)f<<int(war)<<' ';
    f<<'\n';
    for(int i=0;i<13;i++)f<<warSince[i]<<' '<<diplomaticTrust[i]<<' '<<audienceCooldown[i]<<' ';
    f<<'\n';
    for(int owner=0;owner<14;owner++)
      f<<faithPressureTurns[owner]<<' '<<faithPressureReligion[owner]<<' ';
    f<<'\n'<<pendingFaithDemand<<' '<<faithDemandOpen<<'\n';
    f<<conquestChoiceOpen<<' '<<conquestChoiceX<<' '<<conquestChoiceY<<' '
     <<conquestTechSource<<' '<<conquestTechOpen<<' '<<conquestTechPage<<'\n';
    f<<philosophyFirstClaimed<<' '<<philosophyBonusOpen<<' '<<philosophyBonusPage<<'\n';
    for(int owner=0;owner<14;owner++)f<<pendingProphetFaith[owner]<<' ';
    f<<'\n';
    message=f.good()?"Saved game to slot "+std::to_string(menuSlot):"Save failed";
  }

  void loadGame() {
    std::ifstream f(slotPath());
    if(!f) {message="No save exists in slot "+std::to_string(menuSlot);return;}
    std::string magic;int version=0;
    if(!(f>>magic>>version)||magic!="CLASSIC_EMPIRE_SAVE"||(version!=1&&version!=2&&version!=3&&version!=4&&version!=5&&version!=6&&version!=7&&version!=8&&version!=9&&version!=10&&version!=11&&version!=12&&version!=13&&version!=14&&version!=15&&version!=16&&version!=17&&version!=18&&version!=19&&version!=20&&version!=21&&version!=22&&version!=23&&version!=24&&version!=25)) {
      message="Unsupported save format";return;
    }
    int nturn,nserial,ngold,ntax,nscience,nbeakers,nresearch,ngov,npending,nanarchy,nactive,nx,ny,nai;
    if(!(f>>nturn>>nserial>>ngold>>ntax>>nscience>>nbeakers>>nresearch>>ngov>>npending>>nanarchy>>nactive>>nx>>ny>>nai)) {
      message="Damaged save header";return;
    }
    bool loadedWar=false;
    if(version>=3 && !(f>>loadedWar)){message="Damaged diplomacy data";return;}
    int loadedCivilization=0;
    if(version>=6 && (!(f>>loadedCivilization)||loadedCivilization<0||loadedCivilization>=13)){message="Damaged civilization data";return;}
    if(nturn<1||nturn>1000000||ngov<0||ngov>7||npending<0||npending>7||nai<0||nai>4) {message="Invalid save data";return;}
    std::array<bool,TECH_COUNT> nextKnown{};
    for(int i=0;i<(version>=24?TECH_COUNT:(version>=4?35:34));i++){int v;if(!(f>>v)){message="Damaged research data";return;}nextKnown[i]=(v!=0);}
    int loadedReligion=-1,loadedChoice=-1;
    std::array<int,RELIGION_COUNT> loadedFounders{},loadedHX{},loadedHY{};
    loadedFounders.fill(-1);loadedHX.fill(-1);loadedHY.fill(-1);
    if(version>=4) {
      if(!(f>>loadedReligion>>loadedChoice)){message="Damaged religion header";return;}
      for(int i=0;i<(version>=20?RELIGION_COUNT:(version>=14?6:5));i++)if(!(f>>loadedFounders[i]>>loadedHX[i]>>loadedHY[i])){message="Damaged religion data";return;}
      if(loadedReligion< -1||loadedReligion>=RELIGION_COUNT){message="Invalid state religion";return;}
    }
    auto readUnit=[&](Unit& u)->bool {
      if(!(f>>u.x>>u.y>>u.moves>>u.alive>>u.fortified>>u.sleeping>>u.ordersDone>>u.kind>>u.hp>>u.maxHp>>u.fromX>>u.fromY>>u.attacking>>u.hostile))return false;
      if(version>=2 && !(f>>u.veteran))return false;
      if(version>=6 && (!(f>>u.civilization)||u.civilization< -1||u.civilization>=13))return false;
      if(version>=8 && !(f>>u.homeX>>u.homeY))return false;
      if(version>=10 && (!(f>>u.improvement>>u.improvementTurns)||u.improvement<0||u.improvement>3||u.improvementTurns<0||u.improvementTurns>8))return false;
      if(version>=16 && (!(f>>u.missionaryFaith)||u.missionaryFaith< -1||u.missionaryFaith>=RELIGION_COUNT))return false;
      return valid(u.x,u.y)&&u.kind>=0&&u.kind<=CARAVEL&&(!u.alive||!((u.homeX>=0)!=(u.homeY>=0)));
    };
    auto readCity=[&](City& c)->bool {
      size_t count=0;
      if(!(f>>c.x>>c.y>>c.population>>c.food>>c.shields>>c.trade>>c.production>>c.buildings>>c.farmers>>c.scientists>>c.taxCollectors>>std::quoted(c.name)>>count))return false;
      if(!valid(c.x,c.y)||c.population<1||c.population>100||c.production<0||c.production>=int(std::size(ITEMS))||count>25)return false;
      for(size_t i=0;i<count;i++){int tile;if(!(f>>tile)||tile<0||tile>=25)return false;c.workedTiles.push_back(tile);}
      if(version>=4 && (!(f>>c.religions)||c.religions>=(1u<<RELIGION_COUNT)))return false;
      if(version>=5 && (!(f>>c.gamesTurns>>c.gamesCooldown)||c.gamesTurns<0||c.gamesTurns>15||c.gamesCooldown<0||c.gamesCooldown>30))return false;
      if(version>=8){
        size_t routes=0;if(!(f>>routes)||routes>3)return false;
        for(size_t r=0;r<routes;r++){
          int x,y;if(!(f>>x>>y)||!valid(x,y))return false;
          c.tradeDestinations.emplace_back(x,y);
        }
      }
      if(version>=11 && (!(f>>c.parentX>>c.parentY)||((c.parentX!=-1||c.parentY!=-1)&&!valid(c.parentX,c.parentY))))return false;
      if(version>=13 && (!(f>>c.owner)||c.owner< -2||c.owner>=13))return false;
      if(version>=14 && (!(f>>c.sanctuaryReligion)||c.sanctuaryReligion< -1||c.sanctuaryReligion>=RELIGION_COUNT))return false;
      if(version>=15){
        if(!(f>>c.sanctuaries)||c.sanctuaries>=(1u<<RELIGION_COUNT))return false;
        int sum=0;
        for(int i=0;i<(version>=20?RELIGION_COUNT:6);i++){int& v=c.religionPercent[i];if(!(f>>v)||v<0||v>100)return false;sum+=v;}
        if(sum>100)return false;
        for(int i=0;i<(version>=20?RELIGION_COUNT:6);i++){int& v=c.conversionProgress[i];if(!(f>>v)||v<0||v>3)return false;}
        if(version>=16 && (!(f>>c.lastCompletedTurn)||c.lastCompletedTurn< -1))return false;
        if(version>=18 && (!(f>>c.unrestUntilTurn>>c.plannedSanctuaryFaith)||c.unrestUntilTurn<0||c.plannedSanctuaryFaith< -1||c.plannedSanctuaryFaith>=RELIGION_COUNT))return false;
      }
      else initializeReligionPercent(c);
      if(version>=25 && (!(f>>c.foundedColonies)||c.foundedColonies<0||c.foundedColonies>100000))return false;
      if(version<14 && (c.buildings & (1u<<7))) {
        // Older saves did not record the sanctuary faith: infer a reasonable default.
        for(int r=0;r<5;r++)if(c.religions&(1u<<r)){c.sanctuaryReligion=r;break;}
      }
      return true;
    };
    size_t count=0;if(!(f>>count)||count!=MW*MH){message="Invalid map size";return;}
    std::vector<Tile> newWorld(count);
    for(auto& t:newWorld){int terrain;if(!(f>>terrain>>t.explored>>t.road>>t.river>>t.irrigated)||terrain<0||terrain>5){message="Damaged map";return;}if(version>=10&&!(f>>t.mined)){message="Damaged mine data";return;}t.terrain=Terrain(terrain);}
    Unit newSettler;if(!readUnit(newSettler)){message="Damaged settler";return;}
    if(!(f>>count)||count>10000){message="Invalid army size";return;}
    std::vector<Unit> newArmy(count);
    for(auto& u:newArmy)if(!readUnit(u)){message="Damaged unit";return;}
    if(!(f>>count)||count>500){message="Invalid city count";return;}
    std::vector<City> newCities(count);
    for(auto& c:newCities)if(!readCity(c)){message="Damaged city";return;}
    if(!(f>>count)||count>100){message="Invalid AI city count";return;}
    std::vector<City> newAiCities(count);
    for(auto& c:newAiCities)if(!readCity(c)){message="Damaged AI city";return;}
    if(version<13){
      // Older saves identified AI city owners by their original name.
      for(City& c:newAiCities){
        for(int civ=0;civ<13;civ++){
          std::string prefix=CIV_NAMES[civ];
          if(c.name==prefix||c.name.rfind(prefix+" Colony ",0)==0){c.owner=civ;break;}
        }
        if(c.owner<0)for(const Unit& u:newArmy)
          if(u.alive&&u.hostile&&u.x==c.x&&u.y==c.y){c.owner=u.civilization;break;}
      }
    }
    int loadedAiSerial=1;
    std::array<std::array<bool,TECH_COUNT>,13> loadedAiKnown{};
    std::array<int,13> loadedAiBeakers{},loadedAiResearch{},loadedAiGold{};
    std::array<bool,13> loadedContacted{},loadedEmbassies{};
    std::array<Government,13> parsedAiGovernments{};
    std::array<int,13> parsedAiFaiths{};parsedAiFaiths.fill(-1);
    if(version>=7){
      if(!(f>>loadedAiSerial)||loadedAiSerial<1||loadedAiSerial>10000){message="Damaged AI settlement data";return;}
      for(int civ=0;civ<13;civ++){
        if(!(f>>loadedAiBeakers[civ]>>loadedAiResearch[civ]>>loadedAiGold[civ]>>loadedContacted[civ]>>loadedEmbassies[civ])){message="Damaged AI research data";return;}
        for(int t=0;t<TECH_COUNT;t++){
          int v=0;if(!(f>>v)||v<0||v>1){message="Damaged AI technology list";return;}
          loadedAiKnown[civ][t]=(v!=0);
        }
        if(version>=17){int g=0,r=-1;
          if(!(f>>g>>r)||g<0||g>7||r< -1||r>=RELIGION_COUNT){message="Damaged AI politics";return;}
          parsedAiGovernments[civ]=Government(g);parsedAiFaiths[civ]=r;
        }
      }
    }
    std::array<bool,13> loadedWars{};
    loadedWars.fill(loadedWar);
    if(version>=9)for(int civ=0;civ<13;civ++){
      int war=0;if(!(f>>war)||(war!=0&&war!=1)){message="Damaged treaty data";return;}
      loadedWars[civ]=(war!=0);
    }
    std::array<int,13> loadedWarSince{},loadedTrust{},loadedCooldown{};
    if(version>=12)for(int i=0;i<13;i++)if(!(f>>loadedWarSince[i]>>loadedTrust[i]>>loadedCooldown[i])){
      message="Damaged audience data";return;
    }
    std::array<int,14> loadedPressureTurns{},loadedPressureFaith{};
    loadedPressureFaith.fill(-1);
    int loadedDemand=-1;bool loadedDemandOpen=false;
    if(version>=19){
      for(int owner=0;owner<14;owner++){
        if(!(f>>loadedPressureTurns[owner]>>loadedPressureFaith[owner])||
           loadedPressureTurns[owner]<0||loadedPressureTurns[owner]>20||
           loadedPressureFaith[owner]<-1||loadedPressureFaith[owner]>=RELIGION_COUNT){
          message="Damaged religious pressure data";return;
        }
      }
      if(!(f>>loadedDemand>>loadedDemandOpen)||
         loadedDemand<-1||loadedDemand>=RELIGION_COUNT||
         (loadedDemandOpen&&loadedDemand<0)){
        message="Damaged religious demand data";return;
      }
    }
    bool loadedConquestChoice=false,loadedConquestTechOpen=false;
    int loadedConquestX=-1,loadedConquestY=-1,loadedTechSource=-1,loadedTechPage=0;
    if(version>=21){
      if(!(f>>loadedConquestChoice>>loadedConquestX>>loadedConquestY
            >>loadedTechSource>>loadedConquestTechOpen>>loadedTechPage)
         ||loadedTechSource<-1||loadedTechSource>=13||loadedTechPage<0){
        message="Damaged conquest reward data";return;
      }
    }
    bool loadedPhilosophyFirst=false,loadedPhilosophyOpen=false;
    int loadedPhilosophyPage=0;
    if(version>=22){
      if(!(f>>loadedPhilosophyFirst>>loadedPhilosophyOpen>>loadedPhilosophyPage)||loadedPhilosophyPage<0){
        message="Damaged philosophy bonus data";return;
      }
    }else{
      // Old saves have no world-first flag. If anyone already knows Philosophy,
      // assume the bonus was consumed to prevent a duplicate award.
      loadedPhilosophyFirst=nextKnown[20];
      for(int civ=0;civ<13;civ++)loadedPhilosophyFirst=loadedPhilosophyFirst||loadedAiKnown[civ][20];
    }
    philosophyFirstClaimed=loadedPhilosophyFirst;
    philosophyBonusOpen=loadedPhilosophyOpen;
    philosophyBonusPage=loadedPhilosophyPage;
    conquestChoiceOpen=loadedConquestChoice;
    conquestChoiceX=loadedConquestX;conquestChoiceY=loadedConquestY;
    conquestTechSource=loadedTechSource;
    conquestTechOpen=loadedConquestTechOpen;
    conquestTechPage=loadedTechPage;
    faithPressureTurns=loadedPressureTurns;faithPressureReligion=loadedPressureFaith;
    pendingFaithDemand=loadedDemand;faithDemandOpen=loadedDemandOpen;
    std::array<int,14> loadedProphetFaith{};loadedProphetFaith.fill(-1);
    if(version>=23){
      for(int owner=0;owner<14;owner++){
        if(!(f>>loadedProphetFaith[owner])||loadedProphetFaith[owner]<-1||loadedProphetFaith[owner]>=RELIGION_COUNT){
          message="Damaged Prophet data";return;
        }
      }
    }
    pendingProphetFaith=loadedProphetFaith;
    warSince=loadedWarSince;diplomaticTrust=loadedTrust;audienceCooldown=loadedCooldown;
    if(version<25){
      // Old saves have no lifetime counter. Recover the minimum count from
      // currently existing children. Previously lost colonies cannot be
      // reconstructed, but new losses will not reset progress.
      for(City& parent:newCities)
        for(const City& child:newCities)
          if(child.parentX==parent.x&&child.parentY==parent.y)
            ++parent.foundedColonies;
      for(City& parent:newAiCities)
        for(const City& child:newAiCities)
          if(child.parentX==parent.x&&child.parentY==parent.y&&
             child.owner==parent.owner)
            ++parent.foundedColonies;
    }
    world=std::move(newWorld);settler=newSettler;army=std::move(newArmy);
    cities=std::move(newCities);aiCities=std::move(newAiCities);known=nextKnown;
    turn=nturn;citySerial=nserial;gold=ngold;tax=ntax;science=nscience;
    beakers=nbeakers;research=nresearch;government=Government(ngov);
    pendingGovernment=Government(npending);anarchyTurns=nanarchy;
    aiCivilizations=nai;wars=loadedWars;activeUnit=nactive;
    aiSettlementSerial=loadedAiSerial;aiKnown=loadedAiKnown;aiBeakers=loadedAiBeakers;
    aiResearch=loadedAiResearch;aiGold=loadedAiGold;contacted=loadedContacted;embassies=loadedEmbassies;
    aiGovernments=parsedAiGovernments;aiStateReligions=parsedAiFaiths;
    diplomacyScreen=false;diplomaticCivilization=-1;
    playerCivilization=loadedCivilization;civilizationSelection=false;
    stateReligion=loadedReligion;religionChoiceTech=loadedChoice;
    religionFounders=loadedFounders;holyX=loadedHX;holyY=loadedHY;
    religionScreen=(religionChoiceTech==4||religionChoiceTech==5||religionChoiceTech==6||religionChoiceTech==34);
    if(activeUnit>=int(army.size())||activeUnit< -2)activeUnit=-2;
    selectedX=std::clamp(nx,0,MW-1);selectedY=std::clamp(ny,0,MH-1);
    cityScreen=advisorScreen=researchScreen=taxScreen=governmentScreen=false;
    mainMenu=false;
    int w=1280,h=800;SDL_GetRenderOutputSize(renderer,&w,&h);
    centerOn(selectedX,selectedY,w,h);
    message="Loaded slot "+std::to_string(menuSlot);
    updateTitle();
  }

  void newGame() {
    while(!completedProjects.empty())completedProjects.pop();
    world.assign(MW*MH,Tile{});cities.clear();aiCities.clear();army.clear();
    settler=Unit{};activeUnit=-1;turn=1;citySerial=1;
    gold=20;tax=40;science=50;beakers=0;research=0;known.fill(false);
    government=Despotism;pendingGovernment=Despotism;anarchyTurns=0;
    wars.fill(false);warSince.fill(0);diplomaticTrust.fill(0);audienceCooldown.fill(0);
    for(auto& row:aiKnown)row.fill(false);
    aiBeakers.fill(0);aiResearch.fill(-1);aiGold.fill(20);
    aiGovernments.fill(Despotism);aiStateReligions.fill(-1);
    contacted.fill(false);embassies.fill(false);diplomacyScreen=false;
    diplomaticCivilization=-1;aiSettlementSerial=1;
    faithPressureTurns.fill(0);faithPressureReligion.fill(-1);
    philosophyFirstClaimed=false;philosophyBonusOpen=false;philosophyBonusPage=0;
    conquestChoiceOpen=false;conquestTechOpen=false;
    conquestTechSource=-1;conquestTechPage=0;
    pendingFaithDemand=-1;faithDemandOpen=false;
    stateReligion=-1;religionChoiceTech=-1;religionScreen=false;
    religionFounders.fill(-1);holyX.fill(-1);holyY.fill(-1);
    pendingProphetFaith.fill(-1);
    cityScreen=advisorScreen=researchScreen=taxScreen=governmentScreen=false;
    rng.seed(42+unsigned(menuSlot)*37);
    generate();
    for(int i=0;i<requestedOpponents;i++){
      int x=std::clamp(MW/2+11+(i%2)*8,0,MW-1);
      int y=std::clamp(MH/2+6+(i/2)*9,0,MH-1);
      at(x,y).terrain=Grassland;
      Unit pioneer;pioneer.x=x;pioneer.y=y;pioneer.fromX=x;pioneer.fromY=y;
      pioneer.kind=0;pioneer.hostile=true;
      pioneer.civilization=(playerCivilization+1+i)%13;
      army.push_back(pioneer);
    }
    aiCivilizations=requestedOpponents;mainMenu=false;
    int w=1280,h=800;SDL_GetRenderOutputSize(renderer,&w,&h);
    centerOn(settler.x,settler.y,w,h);
    message=std::string("Playing as ")+CIV_NAMES[playerCivilization]+" against "+std::to_string(aiCivilizations)+" AI civilizations";
    updateTitle();
  }

  void handleMenuClick(float mx,float my,int w,int h){
    float x=std::max(30.f,w*.5f-260),y=std::max(45.f,h*.5f-250);
    if(mx>=x+38&&mx<x+470&&my>=y+75&&my<y+113){
      if(mx>=x+220)menuSlot=std::clamp(1+(int)((mx-(x+220))/65),1,3);
    }else if(my>=y+115&&my<y+152){
      if(mx>=x+352&&mx<x+400)
        requestedOpponents=std::max(0,requestedOpponents-1);
      else if(mx>=x+410&&mx<x+458)
        requestedOpponents=std::min(4,requestedOpponents+1);
    }else if(mx>=x+45&&mx<x+475&&my>=y+165&&my<y+165+5*55){
      int index=(int)((my-(y+165))/55);
      if(index==0){civilizationSelection=true;civilizationCursor=playerCivilization;}else if(index==1)loadGame();
      else if(index==2)saveGame();else if(index==3)mainMenu=false;
      else if(index==4)running=false;
    }
  }

  void drawFileMenu(int w) {
    rect(0,0,(float)(w-PANEL),28,{.12f,.17f,.23f,1});
    rect(4,2,70,24,fileMenuOpen?SDL_FColor{.43f,.38f,.23f,1}:SDL_FColor{.26f,.30f,.31f,1});
    label(16,10,"File");
    rect(82,2,110,24,religionScreen?SDL_FColor{.43f,.38f,.23f,1}:SDL_FColor{.26f,.30f,.31f,1});
    label(92,10,"Religion");
    if(!fileMenuOpen)return;
    rect(4,29,280,181,{.09f,.13f,.19f,1});
    rect(8,33,272,173,{.20f,.25f,.31f,1});
    label(16,42,"SAVE / LOAD GAME",{1,.89f,.54f,1});
    for(int i=1;i<=3;i++) {
      float x=14+(i-1)*87;
      rect(x,65,82,27,menuSlot==i?SDL_FColor{.48f,.40f,.20f,1}:SDL_FColor{.31f,.34f,.36f,1});
      label(x+9,74,"Slot "+std::to_string(i));
    }
    rect(14,103,118,33,{.25f,.43f,.30f,1});label(29,115,"SAVE");
    rect(143,103,118,33,{.27f,.35f,.52f,1});label(159,115,"LOAD");
    rect(14,147,247,25,{.35f,.30f,.29f,1});label(27,155,"Close menu");
    label(14,186,"F5: Save  F9: Load",{.83f,.84f,.82f,1});
  }

  bool handleFileMenuClick(float mx,float my) {
    if(mx>=4&&mx<74&&my>=0&&my<29){fileMenuOpen=!fileMenuOpen;return true;}
    if(mx>=82&&mx<192&&my>=0&&my<29){
      religionScreen=!religionScreen;fileMenuOpen=false;
      cityScreen=advisorScreen=researchScreen=taxScreen=governmentScreen=false;
      return true;
    }
    if(!fileMenuOpen)return false;
    if(mx>=14&&mx<275&&my>=65&&my<92) {
      int slot=int((mx-14)/87)+1;
      if(slot>=1&&slot<=3)menuSlot=slot;
    } else if(mx>=14&&mx<132&&my>=103&&my<136) {saveGame();fileMenuOpen=false;}
    else if(mx>=143&&mx<261&&my>=103&&my<136) {loadGame();fileMenuOpen=false;}
    else if(mx>=14&&mx<261&&my>=147&&my<172)fileMenuOpen=false;
    else if(mx>284||my>210)fileMenuOpen=false;
    return true;
  }
