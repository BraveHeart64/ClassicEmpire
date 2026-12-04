// Classic Empire: game core methods
// Included inside class Game by main.cpp.

  bool completionVisible() const {return !completedProjects.empty();}

  void closeCompletion(bool goToCity) {
    if(completedProjects.empty())return;
    if(bazaarMoviePlaying)return; // Show completion popup after cinematic.
    CompletionNotice done=completedProjects.front();completedProjects.pop();
    if(goToCity){
      selectedX=done.x;selectedY=done.y;
      int w=1280,h=800;SDL_GetRenderOutputSize(renderer,&w,&h);
      centerOn(done.x,done.y,w,h);
      cityScreen=true;
      productionUnitScroll=productionBuildingScroll=0;
    }
  }

  Tile& at(int x,int y) {
    return world[y*MW+x];
  }

  const Tile& at(int x,int y) const {
    return world[y*MW+x];
  }

  bool valid(int x,int y)const {
    return x>=0&&y>=0&&x<MW&&y<MH;
  }

  void diamond(float cx,float cy,SDL_FColor c) {
    SDL_Vertex v[4]= {
      {
        {
          cx,cy-TH/2.f
        },c, {
          0,0
        }
      }, {
        {
          cx+TW/2.f,cy
        },c, {
          0,0
        }
      }, {
        {
          cx,cy+TH/2.f
        },c, {
          0,0
        }
      }, {
        {
          cx-TW/2.f,cy
        },c, {
          0,0
        }
      }
    };
    int ix[]= {
      0,1,2,0,2,3
    };
    SDL_RenderGeometry(renderer,nullptr,v,4,ix,6);
  }

  void reveal(int x,int y) {
    for(int dy=-3;dy<=3;dy++)for(int dx=-3;dx<=3;dx++)if(valid(x+dx,y+dy)&&dx*dx+dy*dy<=10)at(x+dx,y+dy).explored=true;
  }

  bool workedElsewhere(const City& city,int tx,int ty)const {
    for(const auto& other:cities) {
      if(&other==&city)continue;
      if(other.x==tx&&other.y==ty)return true;
      for(int index:other.workedTiles) {
        int dx=index%5-2,dy=index/5-2;
        if(other.x+dx==tx&&other.y+dy==ty)return true;
      }
    }
    return false;
  }

  static int goldUpkeep(const Unit& u) {
    if(!militaryUnit(u))return 1; // Settlers and caravans also cost gold.
    return u.kind==1?1:u.kind==2?1:u.kind==3?2:u.kind==4?2:3;
  }

  int playerMilitaryCount() const {
    int count=0;
    for(const Unit& u:army)if(u.alive&&!u.hostile&&militaryUnit(u))++count;
    return count;
  }

  int playerPopulation() const {
    int count=0;
    for(const City& c:cities)count+=c.population;
    return count;
  }

  int playerGoldUpkeep() const {
    int cost=settler.alive?goldUpkeep(settler):0;
    for(const Unit& u:army)if(u.alive&&!u.hostile)cost+=goldUpkeep(u);
    return cost;
  }

  int settlerPopulationCost(bool ai=false,int civ=-1) const {
    const Government gov=ai&&civ>=0&&civ<13?aiGovernments[civ]:government;
    return gov==Despotism?3:(gov==Communism||gov==Fundamentalism?1:2);
  }

  int expansionThreshold(const City& parent,bool ai=false,int civ=-1) const {
    return 5+activeColonies(parent,ai,civ);
  }

  int cost(int x,int y)  {
    Tile& t=at(x,y);
    if(t.road||t.river)return 1;
    switch(t.terrain) {
      case Forest:case Hills:return 6;
      case Mountains:return 9;
      default:return 3;
    }
  }

  void found() {
    Unit* u=active();
    if(!u||u->kind!=0||u->fortified||!u->alive||u->moves<=0) {
      message="Select an active Settler to found a city";
      return;
    }
    if(cityAt(u->x,u->y)||std::any_of(aiCities.begin(),aiCities.end(),[&](const City& c){return c.x==u->x&&c.y==u->y;})||at(u->x,u->y).terrain==Ocean) {
      message="Cannot found a city here";
      return;
    }
    const int cx=u->x,cy=u->y;
    std::string name=defaultCityName(playerCivilization,citySerial-1);
    ++citySerial;
    City city {
    };
    city.x=cx;
    city.y=cy;
    city.name=name;
    city.owner=-1;
    city.population=1;
    city.farmers=1;
    if(cityAt(u->homeX,u->homeY)){city.parentX=u->homeX;city.parentY=u->homeY;}
    // Only a successful foundation increments the originating city's counter.
    // Resolve the parent before pushing (push_back may invalidate references).
    if(City* parent=cityAt(u->homeX,u->homeY))
      ++parent->foundedColonies;
    cities.push_back(city);
    u->alive=false;
    // Consumed settler must not appear on map, minimap or in unit selection.
    if(activeUnit==-1) {
      activeUnit=-2;
      for(int i=0;i<(int)army.size();++i)if(army[i].alive&&!army[i].hostile) {
        activeUnit=i;
        break;
      }
    }
    else  {
      activeUnit=-2;
      if(settler.alive)activeUnit=-1;
      else for(int i=0;i<(int)army.size();++i)if(army[i].alive&&!army[i].hostile) {
        activeUnit=i;
        break;
      }
    }
    selectedX=cx;
    selectedY=cy;
    cityScreen=true;
    beginCityRename();
    garrisonPage=0;
    showAwayUnits=false;
    reveal(cx,cy);
    message=name+" founded";
    updateTitle();
  }

  static const char* religiousBuildingName(int religion) {
    switch (religion) {
      case 0: return "Parthenon";       // Greek Mythology
      case 1: return "Aztec Pyramid";   // Aztec Mythology
      case 2: return "Synagogue";       // Judaism
      case 3: return "Church";          // Christianity
      case 4: return "Mosque";          // Islam
      case 5: return "Mandir";
      case 6: return "Shinto Shrine";
      case 7: return "Buddhist Temple";          // Hinduism
      default: return "Temple";
    }
  }

  bool unlocked(int i)const {
    return ITEMS[i].tech<0||known[ITEMS[i].tech];
  }

  void endOrNext() {
    if(allUnitsDone()) {
      nextTurn();
      return;
    }
    std::vector<int> ids;
    if(settler.alive&&!settler.fortified&&!settler.sleeping&&settler.moves>0&&!settler.ordersDone)ids.push_back(-1);
    for(int i=0;i<(int)army.size();++i)if(army[i].alive&&!army[i].hostile&&!army[i].fortified&&!army[i].sleeping&&army[i].moves>0&&!army[i].ordersDone)ids.push_back(i);
    if(ids.empty()) {
      nextTurn();
      return;
    }
    auto it=std::find(ids.begin(),ids.end(),activeUnit);
    activeUnit=(it==ids.end()||++it==ids.end())?ids.front():*it;
    Unit* u=active();
    selectedX=u->x;
    selectedY=u->y;
    int w=1280,h=800;
    SDL_GetRenderOutputSize(renderer,&w,&h);
    centerOn(u->x,u->y,w,h);
    updateTitle();
    message="Enter: next unmoved unit; end turn when all units finished";
  }

  void nextTurn() {
    ++turn;
    for(int civ=0;civ<13;civ++)if(!rivalAlive(civ)){wars[civ]=false;warSince[civ]=0;audienceCooldown[civ]=0;}
    religionTurn();
    holyCityIncome();
    applyFaithPressure();
    if((government==Fundamentalism||government==DivineRight)&&stateReligion<0){government=Monarchy;pendingGovernment=Monarchy;message="State religion lost: government reverted to Monarchy";}
    aiEconomyTurn();
    aiSettlerTurn();
    aiTurn();
    if(government==Anarchy) {
      if(--anarchyTurns<=0) {
        government=pendingGovernment;
        capRates();
        message=std::string("Government established: ")+GOVERNMENT_NAMES[government];
      }
    }
    if(settler.alive) {
      progressImprovement(settler);
      if(settler.sleeping) {
        settler.hp=std::min(settler.maxHp,settler.hp+1);
        if(settler.hp>=settler.maxHp)settler.sleeping=false;
      }
      settler.moves=settler.sleeping?0:FULL_MOVE;
      settler.ordersDone=settler.sleeping||settler.fortified||settler.improvement!=0;
      if(settler.improvement)settler.moves=0;
    }
    for(auto& u:army) {
      if(!u.alive||u.hostile)continue;
      progressImprovement(u);
      if(u.sleeping) {
        u.hp=std::min(u.maxHp,u.hp+1);
        if(u.hp>=u.maxHp)u.sleeping=false;
      }
      u.moves=(u.sleeping||u.fortified)?0:unitMoveAllowance(u.kind)*FULL_MOVE;
      u.ordersDone=u.sleeping||u.fortified||u.improvement!=0;
      if(u.improvement)u.moves=0;
    }
    // Gold maintenance is charged once per civilization turn, even if there
    // are no cities. A negative treasury is allowed as debt.
    gold-=playerGoldUpkeep();
    int totalSupport=0;
    for(int cityIndex=0;cityIndex<(int)cities.size();++cityIndex) {
      auto& c=cities[cityIndex];
      // Actual worked-tile yields from the interactive city radius.
      Yield yields=cityYield(c);
      int food=yields.food,shields=yields.shields,trade=yields.trade;
      const int support=unitSupportForCity(cityIndex);
      shields=std::max(0,shields-support);
      // Civil disorder disrupts production and trade until happiness improves.
      if(cityDisorder(c))shields/=2;
      totalSupport+=support;
      int corruption=0;
      if(government==Despotism)corruption=trade*std::min(50,cityDistance(c)*2)/100;
      else if(government==Monarchy||government==DivineRight)corruption=trade*std::min(30,cityDistance(c))/100;
      else if(government==Communism)corruption=trade/10;
      else if(government==Anarchy)corruption=trade;
      trade=std::max(0,trade-corruption);
      if(cityDisorder(c))trade/=2;
      // Specialists contribute directly to science and treasury, not trade.
      if(c.buildings&(1u<<10))food+=2; // Aqueduct bonus
      c.food+=food;
      if(c.production==SCIENCE_FOCUS && scienceFocusRate(c)==0)c.production=WEALTH_FOCUS;
      if(isCityFocus(c.production)) {
        // Continuous projects consume this turn's net shields; no unit is trained.
        if(c.production==WEALTH_FOCUS)gold+=shields/2;
        else if(c.production==SCIENCE_FOCUS)beakers+=(government==Fundamentalism?c.population*scienceFocusRate(c)/2:c.population*scienceFocusRate(c));
        // Luxury improves contentment immediately via unhappyCitizens().
      } else c.shields+=shields;
      c.trade+=trade;
      // Marketplace and Library amplify their city's respective trade allocation.
      const int cityGold=government==Anarchy?0:trade*tax/100;
      const int cityScience=government==Anarchy?0:trade*science/100;
      const int marketplaceBonus=cityGold/2;
      gold+=5+cityGold+((c.buildings&(1u<<8))?marketplaceBonus:0)
          +((c.buildings&(1u<<BANK))?2*marketplaceBonus:0)
          +(government==Fundamentalism?__builtin_popcount(c.sanctuaries)*marketplaceBonus:0); // religious buildings count as marketplaces
      gold-=cityMaintenance(c);
      if(government==DivineRight&&(c.buildings&(1u<<7)))gold+=3; // Temples collect tithes
      for(const auto& dest:c.tradeDestinations) {
        auto own=std::find_if(cities.begin(),cities.end(),[&](const City& other){return other.x==dest.first&&other.y==dest.second;});
        if(own!=cities.end()){gold+=caravanTradeValue(*own);continue;}
        if(true){
          auto foreign=std::find_if(aiCities.begin(),aiCities.end(),[&](const City& other){return other.x==dest.first&&other.y==dest.second;});
          if(foreign!=aiCities.end()&&!atWarWith(aiOwnerOfCity(*foreign)))gold+=caravanTradeValue(*foreign);
        }
      }
      const int scienceIncome=cityScience+((c.buildings&(1u<<9))?cityScience/2:0);
      beakers+=government==Fundamentalism?scienceIncome/2:scienceIncome;
      // Games award a modest treasury bonus each turn for 15 turns.
      if(c.gamesTurns>0) {gold+=5+2*c.population;--c.gamesTurns;}
      if(c.gamesCooldown>0)--c.gamesCooldown;
      gold+=c.taxCollectors*3;
      beakers+=c.scientists*4;
      // Each citizen eats two food; starvation reduces population.
      c.food-=2*c.population+activeSettlerFoodCost(c);
      if(c.food<0) {
        if(c.population>1) {
          --c.population;
          c.food=0;
        }
        else c.food=0;
      }
      if(c.farmers+c.scientists+c.taxCollectors>c.population) {
        int excess=c.farmers+c.scientists+c.taxCollectors-c.population;
        while(excess>0&&c.farmers>0) {
          --c.farmers;
          --excess;
        }
        while(excess>0&&c.scientists>0) {
          --c.scientists;
          --excess;
        }
        while(excess>0&&c.taxCollectors>0) {
          --c.taxCollectors;
          --excess;
        }
      }
      // Stored food persists and carries surplus over the growth threshold.
      // Cities grow automatically when enough food accumulates.
      while(c.food>=10*c.population&&c.population<((c.buildings&(1u<<10))?15:8)) {
        c.food-=10*c.population;
        ++c.population;
        ++c.farmers;
        message=c.name+" grew to population "+std::to_string(c.population);
      }
      // If another city completed the one-per-world wonder, don't trap this
      // city's production queue on an impossible project.
      if(c.production==BAZAAR_WONDER && bazaarExists() && !(c.buildings&(1u<<BAZAAR_WONDER))){
        c.production=WEALTH_FOCUS;
        message=c.name+" switched to Wealth: the Grand Bazaar was already built";
      }
      const Item& item=ITEMS[c.production];
      if(c.lastCompletedTurn!=turn&&!isCityFocus(c.production)&&c.shields>=item.cost &&
         (c.production!=7 || nextSanctuaryReligion(c)>=0) &&
         (c.production!=BAZAAR_WONDER || !bazaarExists())) {
        c.lastCompletedTurn=turn;
        c.shields-=item.cost;
        if(item.building) {
          c.buildings|=(1u<<c.production);
          if(c.production==7)completeSanctuary(c);
          if(c.production==BAZAAR_WONDER){
            bazaarMoviePlaying=true;
            bazaarMovieStarted=SDL_GetTicks();
          }
          message=c.name+" completed "+cityProductionName(c,c.production);
          completedProjects.push({c.x,c.y,c.name,cityProductionName(c,c.production),c.production});
        }
        else  {
          if(c.production==0&&!canTrainSettler(c)) {
            c.shields=item.cost;
            message=c.name+" needs population "+std::to_string(expansionThreshold(c))+" to train Settlers";
          }
          else if(navalUnit(c.production) && !isCoastalCity(c)) {
            c.shields=item.cost;
            message=c.name+" needs a coastal location to build ships";
          }
          else if(c.population<=1) {
            c.shields=item.cost;
            message=c.name+" needs population 2 to train units";
          }
          else  {
            for(int n=0;n<(c.production==0?settlerPopulationCost():1);++n)draftCitizen(c);
            Unit u;
            u.x=c.x;
            u.y=c.y;
            u.kind=c.production;
            if(navalUnit(u.kind)) {
              constexpr int dx[4]={1,-1,0,0},dy[4]={0,0,1,-1};
              bool launched=false;
              for(int k=0;k<4;++k){
                int x=c.x+dx[k],y=c.y+dy[k];
                if(!valid(x,y)||at(x,y).terrain!=Ocean)continue;
                bool occupied=false;
                for(const Unit& other:army)if(other.alive&&other.x==x&&other.y==y){occupied=true;break;}
                if(!occupied){u.x=x;u.y=y;launched=true;break;}
              }
              if(!launched){c.shields+=item.cost;message=c.name+" has no free ocean tile to launch its ship";continue;}
            }
            u.fromX=u.x;u.fromY=u.y;
            if(c.production==MISSIONARY)u.missionaryFaith=stateReligion;
            u.homeX=c.x;u.homeY=c.y;
            u.veteran=(c.buildings&(1u<<6))!=0;
            u.moves=0;
            army.push_back(u);
            if(activeUnit==-2)activeUnit=(int)army.size()-1;
            message=c.name+" trained "+item.name;
            completedProjects.push({c.x,c.y,c.name,item.name,c.production});
          }
        }
        if(item.building)c.production=1;
      }
    }
    // Anarchy stops normal tax/research collection.
    if(government!=Anarchy) {
      // City trade is allocated above so Marketplace/Library can apply locally.
    }
    if(research>=0&&research<TECH_COUNT&&!known[research]&&beakers>=12+research*7) {
      beakers-=12+research*7;
      known[research]=true;
      if(research==20&&!philosophyFirstClaimed){
        philosophyFirstClaimed=true;
        philosophyBonusOpen=true;philosophyBonusPage=0;
        message="Our great philosophers have inspired a free discovery!";
      }

      if ((research == 4 || research == 5 || research == 6 || research == 34) &&
          religionUnclaimedForTechnology(research)) {
        religionChoiceTech = research;
        religionScreen = true;
      }
      message=std::string("Discovered: ")+TECHS[research];
      research=-1;
    }
    activeUnit=-2;
    selectNextReady();
  }

  void updateTitle() {
    std::string s="Classic Empire 3.0 | Turn "+std::to_string(turn)+" | ";
    Unit* u=active();
    s+=u?"Selected unit "+std::to_string(activeUnit)+" movement "+std::to_string(u->moves)+"/3":"No unit selected";
    s+=" | B: city | R: road | C: city screen | Enter: next turn";
    SDL_SetWindowTitle(window,s.c_str());
  }

  public:  bool init() {
    if(!SDL_Init(SDL_INIT_VIDEO)) {
      SDL_Log("SDL_Init failed: %s",SDL_GetError());
      return false;
    }
    window=SDL_CreateWindow("Classic Empire",1280,800,SDL_WINDOW_RESIZABLE);
    if(!window) {
      SDL_Log("Window failed: %s",SDL_GetError());
      return false;
    }
    renderer=SDL_CreateRenderer(window,nullptr);
    if(!renderer) {
      SDL_Log("Renderer failed: %s",SDL_GetError());
      return false;
    }
    SDL_SetRenderVSync(renderer,1);
    char exe[PATH_MAX];
    ssize_t n=readlink("/proc/self/exe",exe,sizeof(exe)-1);
    if(n>0) {
      exe[n]='\0';
      videoDir=std::filesystem::path(exe).parent_path().parent_path()/"assets"/"advisors";
    }
    if(!std::filesystem::exists(videoDir))videoDir="assets/advisors";
    terrainDir=videoDir.parent_path()/"terrain";
    auto iconDir=videoDir.parent_path()/"icons";
    const char* filenames[]= {
      "ocean.bmp","grassland.bmp","plains.bmp","forest.bmp","hills.bmp","mountains.bmp"
    };
    for(int i=0;i<6;i++) {
      SDL_Surface* surface=SDL_LoadBMP((terrainDir/filenames[i]).string().c_str());
      if(surface) {
        SDL_SetSurfaceColorKey(surface,true,SDL_MapSurfaceRGB(surface,255,0,255));
        terrainTextures[i]=SDL_CreateTextureFromSurface(renderer,surface);
        SDL_DestroySurface(surface);
      }
    }
    // Animated Bazaar wonder: BMP sprite sheet (6 columns x 4 rows).
    {
      const auto sheetPath=videoDir.parent_path()/"wonders"/"bazaar_sheet.bmp";
      SDL_Surface* surface=SDL_LoadBMP(sheetPath.string().c_str());
      if(surface){
        bazaarSpriteSheet=SDL_CreateTextureFromSurface(renderer,surface);
        SDL_DestroySurface(surface);
      } else SDL_Log("Optional Bazaar sprite sheet missing: %s",sheetPath.string().c_str());
    }
    auto citiesDir=videoDir.parent_path()/"cities";
    for(int tier=0;tier<3;tier++)for(int variant=0;variant<3;variant++) {
      std::string name="city_"+std::to_string(tier)+"_"+std::to_string(variant)+".bmp";
      SDL_Surface* surface=SDL_LoadBMP((citiesDir/name).string().c_str());
      if(surface) {
        SDL_SetSurfaceColorKey(surface,true,SDL_MapSurfaceRGB(surface,255,0,255));
        cityTextures[tier][variant]=SDL_CreateTextureFromSurface(renderer,surface);
        SDL_DestroySurface(surface);
      }
    }
    for(int a=0;a<5;a++)for(int era=0;era<ERA_COUNT;era++)for(int f=0;f<FRAME_COUNT;f++) {
      char name[100];
      std::snprintf(name,sizeof(name),"sprites/advisor_%d_era%d_f%02d.bmp",a+1,era,f);
      SDL_Surface* frameSurface=SDL_LoadBMP((videoDir/name).string().c_str());
      if(frameSurface) {
        advisorFrames[a][era][f]=SDL_CreateTextureFromSurface(renderer,frameSurface);
        SDL_DestroySurface(frameSurface);
      }
    }
    for(int i=0;i<5;i++) {
      SDL_Surface* surf=SDL_LoadBMP((iconDir/("unit_"+std::to_string(i)+".bmp")).string().c_str());
      if(surf) {
        SDL_SetSurfaceColorKey(surf,true,SDL_MapSurfaceRGB(surf,255,0,255));
        unitTextures[i]=SDL_CreateTextureFromSurface(renderer,surf);
        SDL_DestroySurface(surf);
      }
    }
    for(int i=0;i<12;i++) {
      SDL_Surface* surf=SDL_LoadBMP((iconDir/("item_"+std::to_string(i)+".bmp")).string().c_str());
      if(surf) {
        SDL_SetSurfaceColorKey(surf,true,SDL_MapSurfaceRGB(surf,255,0,255));
        itemTextures[i]=SDL_CreateTextureFromSurface(renderer,surf);
        SDL_DestroySurface(surf);
      }
    }
    for(int i=0;i<TECH_COUNT;i++) {
      SDL_Surface* surf=SDL_LoadBMP((iconDir/("tech_"+std::to_string(i)+".bmp")).string().c_str());
      if(surf) {
        techTextures[i]=SDL_CreateTextureFromSurface(renderer,surf);
        SDL_DestroySurface(surf);
      }
    }
    {
      SDL_Surface* surface=SDL_LoadBMP((iconDir/"war_elephant.bmp").string().c_str());
      if(surface){
        SDL_SetSurfaceColorKey(surface,true,SDL_MapSurfaceRGB(surface,255,0,255));
        elephantTexture=SDL_CreateTextureFromSurface(renderer,surface);
        SDL_DestroySurface(surface);
      }
    }
    auto unitsDir=videoDir.parent_path()/"units";
    const char* newSpriteNames[]={"trireme","caravan","chariot","horseman","knight"};
    for(int i=0;i<5;i++){
      SDL_Surface* surface=SDL_LoadBMP((unitsDir/(std::string(newSpriteNames[i])+".bmp")).string().c_str());
      if(surface){
        SDL_SetSurfaceColorKey(surface,true,SDL_MapSurfaceRGB(surface,255,0,255));
        newUnitSprites[i]=SDL_CreateTextureFromSurface(renderer,surface);
        SDL_DestroySurface(surface);
      }
    }

    // v4.0.55: Load 16 animation poses for each upgraded unit and faith.
    auto upgradedDir=unitsDir/"v4055";
    for(int kind=0;kind<29;kind++)for(int frame=0;frame<16;frame++){
      char name[64];std::snprintf(name,sizeof(name),"unit_%d_f%02d.bmp",kind,frame);
      SDL_Surface* surface=SDL_LoadBMP((upgradedDir/name).string().c_str());
      if(surface){
        if(kind==0)SDL_SetSurfaceColorKey(surface,true,SDL_MapSurfaceRGB(surface,255,0,255));
        SDL_SetSurfaceColorKey(surface,true,SDL_MapSurfaceRGB(surface,255,0,255));
        upgradedFrames[kind][frame]=SDL_CreateTextureFromSurface(renderer,surface);
        SDL_DestroySurface(surface);
        if(upgradedFrames[kind][frame])SDL_SetTextureScaleMode(upgradedFrames[kind][frame],SDL_SCALEMODE_NEAREST);
      }
    }
    for(int faith=0;faith<8;faith++)for(int frame=0;frame<16;frame++){
      char name[64];std::snprintf(name,sizeof(name),"faith_%d_f%02d.bmp",faith,frame);
      SDL_Surface* surface=SDL_LoadBMP((upgradedDir/name).string().c_str());
      if(surface){SDL_SetSurfaceColorKey(surface,true,SDL_MapSurfaceRGB(surface,255,0,255));faithFrames[faith][frame]=SDL_CreateTextureFromSurface(renderer,surface);SDL_DestroySurface(surface);}
    }
    for(int i=0;i<5;i++)for(int j=0;j<16;j++) {
      char name[80];
      std::snprintf(name,sizeof(name),"unit_%d_f%02d.bmp",i,j);
      SDL_Surface* surface=SDL_LoadBMP((unitsDir/name).string().c_str());
      if(surface) {
        SDL_SetSurfaceColorKey(surface,true,SDL_MapSurfaceRGB(surface,255,0,255));
        unitFrames[i][j]=SDL_CreateTextureFromSurface(renderer,surface);
        SDL_DestroySurface(surface);
      }
    }
    auto culturesDir=videoDir.parent_path()/"cultures";
    for(int civ=0;civ<13;civ++)for(int kind=0;kind<5;kind++)for(int frame=0;frame<16;frame++){
      char file[80];std::snprintf(file,sizeof(file),"unit_%d_f%02d.bmp",kind,frame);
      SDL_Surface* surface=SDL_LoadBMP((culturesDir/std::to_string(civ)/file).string().c_str());
      if(surface){
        SDL_SetSurfaceColorKey(surface,true,SDL_MapSurfaceRGB(surface,255,0,255));
        culturalFrames[civ][kind][frame]=SDL_CreateTextureFromSurface(renderer,surface);
        SDL_DestroySurface(surface);
      }
    }
    generate();
    // A few stationary neutral hostile Warriors demonstrate combat.
    for(int dx : {5,8,11}) {
      int x=settler.x+dx,y=settler.y+2;
      if(valid(x,y)) {
        at(x,y).terrain=Grassland;
        Unit foe;
        foe.x=x;
        foe.y=y;
        foe.fromX=x;
        foe.fromY=y;
        foe.kind=1;
        foe.hostile=true;
        foe.hp=3;
        foe.maxHp=3;
        army.push_back(foe);
      }
    }
    saveDir="saves";
    centerOn(settler.x,settler.y,1280,800);
    updateTitle();
    return true;
  }

  void run() {
    while(running) {
      SDL_Event e;
      while(SDL_PollEvent(&e)) {
        if(e.type==SDL_EVENT_QUIT)running=false;
        if(e.type==SDL_EVENT_TEXT_INPUT&&namingCity){
          std::string extra=e.text.text;
          if(cityNameDraft.size()+extra.size()<=40)cityNameDraft+=extra;
          continue;
        }
        if(bazaarMoviePlaying){
          if(e.type==SDL_EVENT_KEY_DOWN && (e.key.key==SDLK_ESCAPE || e.key.key==SDLK_RETURN || e.key.key==SDLK_SPACE))bazaarMoviePlaying=false;
          else if(e.type==SDL_EVENT_MOUSE_BUTTON_DOWN)bazaarMoviePlaying=false;
          continue; // Prevent game actions while the cinematic is showing.
        }
        if(e.type==SDL_EVENT_KEY_DOWN&&!e.key.repeat) {
          SDL_Keycode k=e.key.key;
          if(missionaryTargetOpen){
            if(k==SDLK_ESCAPE){missionaryTargetOpen=false;continue;}
            if(k>=SDLK_1&&k<=SDLK_7){
              int target=int(k-SDLK_1)-1;
              City* targetCity=cityAt(missionaryCityX,missionaryCityY);
              if(!targetCity)for(City& c:aiCities)if(c.x==missionaryCityX&&c.y==missionaryCityY){targetCity=&c;break;}
              Unit* missionary=active();
              if(targetCity&&missionary&&missionary->kind==MISSIONARY&&missionary->moves>0){
                int distance=std::abs(targetCity->x-missionary->x)+std::abs(targetCity->y-missionary->y);
                if(distance<=1 && missionaryMission(*missionary,*targetCity,target)){
                  missionary->moves=0;missionary->ordersDone=true;
                }else message="Mission failed: target unavailable or city too far";
              }
              missionaryTargetOpen=false;continue;
            }
            continue;
          }
          if(k==SDLK_X&&!mainMenu&&conquestVictory()&&!victoryDismissed){victoryDismissed=true;continue;}
          if(namingCity){
            if(k==SDLK_RETURN||k==SDLK_KP_ENTER)finishCityRename(true);
            else if(k==SDLK_ESCAPE)finishCityRename(false);
            else if(k==SDLK_BACKSPACE&&!cityNameDraft.empty())cityNameDraft.pop_back();
            continue;
          }
          if(!mainMenu&&completionVisible()){
            if(k==SDLK_RETURN||k==SDLK_KP_ENTER||k==SDLK_ESCAPE)closeCompletion(false);
            else if(k==SDLK_G)closeCompletion(true);
            continue;
          }
          if(mainMenu){
            if(civilizationSelection){
              if(k==SDLK_ESCAPE)civilizationSelection=false;
              else if(k==SDLK_RETURN||k==SDLK_KP_ENTER){playerCivilization=civilizationCursor;civilizationSelection=false;newGame();}
              else if(k==SDLK_LEFT)civilizationCursor=(civilizationCursor+12)%13;
              else if(k==SDLK_RIGHT)civilizationCursor=(civilizationCursor+1)%13;
              else if(k==SDLK_UP)civilizationCursor=(civilizationCursor+10)%13;
              else if(k==SDLK_DOWN)civilizationCursor=(civilizationCursor+3)%13;
              continue;
            }
            if(k>=SDLK_1&&k<=SDLK_3)menuSlot=int(k-SDLK_1)+1;
            else if(k==SDLK_MINUS||k==SDLK_LEFT||k==SDLK_KP_MINUS)
              requestedOpponents=std::max(0,requestedOpponents-1);
            else if(k==SDLK_EQUALS||k==SDLK_PLUS||k==SDLK_RIGHT||k==SDLK_KP_PLUS)
              requestedOpponents=std::min(4,requestedOpponents+1);
            else if(k==SDLK_N){civilizationSelection=true;civilizationCursor=playerCivilization;}else if(k==SDLK_L)loadGame();
            else if(k==SDLK_S)saveGame();else if(k==SDLK_Q)running=false;
            else if(k==SDLK_ESCAPE)mainMenu=false;
            continue;
          }
          if(k==SDLK_F5){saveGame();continue;}
          if(diplomacyScreen){
            if(k==SDLK_ESCAPE||k==SDLK_D){diplomacyScreen=false;continue;}
            if(k==SDLK_B){diplomaticCivilization=-1;continue;}
            if(diplomaticCivilization<0){
              if(k>=SDLK_1&&k<=SDLK_9){
                int requested=int(k-SDLK_1),slot=0;
                for(int civ=0;civ<13;civ++)if(rivalInGame(civ)){
                  if(slot++==requested){
                    if(contacted[civ]&&rivalAlive(civ))diplomaticCivilization=civ;
                    else message=rivalAlive(civ)?"You have not met this civilization":"This civilization has been defeated";
                    break;
                  }
                }
              }
              continue;
            }
            if(!rivalAlive(diplomaticCivilization)){diplomaticCivilization=-1;message="Civilization defeated";continue;}
            if(k==SDLK_TAB){
              int current=diplomaticCivilization;
              for(int i=1;i<=13;i++){
                int next=(current+i)%13;
                if(rivalInGame(next)&&contacted[next]&&rivalAlive(next)){diplomaticCivilization=next;break;}
              }
            }else if(k==SDLK_E){
              if(!embassies[diplomaticCivilization]&&gold>=50){gold-=50;embassies[diplomaticCivilization]=true;message="Embassy established";}
              else message="Embassy already exists or insufficient gold";
            }else if(k==SDLK_A){
              int civ=diplomaticCivilization;
              const int duration=wars[civ]?(warSince[civ]>0?turn-warSince[civ]:0):0;
              if(turn<audienceCooldown[civ])message="Envoy refuses another audience so soon";
              else if(wars[civ]&&duration<25)message="Audience rejected: war must last 25 turns";
              else if(diplomaticTrust[civ]<-4&&duration<35)message="Audience rejected: your aggression is remembered";
              else {
                audienceCooldown[civ]=turn+5;
                if(wars[civ]){wars[civ]=false;warSince[civ]=0;diplomaticTrust[civ]=std::min(5,diplomaticTrust[civ]+1);message="Audience accepted: peace negotiated";}
                else message="Audience accepted: diplomatic relations continue";
              }
            }else if(k==SDLK_P){wars[diplomaticCivilization]=!wars[diplomaticCivilization];warSince[diplomaticCivilization]=wars[diplomaticCivilization]?turn:0;if(wars[diplomaticCivilization])diplomaticTrust[diplomaticCivilization]-=2;message=wars[diplomaticCivilization]?"War declared":"Peace treaty signed";}
            continue;
          }
          if(faithDemandOpen){
            if(k==SDLK_A||k==SDLK_RETURN||k==SDLK_KP_ENTER)answerFaithDemand(true);
            else if(k==SDLK_R||k==SDLK_ESCAPE)answerFaithDemand(false);
            continue;
          }
          if(k==SDLK_X&&conquestVictory()&&!victoryDismissed){victoryDismissed=true;continue;}
          if(k==SDLK_P){
            Unit* prophet=active();
            if(prophet&&prophet->kind==PROPHET){
              bool founded=false;
              for(City& c:cities)if(useProphet(*prophet,c)){founded=true;break;}
              if(!founded)message="Move your Prophet beside a friendly city with an unclaimed faith";
              continue;
            }
          }
          if(k==SDLK_M){
            Unit* missionary=active();
            if(missionary&&missionary->kind==MISSIONARY&&missionary->moves>0){
              City* target=nullptr;
              for(City& c:cities)if(std::abs(c.x-missionary->x)+std::abs(c.y-missionary->y)<=1){target=&c;break;}
              if(!target)for(City& c:aiCities)if(std::abs(c.x-missionary->x)+std::abs(c.y-missionary->y)<=1){target=&c;break;}
              if(target){missionaryCityX=target->x;missionaryCityY=target->y;missionaryTargetOpen=true;}
              else message="Move Missionary adjacent to a city first";
            }
            continue;
          }
          if(k==SDLK_D){diplomaticCivilization=-1;diplomacyScreen=true;continue;}
          if(k==SDLK_F10){fileMenuOpen=!fileMenuOpen;continue;}
          if(fileMenuOpen){if(k==SDLK_ESCAPE)fileMenuOpen=false;continue;}
          if(k==SDLK_F8){
            religionScreen = !religionScreen;
            if (religionScreen && religionChoiceTech < 0) {
              // Reopen a missed founding opportunity, if any remain.
              for (int tech : {4, 5, 6, 34}) {
                if (known[tech] && religionUnclaimedForTechnology(tech)) {
                  bool foundedThisGroup = false;
                  for (int id = 0; id < RELIGION_COUNT; ++id)
                    if (religionTechnology(id) == tech && religionFounders[id] == 0)
                      foundedThisGroup = true;
                  if (!foundedThisGroup) {
                    religionChoiceTech = tech;
                    break;
                  }
                }
              }
            }
            researchScreen=taxScreen=governmentScreen=advisorScreen=false;
            continue;
          }
          if(religionScreen) {
            if(k>=SDLK_1&&k<=SDLK_8)foundReligion(int(k-SDLK_1));
            else if(k==SDLK_R) {
              int next=stateReligion;
              for(int j=0;j<RELIGION_COUNT;j++) {
                int r=(stateReligion+1+j)%RELIGION_COUNT;
                if(std::any_of(cities.begin(),cities.end(),[&](const City& c){return (c.religions&(1u<<r))!=0;})) {next=r;break;}
              }
              if(next>=0)adoptReligion(next);
              else message="No religions in your cities";
            }
            else if(k==SDLK_ESCAPE)religionScreen=false;
            continue;
          }
          if(philosophyBonusOpen){
            const auto options=philosophyBonusOptions();
            const int pages=std::max(1,(int(options.size())+8)/9);
            if(options.empty()){philosophyBonusOpen=false;continue;}
            if(k==SDLK_LEFT||k==SDLK_PAGEUP)philosophyBonusPage=std::max(0,philosophyBonusPage-1);
            else if(k==SDLK_RIGHT||k==SDLK_PAGEDOWN)philosophyBonusPage=std::min(pages-1,philosophyBonusPage+1);
            else if(k>=SDLK_1&&k<=SDLK_9){
              int index=philosophyBonusPage*9+int(k-SDLK_1);
              if(index<int(options.size()))awardPhilosophyBonus(options[index]);
            }
            continue;
          }
          if(conquestTechOpen){
            auto choices=conquestTechOptions(conquestTechSource);
            const int pages=std::max(1,(int(choices.size())+8)/9);
            if(k==SDLK_LEFT||k==SDLK_PAGEUP)conquestTechPage=std::max(0,conquestTechPage-1);
            else if(k==SDLK_RIGHT||k==SDLK_PAGEDOWN)conquestTechPage=std::min(pages-1,conquestTechPage+1);
            else if(k>=SDLK_1&&k<=SDLK_9){
              int index=conquestTechPage*9+int(k-SDLK_1);
              if(index<int(choices.size()))finishConquestTech(choices[index]);
            }
            continue;
          }
          if(conquestChoiceOpen){
            if(k==SDLK_K || k==SDLK_RETURN || k==SDLK_KP_ENTER){
              conquestChoiceOpen=false;
              offerConquestTech();
              if(!conquestTechOpen)message="City kept. You may manage its production.";
            } else if(k==SDLK_R){
              selectedX=conquestChoiceX;selectedY=conquestChoiceY;
              conquestChoiceOpen=false;
              razeSelectedCity();
              offerConquestTech();
            } else message="Captured city: K to keep, R to raze";
            continue;
          }
          if(k==SDLK_F9){loadGame();continue;}
          if(k==SDLK_ESCAPE) {
            if(advisorScreen||researchScreen||taxScreen||governmentScreen) {
              advisorScreen=researchScreen=taxScreen=governmentScreen=false;
            }
            else if(cityScreen){if(cityViewMode)cityViewMode=false;else cityScreen=false;}
            else mainMenu=true;
          }
          else if(k==SDLK_C) {
            garrisonPage=0;
            selectedImprovement=-1;
            showAwayUnits=false;
            cityScreen=!cityScreen;
            cityViewMode=false;
            advisorScreen=researchScreen=taxScreen=governmentScreen=false;
          }
          else if(k==SDLK_V) {
            advisorScreen=!advisorScreen;
            cityScreen=researchScreen=taxScreen=governmentScreen=false;
          }
          else if(k==SDLK_K) {
            researchScreen=!researchScreen;
            cityScreen=advisorScreen=taxScreen=governmentScreen=false;
          }
          else if(k==SDLK_T) {
            taxScreen=!taxScreen;
            cityScreen=advisorScreen=researchScreen=governmentScreen=false;
          }
          else if(k==SDLK_G) {
            governmentScreen=!governmentScreen;
            cityScreen=advisorScreen=researchScreen=taxScreen=false;
          }
          else if(advisorScreen) {
            if(k>=SDLK_1&&k<=SDLK_5) {
              advisor=(int)(k-SDLK_1);
              stopAdvisor();
            }
            else if(k==SDLK_P)startAdvisor();
            else if(k==SDLK_S)stopAdvisor();
          }
          else if(governmentScreen) {
            if(k>=SDLK_1&&k<=SDLK_8){int g=(int)(k-SDLK_1);if(g!=Anarchy)startRevolution((Government)g);}
          }
          else if(researchScreen) {
            if(k==SDLK_LEFT)techScrollX=std::max(0,techScrollX-170);
            if(k==SDLK_RIGHT)techScrollX=std::min(5000,techScrollX+170);
            if(k==SDLK_UP)techScrollY=std::max(0,techScrollY-140);
            if(k==SDLK_DOWN)techScrollY=std::min(3000,techScrollY+140);
          }
          else if(taxScreen) {
            if(k==SDLK_LEFT)tax=std::max(0,tax-10);
            if(k==SDLK_RIGHT)tax=std::min({taxCap(),100-science,tax+10});
            if(k==SDLK_UP)science=std::min({taxCap(),100-tax,science+10});
            if(k==SDLK_DOWN)science=std::max(0,science-10);
          }
          else if(cityScreen) {
            if(k==SDLK_R){
              if(pendingRazeX==selectedX && pendingRazeY==selectedY)razeSelectedCity();
              else {pendingRazeX=selectedX;pendingRazeY=selectedY;message="Press R again to permanently raze this city (no undo)";}
              continue;
            }
            pendingRazeX=pendingRazeY=-1;
            if(k==SDLK_V){cityViewMode=!cityViewMode;continue;}
            if(cityViewMode)continue;
            if(k==SDLK_L){removeSelectedImprovement(false);continue;}
            if(k==SDLK_J){removeSelectedImprovement(true);continue;}
            if(k==SDLK_H){
              City* c=cityAt(selectedX,selectedY);
              if(c&&c->sanctuaries){
                int current=c->sanctuaryReligion;
                for(int step=1;step<=RELIGION_COUNT;step++){
                  int r=(current+step+RELIGION_COUNT)%RELIGION_COUNT;
                  if(c->sanctuaries&(1u<<r)){c->sanctuaryReligion=r;selectedImprovement=7;message=std::string("Selected temple: ")+religiousBuildingName(r);break;}
                }
              }
              continue;
            }
            if(k==SDLK_N)beginCityRename();
            else if(k==SDLK_G)hostGames();
            else if(k==SDLK_B)rushBuyProduction();
            else if(k==SDLK_F)assignCitizen(0);
            else if(k==SDLK_S)assignCitizen(1);
            else if(k==SDLK_X)assignCitizen(2);
            else if((k>=SDLK_1&&k<=SDLK_9)||k==SDLK_0) {
              City* c=cityAt(selectedX,selectedY);
              int i=k==SDLK_0?9:(int)(k-SDLK_1);
              if(c&&canBuildInCity(*c,i))c->production=i;
            }
          }
          else  {
            if(k==SDLK_P) {
              if(diplomaticCivilization<0||!contacted[diplomaticCivilization]||!rivalAlive(diplomaticCivilization)){message="Choose a contacted civilization with D first";continue;}
              wars[diplomaticCivilization]=!wars[diplomaticCivilization];
              warSince[diplomaticCivilization]=wars[diplomaticCivilization]?turn:0;
              if(wars[diplomaticCivilization])diplomaticTrust[diplomaticCivilization]-=2;
              message=wars[diplomaticCivilization]?"War declared: opposing units may attack":"Peace treaty signed: no attacks or hostile movement";
              updateTitle();
              continue;
            }
            switch(k) {
              case SDLK_LEFT:move(-1,1);
              break;
              case SDLK_RIGHT:move(1,-1);
              break;
              case SDLK_UP:move(-1,-1);
              break;
              case SDLK_DOWN:move(1,1);
              break;
              case SDLK_KP_7:move(-1,0);
              break;
              case SDLK_KP_9:move(0,-1);
              break;
              case SDLK_KP_1:move(0,1);
              break;
              case SDLK_KP_3:move(1,0);
              break;
              case SDLK_KP_8:move(-1,-1);
              break;
              case SDLK_KP_2:move(1,1);
              break;
              case SDLK_KP_4:move(-1,1);
              break;
              case SDLK_KP_6:move(1,-1);
              break;
              case SDLK_RETURN:case SDLK_KP_ENTER:endOrNext();
              break;
              case SDLK_TAB:cycleUnit();
              break;
              case SDLK_H:cameraY-=48;
              break;
              case SDLK_B:found();
              break;
              case SDLK_R:road();
              break;
              case SDLK_T:establishTradeRoute();
              break;
              case SDLK_X:pillage();
              break;
              case SDLK_I:irrigate();
              break;
              case SDLK_M:mine();
              break;
              case SDLK_F:fortify();
              break;
              case SDLK_W:if(active()&&active()->sleeping)sleepUnit();
              else if(active()&&active()->fortified)fortify();
              else cameraY+=48;
              break;
              case SDLK_S:sleepUnit();
              break;
              case SDLK_DELETE:disbandUnit(activeUnit);
              break;
              case SDLK_A:cameraX+=48;
              break;
              case SDLK_D:cameraX-=48;
              break;
              default:break;
            }
          }
        }
        if(e.type==SDL_EVENT_MOUSE_BUTTON_DOWN&&e.button.button==SDL_BUTTON_RIGHT&&!mainMenu&&!cityScreen&&!advisorScreen&&!researchScreen&&!taxScreen&&!governmentScreen) {
          int w=1280,h=800;
          SDL_GetRenderOutputSize(renderer,&w,&h);
          // Context menu applies to a unit at the clicked map position.
          float sx=e.button.x-cameraX,sy=e.button.y-cameraY;
          int gx=(int)std::round((sx/(TW*.5f)+sy/(TH*.5f))*.5f);
          int gy=(int)std::round((sy/(TH*.5f)-sx/(TW*.5f))*.5f);
          unitContextMenu=false;
          contextUnit=-2;
          if(valid(gx,gy)) {
            for(int i=0;i<(int)army.size();++i)if(army[i].alive&&!army[i].hostile&&army[i].x==gx&&army[i].y==gy&&army[i].fortified) {
              contextUnit=i;
              break;
            }
            if(contextUnit>=0) {
              unitContextMenu=true;
              contextX=std::clamp(e.button.x,0.f,(float)w-150);
              contextY=std::clamp(e.button.y,0.f,(float)h-65);
            }
          }
        }
        if(e.type==SDL_EVENT_MOUSE_BUTTON_DOWN&&e.button.button==SDL_BUTTON_LEFT) {
          if(mainMenu){int w=1280,h=800;SDL_GetRenderOutputSize(renderer,&w,&h);
            if(civilizationSelection){
              float left=std::max(40.f,(w-760.f)*.5f),top=std::max(30.f,(h-650.f)*.5f);
              float mx=e.button.x,my=e.button.y;
              if(my>=top+553&&my<top+603){
                if(mx>=left+38&&mx<left+368){playerCivilization=civilizationCursor;civilizationSelection=false;newGame();}
                else if(mx>=left+391&&mx<left+721)civilizationSelection=false;
              } else for(int i=0;i<13;i++){
                float x=left+35+(i%3)*240,y=top+95+(i/3)*86;
                if(mx>=x&&mx<x+220&&my>=y&&my<y+72){civilizationCursor=i;break;}
              }
            }else handleMenuClick(e.button.x,e.button.y,w,h);continue;}
          if(completionVisible()){
            int w=1280,h=800;SDL_GetRenderOutputSize(renderer,&w,&h);
            float x=(w-PANEL-480)*.5f,y=(h-245)*.5f;
            if(e.button.y>=y+173&&e.button.y<y+217){
              if(e.button.x>=x+24&&e.button.x<x+229)closeCompletion(true);
              else if(e.button.x>=x+249&&e.button.x<x+454)closeCompletion(false);
            }
            continue;
          }
          if(religionScreen){
            float x=90,y=90;
            if(e.button.x>=x+20&&e.button.x<x+600&&e.button.y>=y+150&&e.button.y<y+150+RELIGION_COUNT*31){
              int id=int((e.button.y-(y+150))/31);
              if(id>=0&&id<RELIGION_COUNT)adoptReligion(id);
            }
            continue;
          }
          if(handleFileMenuClick(e.button.x,e.button.y))continue;
          if(unitContextMenu) {
            if(e.button.x>=contextX&&e.button.x<contextX+145&&e.button.y>=contextY&&e.button.y<contextY+52&&contextUnit>=0&&contextUnit<(int)army.size()) {
              activeUnit=contextUnit;
              fortify();
            }
            unitContextMenu=false;
            continue;
          }
          int w=1280,h=800;
          SDL_GetRenderOutputSize(renderer,&w,&h);
          if(advisorScreen) {
            float x=90,y=90,bw=(float)(w-PANEL-160),mx=e.button.x,my=e.button.y;
            float bx=x+bw-205;
            if(mx>=bx&&mx<bx+188&&my>=y+65&&my<y+65+5*54) {
              int idx=(int)((my-(y+65))/54);
              if(idx>=0&&idx<5) {
                advisor=idx;
                stopAdvisor();
              }
            }
            else if(mx>=x+20&&mx<x+160&&my>=y+379&&my<y+411)startAdvisor();
            else if(mx>=x+175&&mx<x+315&&my>=y+379&&my<y+411)stopAdvisor();
          }
          else if(cityScreen) {
            City* c=cityAt(selectedX,selectedY);
            float bx=std::max(12.f,(w-PANEL-950)*.5f),by=std::max(8.f,(h-710)*.5f);
            float bw=std::min(950.f,(float)(w-PANEL-24)),left=bx+18,py=by+58+352;
            float mx=e.button.x,my=e.button.y;
            if(cityViewMode){
              if(mx>=bx+bw-180&&mx<bx+bw&&my>=by&&my<by+55)cityViewMode=false;
              continue;
            }
            if(mx>=bx+bw-180&&mx<bx+bw&&my>=by&&my<by+48){cityViewMode=true;continue;}
            float rx=left+286,top=by+58;
            if(c&&mx>=rx+350&&mx<rx+530&&my>=top+185&&my<top+221&&(c->buildings&(1u<<11)))hostGames();
            else if(c&&mx>=rx+12&&mx<rx+292&&my>=top+236&&my<top+263)rushBuyProduction();
            else if(c&&mx>=left+18&&mx<left+18+5*46&&my>=top+49&&my<top+49+5*27) {
              int col=(int)((mx-(left+18))/46),row=(int)((my-(top+49))/27);
              if(col>=0&&col<5&&row>=0&&row<5)toggleCityTile(*c,row*5+col);
            }
            else if(c&&mx>=rx+10&&mx<rx+345&&my>=top+43&&my<top+167) {
              std::vector<int> completed;
              for(int i=5;i<=BAZAAR_WONDER;i++)if(i<=11||i==BAZAAR_WONDER)if(c->buildings&(1u<<i))completed.push_back(i);
              if(c->buildings&(1u<<CITY_WALLS))completed.push_back(CITY_WALLS);
              if(c->buildings&(1u<<BANK))completed.push_back(BANK);
              if(!completed.empty()) {
                auto found=std::find(completed.begin(),completed.end(),selectedImprovement);
                int pos=found==completed.end()?0:int(found-completed.begin());
                pos=(pos+(mx<rx+210?int(completed.size())-1:1))%int(completed.size());
                selectedImprovement=completed[pos];
                message=improvementDescription(selectedImprovement,*c);
              }
            }
            else if(c&&mx>=rx&&mx<rx+bw-322&&my>=top+273&&my<top+349) {
              auto ids=showAwayUnits?cityAwayUnits(*c):cityGarrison(*c);
              int pages=std::max(1,((int)ids.size()+2)/3);
              if(my<top+294) {
                if(mx>=rx+5&&mx<rx+115) {
                  showAwayUnits=false;
                  garrisonPage=0;
                }
                else if(mx>=rx+120&&mx<rx+230) {
                  showAwayUnits=true;
                  garrisonPage=0;
                }
                else if(mx>=rx+bw-405) {
                  if(mx<rx+bw-379)garrisonPage=std::max(0,garrisonPage-1);
                  else garrisonPage=std::min(pages-1,garrisonPage+1);
                }
              }
              else {
                int slot=(int)((mx-(rx+10))/((bw-345)/3.f));
                if(slot>=0&&slot<3) {
                  float gx=rx+10+slot*((bw-345)/3.f);
                  if(mx>=gx&&mx<gx+(bw-354)/3.f&&my>=top+333){
                    int index=garrisonPage*3+slot;
                    auto ids=showAwayUnits?cityAwayUnits(*c):cityGarrison(*c);
                    if(index<(int)ids.size()){
                      if(mx>=gx+132)disbandUnit(ids[index]);
                      else cityGarrisonAction(index,mx>=gx+62,w,h);
                    }
                  }
                }
              }
            }
            else if(c&&mx>=left&&mx<left+267&&my>=by+58+328&&my<by+58+353) {
              int job=(int)((mx-left)/89);
              if(job>=0&&job<3)assignCitizen(job);
            }
            else if(c&&mx>=left&&mx<left+bw-36&&my>=py+28&&my<py+206) {
              const float panelW=bw-36,step=156.f;
              const int section=my<py+112?0:1;
              const float baseY=py+(section==0?28:133);
              if(my>=baseY&&my<baseY+73) {
                int& scroll=section==0?productionUnitScroll:productionBuildingScroll;
                const int visible=std::max(1,std::min(3,int((panelW-60)/step)));
                std::vector<int> entries;
                if(section==0){
                  for(int id:CITY_UNIT_ITEMS)if(unlocked(id))entries.push_back(id);
                }else{
                  entries=cityBuildingCards(*c);
                }
                const int maxScroll=std::max(0,(int)entries.size()-visible);
                if(mx<left+29)scroll=std::max(0,scroll-1);
                else if(mx>left+panelW-28)scroll=std::min(maxScroll,scroll+1);
                else {
                  const int slot=int((mx-left-30)/step);
                  int i=-1;
                  const int entryIndex=scroll+slot;
                  if(entryIndex>=0&&entryIndex<(int)entries.size())i=entries[entryIndex];
                  if(slot>=0&&slot<visible&&i>=0)selectCityBuildingCard(*c,i);
                }
              }
            }
          }
          else if(researchScreen) {
            float mx=e.button.x,my=e.button.y,x=90,y=90,bw=(float)(w-PANEL-160);
            const float originX=x+24,originY=y+68;
            if(mx>=originX&&mx<originX+bw-48&&my>=originY&&my<originY+417) {
              auto positions=techPositions();
              for(int i=0;i<TECH_COUNT;i++) {
                float tx=originX+positions[i].x-techScrollX;
                float ty=originY+positions[i].y-techScrollY;
                if(mx>=tx&&mx<tx+190&&my>=ty&&my<ty+48) {
                  if(!chooseTech(i))message=std::string("Prerequisites missing for ")+TECHS[i];
                  break;
                }
              }
            }
          }
          else if(!taxScreen&&!governmentScreen) {
            float left=w-PANEL,cy=470;
            if(e.button.x>=left+18&&e.button.x<=left+124&&e.button.y>=cy+143&&e.button.y<=cy+164)cycleUnit();
            else selectMouse(e.button.x,e.button.y,w,h);
          }
        }
      }
      if(!mainMenu&&!diplomacyScreen)detectFirstContact();
      draw();
      SDL_Delay(1);
    }
  }

  ~Game() {
    for(auto& group:cityTextures)for(auto* t:group)if(t)SDL_DestroyTexture(t);
    for(auto& group:advisorFrames)for(auto& era:group)for(auto* frame:era)if(frame)SDL_DestroyTexture(frame);
    for(auto* texture:terrainTextures)if(texture)SDL_DestroyTexture(texture);
    for(auto* texture:unitTextures)if(texture)SDL_DestroyTexture(texture);
    for(auto& unit:upgradedFrames)for(auto* texture:unit)if(texture)SDL_DestroyTexture(texture);
    for(auto& faith:faithFrames)for(auto* texture:faith)if(texture)SDL_DestroyTexture(texture);
    for(auto* texture:newUnitSprites)if(texture)SDL_DestroyTexture(texture);
    if(elephantTexture)SDL_DestroyTexture(elephantTexture);
    for(auto& frames:unitFrames)for(auto* texture:frames)if(texture)SDL_DestroyTexture(texture);
    for(auto& nation:culturalFrames)for(auto& frames:nation)for(auto* texture:frames)if(texture)SDL_DestroyTexture(texture);
    for(auto* texture:itemTextures)if(texture)SDL_DestroyTexture(texture);
    for(auto* texture:techTextures)if(texture)SDL_DestroyTexture(texture);
    if(bazaarSpriteSheet)SDL_DestroyTexture(bazaarSpriteSheet);
    if(renderer)SDL_DestroyRenderer(renderer);
    if(window)SDL_DestroyWindow(window);
    SDL_Quit();
  }
