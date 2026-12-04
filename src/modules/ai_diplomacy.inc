// Classic Empire: ai diplomacy methods
// Included inside class Game by main.cpp.

  // A rival survives while it has a city or any living unit, including a Settler.
  bool rivalAlive(int civ) const {
    if(civ<0||civ>=13)return false;
    for(const City& city:aiCities)if(aiOwnerOfCity(city)==civ)return true;
    for(const Unit& unit:army)if(unit.alive&&unit.hostile&&unit.civilization==civ)return true;
    return false;
  }
  bool rivalInGame(int civ) const {
    for(int i=0;i<aiCivilizations;i++)
      if((playerCivilization+1+i)%13==civ)return true;
    return false;
  }
  bool conquestVictory() const {
    if(aiCivilizations<=0)return false; // No automatic victory in a solo game.
    for(int civ=0;civ<13;civ++)if(rivalInGame(civ)&&rivalAlive(civ))return false;
    return true;
  }

  bool atWarWith(int civ) const { return civ>=0&&civ<13&&rivalInGame(civ)&&rivalAlive(civ)&&wars[civ]; }

  bool enemyCityAtWar(int x,int y) const {
    for(const City& c:aiCities)if(c.x==x&&c.y==y)return atWarWith(aiOwnerOfCity(c));
    return false;
  }

  bool canTrainSettler(const City& parent,bool ai=false,int civ=-1) const {
    if(parent.population<expansionThreshold(parent,ai,civ) || parent.population<=settlerPopulationCost(ai,civ))return false;
    // Multiple Settlers are allowed. Each active Settler from this city is
    // already counted by activeColonies() in expansionThreshold().
    // Do not globally block production because another Settler exists.
    return true;
  }

  int aiMilitaryCount(int civ) const {
    int count=0;
    for(const Unit& u:army)
      if(u.alive&&u.hostile&&u.civilization==civ&&militaryUnit(u))++count;
    return count;
  }

  int aiPopulation(int civ) const {
    int count=0;
    for(const City& c:aiCities)if(aiOwnerOfCity(c)==civ)count+=c.population;
    return count;
  }

  int aiGoldUpkeep(int civ) const {
    int cost=0;
    for(const Unit& u:army)
      if(u.alive&&u.hostile&&u.civilization==civ)cost+=goldUpkeep(u);
    return cost;
  }

  int aiCityNameIndex(int civ) const {
    int count=0;
    for(const City& c:aiCities)if(aiOwnerOfCity(c)==civ)++count;
    return count;
  }

  static int improvementMaintenance(int id) {
    switch(id){
      case 5:return 1; // Granary
      case 6:return 1; // Barracks
      case 7:return 1; // Religious sanctuary
      case 8:return 2; // Marketplace
      case 9:return 2; // Library
      case 10:return 2; // Aqueduct
      case 11:return 3; // Colosseum
      default:return 0;
    }
  }

  // The Bazaar is unique worldwide.  Its owner pays no Marketplace upkeep.
  bool bazaarOwnedBy(int owner) const {
    for(const City& c:cities)if(c.owner==owner && (c.buildings&(1u<<BAZAAR_WONDER)))return true;
    for(const City& c:aiCities)if(aiOwnerOfCity(c)==owner && (c.buildings&(1u<<BAZAAR_WONDER)))return true;
    return false;
  }
  bool bazaarExists() const {
    for(const City& c:cities)if(c.buildings&(1u<<BAZAAR_WONDER))return true;
    for(const City& c:aiCities)if(c.buildings&(1u<<BAZAAR_WONDER))return true;
    return false;
  }
  int cityMaintenance(const City& city) const {
    int total=0;
    for(int i=5;i<=11;i++)if(city.buildings&(1u<<i)) {
      if(i==8 && bazaarOwnedBy(city.owner))continue;
      total+=improvementMaintenance(i);
    }
    if(city.buildings&(1u<<20))total+=3;
    if(city.buildings&(1u<<21))total+=4;
    if(city.buildings&(1u<<BANK))total+=3;
    return total;
  }

  std::pair<int,int> nextAiStep(int sx,int sy,int tx,int ty) const {
    if(!valid(sx,sy)||!valid(tx,ty)||(sx==tx&&sy==ty))return {sx,sy};
    constexpr int count=MW*MH;
    std::array<bool,count> occupied{};
    if(settler.alive&&valid(settler.x,settler.y))occupied[settler.y*MW+settler.x]=true;
    for(const Unit& other:army)
      if(other.alive&&valid(other.x,other.y))occupied[other.y*MW+other.x]=true;
    const int start=sy*MW+sx,goal=ty*MW+tx;
    if(occupied[goal])return {sx,sy};
    std::array<int,count> previous;
    previous.fill(-1);
    std::queue<int> frontier;
    previous[start]=start;
    frontier.push(start);
    constexpr int directions[8][2]={{0,-1},{1,0},{0,1},{-1,0},
                                    {1,-1},{1,1},{-1,1},{-1,-1}};
    bool found=false;
    int examined=0;
    while(!frontier.empty()&&examined++<count){
      const int current=frontier.front();frontier.pop();
      if(current==goal){found=true;break;}
      const int x=current%MW,y=current/MW;
      for(const auto& d:directions){
        const int nx=x+d[0],ny=y+d[1];
        if(!valid(nx,ny)||at(nx,ny).terrain==Ocean)continue;
        const int next=ny*MW+nx;
        if(previous[next]!=-1||occupied[next])continue;
        if(d[0]!=0&&d[1]!=0&&at(x+d[0],y).terrain==Ocean&&
           at(x,y+d[1]).terrain==Ocean)continue;
        previous[next]=current;
        frontier.push(next);
      }
    }
    if(!found)return {sx,sy};
    int step=goal;
    while(previous[step]!=start)step=previous[step];
    return {step%MW,step/MW};
  }

  void aiEconomyTurn(){
    std::array<int,13> cityCounts{};
    for(City& city:aiCities){
      int civ=aiOwnerOfCity(city);
      if(civ>=0)++cityCounts[civ];
      // AI cities grow over time, so producing a Settler does not permanently
      // trap a city at population one.
      city.food+=3-activeSettlerFoodCost(city,true,civ);
      // Food support is real: prolonged shortages can shrink AI cities too.
      if(city.food<0){
        if(city.population>1){--city.population;city.farmers=std::min(city.farmers,city.population);}
        city.food=0;
      }
      // AI cities can choose peaceful continuous production instead of troops.
      const int own=aiOwnerOfCity(city);
      const bool overArmy=own>=0&&aiMilitaryCount(own)>=aiPopulation(own);
      const bool poor=own>=0&&aiGold[own]<10;
      if(overArmy||poor){
        city.production=(poor || scienceFocusRate(city)==0)?WEALTH_FOCUS:SCIENCE_FOCUS;
      }else if(city.production==WEALTH_FOCUS||city.production==SCIENCE_FOCUS){
        city.production=1;
      }
      if(city.production==WEALTH_FOCUS){
        if(own>=0)aiGold[own]+=2; // Half of four base shields.
      }else if(city.production==SCIENCE_FOCUS){
        if(own>=0)aiBeakers[own]+=(aiGovernments[own]==Fundamentalism?city.population*scienceFocusRate(city)/2:city.population*scienceFocusRate(city));
      }else if(city.production==LUXURY_FOCUS){
        // Focus on happiness: no unit production this turn.
      }else city.shields+=4; // Existing provisional AI shield economy.
      if(city.food>=12+city.population*4 && city.population<15){
        city.food=0;++city.population;++city.farmers;
      }
    }
    for(int civ=0;civ<13;civ++){
      if(!cityCounts[civ])continue;
      const int excess=std::max(0,aiMilitaryCount(civ)-aiPopulation(civ));
      const int unrestPenalty=std::min(cityCounts[civ]*2,excess);
      int improvementBills=0;
      for(const City& c:aiCities)if(aiOwnerOfCity(c)==civ)improvementBills+=cityMaintenance(c);
      aiGold[civ]+=5*cityCounts[civ]-unrestPenalty-aiGoldUpkeep(civ)-improvementBills;
      aiBeakers[civ]+=(aiGovernments[civ]==Fundamentalism?std::max(0,4*cityCounts[civ]-excess)/2:std::max(0,4*cityCounts[civ]-excess));
      for(const City& c:aiCities)if(aiOwnerOfCity(c)==civ){
        const int marketBonus=2; // AI provisional economy: half of four base commerce
        if(c.buildings&(1u<<8))aiGold[civ]+=marketBonus;
        if(c.buildings&(1u<<BANK))aiGold[civ]+=2*marketBonus;
        if(aiGovernments[civ]==Fundamentalism)aiGold[civ]+=__builtin_popcount(c.sanctuaries)*marketBonus;
      }
      // Gold debt is a strategic warning: AI production stops until recovered.
      // A minimum of one defender per city is still permitted in wartime.
      auto canLearn=[&](int t){
        return t>=0&&t<TECH_COUNT&&!aiKnown[civ][t]&&
          (TECH_PREREQ[t]<0||aiKnown[civ][TECH_PREREQ[t]])&&
          (TECH_PREREQ2[t]<0||aiKnown[civ][TECH_PREREQ2[t]]);
      };
      if(!canLearn(aiResearch[civ])){
        aiResearch[civ]=-1;
        for(int t=0;t<TECH_COUNT;t++)if(canLearn(t)){aiResearch[civ]=t;break;}
      }
      int t=aiResearch[civ];
      if(t>=0&&aiBeakers[civ]>=12+t*7){
        aiBeakers[civ]-=12+t*7;
        aiKnown[civ][t]=true;
        if(t==20&&!philosophyFirstClaimed){
          philosophyFirstClaimed=true;
          // AI selects the first currently eligible unresearched technology.
          for(int bonus=0;bonus<TECH_COUNT;bonus++)if(bonus!=t&&!aiKnown[civ][bonus]&&
            (TECH_PREREQ[bonus]<0||aiKnown[civ][TECH_PREREQ[bonus]])&&
            (TECH_PREREQ2[bonus]<0||aiKnown[civ][TECH_PREREQ2[bonus]])){
            aiKnown[civ][bonus]=true;
            if(contacted[civ])message=std::string(CIV_NAMES[civ])+" gained a free discovery from Philosophy: "+TECHS[bonus];
            break;
          }
        }

        aiResearch[civ]=-1;
        if(contacted[civ])message=std::string(CIV_NAMES[civ])+" discovered "+TECHS[t];
      }
    }
    // Resolve AI religious founding independently for every civilization.
    aiReligionTurn();
    for(int civ=0;civ<13;civ++)if(pendingProphetFaith[civ+1]>=0){
      if(!rivalInGame(civ)||!rivalAlive(civ))continue;
      bool hasProphet=false;
      for(const Unit& u:army)if(u.alive&&u.hostile&&u.civilization==civ&&u.kind==PROPHET)hasProphet=true;
      if(hasProphet)continue;
      for(City& c:aiCities)if(aiOwnerOfCity(c)==civ&&c.population>=2&&
        c.shields>=ITEMS[PROPHET].cost&&c.lastCompletedTurn!=turn){
        c.shields-=ITEMS[PROPHET].cost;c.lastCompletedTurn=turn;
        Unit u;u.kind=PROPHET;u.x=c.x;u.y=c.y;u.fromX=c.x;u.fromY=c.y;
        u.hostile=true;u.civilization=civ;u.moves=3*FULL_MOVE;u.ordersDone=false;
        army.push_back(u);break;
      }
    }

    // Prophets trained in an AI city may establish its holy city this turn.
    // Do not leave them with zero moves: hostile units are not refreshed by
    // the player-only movement reset in nextTurn().
    aiProphetTurn();

    // Real settler construction, movement, and founding occur in aiSettlerTurn().
  }

  void aiSettlerTurn(){
    // Cache city ownership and the exclusion zone once per turn. The old
    // implementation searched every garrison unit for every map tile, for
    // every settler, which could stall the main SDL event thread.
    std::array<int,13> cityCounts{},settlerCounts{};
    std::array<bool,MW*MH> forbidden{};
    auto markCity=[&](const City& c){
      for(int dy=-3;dy<=3;dy++)for(int dx=-3;dx<=3;dx++){
        int x=c.x+dx,y=c.y+dy;
        if(valid(x,y))forbidden[y*MW+x]=true;
      }
    };
    for(const City& c:cities)markCity(c);
    for(const City& c:aiCities){
      markCity(c);
      int civ=aiOwnerOfCity(c);
      if(civ>=0&&civ<13)++cityCounts[civ];
    }
    for(const Unit& u:army)
      if(u.alive&&u.hostile&&u.kind==0&&u.civilization>=0&&u.civilization<13)
        ++settlerCounts[u.civilization];
    // Build a genuine escort if a waiting expansion Settler has no military
    // units in its civilization. No free escort is spawned.
    for(int civ=0;civ<13;civ++)if(settlerCounts[civ]>0&&cityCounts[civ]>0&&aiMilitaryCount(civ)==0){
      for(City& c:aiCities)if(aiOwnerOfCity(c)==civ&&c.population>=2&&
          c.shields>=ITEMS[1].cost&&c.lastCompletedTurn!=turn){
        c.shields-=ITEMS[1].cost;c.lastCompletedTurn=turn;
        draftCitizen(c);
        Unit guard;guard.x=c.x;guard.y=c.y;guard.fromX=c.x;guard.fromY=c.y;
        guard.homeX=c.x;guard.homeY=c.y;
        guard.kind=1;guard.hostile=true;guard.civilization=civ;
        army.push_back(guard);break;
      }
    }
    // Training a Settler consumes shields and one citizen; no free cities.
    for(int civ=0;civ<13;civ++){
      if(cityCounts[civ]==0||settlerCounts[civ]>=1)continue;
      for(City& c:aiCities)if(aiOwnerOfCity(c)==civ&&canTrainSettler(c,true,civ)&&aiGold[civ]>=0){
        if(c.shields<ITEMS[0].cost||c.lastCompletedTurn==turn)continue;
        c.lastCompletedTurn=turn;
        c.shields-=ITEMS[0].cost;
        for(int n=0;n<settlerPopulationCost(true,civ);++n)draftCitizen(c);
        Unit u;u.x=c.x;u.y=c.y;u.fromX=c.x;u.fromY=c.y;
        u.kind=0;u.hostile=true;u.civilization=civ;u.homeX=c.x;u.homeY=c.y;
        army.push_back(u);++settlerCounts[civ];
        if(contacted[civ])message=std::string(CIV_NAMES[civ])+" trained a Settler";
        break;
      }
    }
    // Occupancy is updated as settlers move or found cities. Foreign AND
    // friendly units block founding; no settlement may overlap any city.
    std::array<int,MW*MH> occupied{};
    if(settler.alive&&valid(settler.x,settler.y))
      ++occupied[settler.y*MW+settler.x];
    for(const Unit& other:army)
      if(other.alive&&valid(other.x,other.y))
        ++occupied[other.y*MW+other.x];
    const size_t unitCount=army.size();
    for(size_t i=0;i<unitCount;++i){
      Unit& u=army[i];
      if(!u.alive||!u.hostile||u.kind!=0||u.civilization<0||u.civilization>=13)continue;
      const int civ=u.civilization;
      // No arbitrary six-city cap; population and shield rules control growth.
      // The initial settler founds the first city without a free garrison.
      if(cityCounts[civ]==0&&valid(u.x,u.y)&&at(u.x,u.y).terrain!=Ocean&&
         !forbidden[u.y*MW+u.x]&&occupied[u.y*MW+u.x]==1){
        City capital;capital.x=u.x;capital.y=u.y;capital.population=1;
        capital.farmers=1;capital.name=defaultCityName(civ,aiCityNameIndex(civ));capital.owner=civ;
        aiCities.push_back(capital);--occupied[u.y*MW+u.x];
        u.alive=false;++cityCounts[civ];markCity(capital);
        continue;
      }
      // Expansion settlers (unlike the starting settler) must have a live
      // military escort from their own civilization within one tile.
      // Do not allow an unescorted settler to venture into the wilderness.
      int escortIndex=-1;
      int escortDistance=999;
      for(size_t e=0;e<army.size();++e){
        if(e==i)continue;
        const Unit& guard=army[e];
        if(!guard.alive||!guard.hostile||guard.civilization!=civ||
           !militaryUnit(guard))continue;
        const int distance=std::max(std::abs(guard.x-u.x),std::abs(guard.y-u.y));
        if(distance<=1&&distance<escortDistance){escortIndex=(int)e;escortDistance=distance;}
      }
      if(escortIndex<0){
        // An available escort elsewhere in the empire moves toward the
        // Settler; the Settler waits until the rendezvous is complete.
        int closest=-1,best=999999;
        for(size_t e=0;e<army.size();++e){
          if(e==i)continue;
          const Unit& g=army[e];
          if(!g.alive||!g.hostile||g.civilization!=civ||!militaryUnit(g))continue;
          int distance=std::abs(g.x-u.x)+std::abs(g.y-u.y);
          if(distance<best){best=distance;closest=(int)e;}
        }
        if(closest>=0){
          Unit& g=army[closest];
          const auto [gx,gy]=nextAiStep(g.x,g.y,u.x,u.y);
          if((gx!=g.x||gy!=g.y)&&valid(gx,gy)&&
             !(gx==u.x&&gy==u.y)&&occupied[gy*MW+gx]==0){
            --occupied[g.y*MW+g.x];++occupied[gy*MW+gx];
            g.fromX=g.x;g.fromY=g.y;g.x=gx;g.y=gy;
            g.fortified=false;g.animStart=SDL_GetTicks();
          }
        }
        continue;
      }
      struct Site {int x,y,score;};
      std::vector<Site> candidates;
      const int x0=std::max(0,u.x-14),x1=std::min(MW-1,u.x+14);
      const int y0=std::max(0,u.y-14),y1=std::min(MH-1,u.y+14);
      for(int y=y0;y<=y1;++y)for(int x=x0;x<=x1;++x){
        const int pos=y*MW+x;
        if(forbidden[pos]||at(x,y).terrain==Ocean)continue;
        // The settler itself is allowed to occupy its founding site.
        if(occupied[pos]>(x==u.x&&y==u.y?1:0))continue;
        const int distance=std::max(std::abs(x-u.x),std::abs(y-u.y));
        const int quality=at(x,y).terrain==Grassland?30:at(x,y).terrain==Plains?20:5;
        candidates.push_back({x,y,quality-distance*2});
      }
      std::sort(candidates.begin(),candidates.end(),[](const Site& a,const Site& b){
        return a.score>b.score;
      });
      // Hard budget: never let one settler monopolize the SDL main thread.
      // Retry a handful of alternatives when a route is blocked.
      constexpr int maxRoutes=6;
      int routes=0;
      for(const Site& site:candidates){
        if(u.x==site.x&&u.y==site.y){
          if(occupied[u.y*MW+u.x]!=1)continue;
          City colony;colony.x=u.x;colony.y=u.y;colony.population=1;
          colony.farmers=1;
          colony.parentX=u.homeX;colony.parentY=u.homeY;
          colony.name=defaultCityName(civ,aiCityNameIndex(civ));colony.owner=civ;
          ++aiSettlementSerial;
          for(City& parent:aiCities)
            if(parent.x==u.homeX&&parent.y==u.homeY&&aiOwnerOfCity(parent)==civ){
              ++parent.foundedColonies;
              break;
            }
          aiCities.push_back(colony);
          // The founding Settler disappears, leaving its tile available to
          // the escort. Transfer the actual escort into the new city as its
          // permanent fortified garrison (do not spawn a free unit).
          --occupied[u.y*MW+u.x];
          u.alive=false;++cityCounts[civ];markCity(colony);
          Unit& escort=army[escortIndex];
          if(escort.alive && escort.civilization==civ &&
             occupied[colony.y*MW+colony.x]==0){
            --occupied[escort.y*MW+escort.x];
            ++occupied[colony.y*MW+colony.x];
            escort.fromX=escort.x;escort.fromY=escort.y;
            escort.x=colony.x;escort.y=colony.y;
            escort.fortified=true;escort.sleeping=false;
            escort.ordersDone=true;escort.moves=0;
            escort.animStart=SDL_GetTicks();
          }
          if(contacted[civ])message=std::string(CIV_NAMES[civ])+" founded "+colony.name;
          break;
        }
        if(routes++>=maxRoutes)break;
        const auto [nx,ny]=nextAiStep(u.x,u.y,site.x,site.y);
        if(nx==u.x&&ny==u.y)continue;
        const int next=ny*MW+nx;
        if(occupied[next]!=0)continue;
        // The escort follows onto the Settler's vacated tile, maintaining
        // adjacency without sharing an occupied tile.
        Unit& guard=army[escortIndex];
        const int oldX=u.x,oldY=u.y;
        --occupied[oldY*MW+oldX];++occupied[next];
        u.fromX=oldX;u.fromY=oldY;
        u.x=nx;u.y=ny;u.animStart=SDL_GetTicks();
        if(guard.x!=oldX||guard.y!=oldY){
          --occupied[guard.y*MW+guard.x];++occupied[oldY*MW+oldX];
          guard.fromX=guard.x;guard.fromY=guard.y;
          guard.x=oldX;guard.y=oldY;guard.animStart=SDL_GetTicks();
        }
        break;
      }
      // If every candidate is blocked/unreachable, wait until next turn.
    }
  }

  int aiOwnerOfCity(const City& city) const {
    if(city.owner>=0&&city.owner<13)return city.owner;
    // Existing cities lack an owner field. Infer the nation from the original
    // city name prefix or its garrison, then preserve it for new colonies.
    for(int civ=0;civ<13;civ++){
      std::string prefix=CIV_NAMES[civ];
      if(city.name==prefix||city.name.rfind(prefix+" Colony ",0)==0)return civ;
    }
    for(const Unit& u:army)if(u.alive&&u.hostile&&u.x==city.x&&u.y==city.y&&u.civilization>=0)return u.civilization;
    return -1;
  }

  void detectFirstContact(){
    auto nearPlayer=[&](int x,int y){
      if(settler.alive&&std::max(std::abs(x-settler.x),std::abs(y-settler.y))<=2)return true;
      for(const Unit& own:army)if(own.alive&&!own.hostile&&
        std::max(std::abs(x-own.x),std::abs(y-own.y))<=2)return true;
      for(const City& c:cities)if(std::max(std::abs(x-c.x),std::abs(y-c.y))<=2)return true;
      return false;
    };
    for(const City& c:aiCities){
      int civ=aiOwnerOfCity(c);
      if(civ>=0&&civ<13&&rivalInGame(civ)&&rivalAlive(civ)&&!contacted[civ]&&nearPlayer(c.x,c.y)){
        contacted[civ]=true;diplomaticCivilization=civ;diplomacyScreen=true;
        message=std::string("First contact with ")+CIV_NAMES[civ];return;
      }
    }
    for(const Unit& u:army){
      if(!u.alive||!u.hostile||u.civilization<0||u.civilization>=13||!rivalInGame(u.civilization)||!rivalAlive(u.civilization)||contacted[u.civilization])continue;
      bool met=nearPlayer(u.x,u.y);
      if(met){contacted[u.civilization]=true;diplomaticCivilization=u.civilization;
        diplomacyScreen=true;message=std::string("First contact with ")+CIV_NAMES[u.civilization];return;}
    }
  }

  void drawDiplomacy(int w,int h){
    if(!diplomacyScreen)return;
    if(diplomaticCivilization<0){
      float x=std::max(30.f,(w-PANEL-650.f)*.5f),y=std::max(35.f,(h-550.f)*.5f);
      rect(x,y,650,550,{.12f,.15f,.20f,1});
      rect(x+6,y+6,638,49,{.30f,.27f,.19f,1});
      label(x+18,y+23,"DIPLOMACY - CIVILIZATIONS",{1,.91f,.60f,1});
      label(x+20,y+69,"Select a known living civilization (1-9), or press Esc.");
      int slot=0;
      for(int civ=0;civ<13;civ++)if(rivalInGame(civ)){
        float yy=y+111+slot*43;
        rect(x+20,yy-5,610,36,{.19f,.22f,.28f,1});
        std::string name=CIV_NAMES[civ];
        std::string status=!rivalAlive(civ)?"DEFEATED":contacted[civ]?"CONTACTED":"NO CONTACT";
        label(x+33,yy+6,std::to_string(slot+1)+". "+name);
        label(x+390,yy+6,status,{.94f,.82f,.62f,1});
        ++slot;
      }
      if(slot==0)label(x+28,y+135,"No rival civilizations in this game.");
      label(x+20,y+514,"D / ESC: close   1-9: contact living civilization",{.94f,.85f,.69f,1});
      return;
    }
    if(diplomaticCivilization>=13||!rivalAlive(diplomaticCivilization))return;
    int civ=diplomaticCivilization;
    float x=std::max(30.f,(w-PANEL-790.f)*.5f),y=std::max(35.f,(h-600.f)*.5f);
    rect(x,y,790,600,{.12f,.15f,.20f,1});
    rect(x+6,y+6,778,48,{.30f,.27f,.19f,1});
    label(x+18,y+22,std::string("DIPLOMACY - ")+CIV_NAMES[civ],{1,.91f,.60f,1});
    // Stylized original 2D envoy portrait (not copied Civilization II art).
    rect(x+24,y+75,315,390,{.23f,.24f,.31f,1});
    for(int i=0;i<6;i++){
      float sx=x+40+i*49;
      rect(sx,y+125,14,240,{.32f,.31f,.29f,1});
      rect(sx+4,y+100,6,35,{.66f,.64f,.55f,1});
    }
    rect(x+90,y+320,178,125,{.32f+.02f*(civ%4),.26f,.27f+.02f*(civ%3),1});
    rect(x+139,y+202,78,114,{.73f,.56f,.40f,1});
    rect(x+130,y+185,96,35,{.22f,.18f,.15f,1});
    rect(x+151,y+251,8,6,{.08f,.08f,.08f,1});
    rect(x+196,y+251,8,6,{.08f,.08f,.08f,1});
    rect(x+163,y+289,34,3,{.26f,.15f,.14f,1});
    label(x+39,y+437,"ENVOY OF "+std::string(CIV_NAMES[civ]));
    label(x+365,y+90,"Relations: "+std::string(atWarWith(diplomaticCivilization)?"WAR":"PEACE"));
    label(x+365,y+341,std::string("Government: ")+GOVERNMENT_NAMES[aiGovernments[civ]]);
    label(x+365,y+363,std::string("State religion: ")+
      (aiStateReligions[civ]>=0?RELIGION_NAMES[aiStateReligions[civ]]:"None"));
    unsigned faiths=0;
    for(const City& city:aiCities)
      if(aiOwnerOfCity(city)==civ)faiths|=city.religions;
    label(x+365,y+364,"Religions in their cities:");
    int faithIndex=0;
    for(int r=0;r<RELIGION_COUNT;r++)if(faiths&(1u<<r)){
      drawReligionSymbol(r,x+381+faithIndex*32,y+391,0.9f);
      ++faithIndex;
    }
    if(!faithIndex)label(x+365,y+388,"No known religion");

    int military=0;for(const Unit& u:army)if(u.alive&&u.hostile&&u.civilization==civ)military++;
    label(x+365,y+119,"Military: "+std::string(military>=12?"Mighty":military>=6?"Strong":"Developing"));
    label(x+365,y+148,"Embassy: "+std::string(embassies[civ]?"Established":"Not established"));
    if(embassies[civ]){
      int count=0;for(bool t:aiKnown[civ])if(t)++count;
      label(x+365,y+178,"Technologies discovered: "+std::to_string(count));
      int lineNo=0;
      for(int t=0;t<TECH_COUNT&&lineNo<5;t++)if(aiKnown[civ][t]){
        label(x+365,y+204+lineNo*22,TECHS[t]);lineNo++;
      }
    }else label(x+365,y+178,"Technology intelligence requires an embassy");
    rect(x+365,y+408,390,37,{.27f,.39f,.31f,1});
    label(x+380,y+421,"E: ESTABLISH EMBASSY (50 GOLD)");
    rect(x+365,y+452,390,37,{.37f,.30f,.26f,1});
    label(x+380,y+465,"P: WAR / PEACE    A: REQUEST AUDIENCE");
    label(x+26,y+527,"TAB: next living contact    B: civ list    D / ESC: close",{.95f,.89f,.70f,1});
    label(x+26,y+556,atWarWith(civ)?
      "War duration: "+std::to_string(warSince[civ]>0?turn-warSince[civ]:0)+" turns (audience after 25)":
      "Peaceful relations: an audience may be requested",{.9f,.73f,.61f,1});
  }

  // Every rival has a persistent government and state religion, rather than
  // inferring politics from its technology list at diplomacy time.
  void updateAiPoliticalPolicy(){
    for(int civ=0;civ<13;civ++){
      if(!rivalInGame(civ)||!rivalAlive(civ))continue;
      // Culture-specific baseline: constitutional traditions prefer free
      // governments; some imperial traditions prefer monarchy.
      const bool scienceCulture=(civ==1||civ==3||civ==7||civ==8||civ==9||civ==11);
      const bool royalCulture=(civ==0||civ==2||civ==4||civ==5||civ==10);
      Government choice=Despotism;
      if(scienceCulture&&aiKnown[civ][9])choice=Democracy;
      else if(scienceCulture&&aiKnown[civ][8])choice=Republic;
      else if(royalCulture&&aiKnown[civ][7])choice=Monarchy;
      else if(aiKnown[civ][9])choice=Democracy; // science rush
      else if(aiKnown[civ][8])choice=Republic;
      else if(aiKnown[civ][7])choice=Monarchy;
      // Religious regimes only if there is an actual state faith.
      if(aiStateReligions[civ]>=0 && !scienceCulture && aiKnown[civ][11]
          && (civ==5||civ==6))choice=Fundamentalism;
      else if(aiStateReligions[civ]>=0 && royalCulture && aiKnown[civ][7]
          && civ==4)choice=DivineRight;
      aiGovernments[civ]=choice;
      std::array<int,RELIGION_COUNT> totals{};
      for(const City& city:aiCities)if(aiOwnerOfCity(city)==civ)
        for(int r=0;r<RELIGION_COUNT;r++)totals[r]+=city.religionPercent[r]*std::max(1,city.population);
      int dominant=-1;
      for(int r=0;r<RELIGION_COUNT;r++)if(totals[r]>0&&(dominant<0||totals[r]>totals[dominant]))dominant=r;
      int founded=-1;
      for(int r=0;r<RELIGION_COUNT;r++)if(religionFounders[r]==civ+1){founded=r;break;}
      int current=aiStateReligions[civ];
      if(current<0)aiStateReligions[civ]=(founded>=0?founded:dominant);
      // Established state religions only change through the 20-turn
      // population demand, rather than switching instantly on each AI turn.
    }
  }
  int aiPreferredFaith(int civ) const {
    return civ>=0&&civ<13?aiStateReligions[civ]:-1;
  }

  // BFS across walkable land; stop adjacent to a city, avoiding occupied
  // tiles and enemy combat units. Returns {-1,-1} when unreachable.
  std::pair<int,int> missionaryNextStep(const Unit& unit,const City& goal) const {
    const int sx=unit.x,sy=unit.y;
    if(!valid(sx,sy))return {-1,-1};
    std::array<int,MW*MH> previous;previous.fill(-1);
    std::queue<int> frontier;const int origin=sy*MW+sx;
    previous[origin]=origin;frontier.push(origin);
    const int dx[4]={1,-1,0,0},dy[4]={0,0,1,-1};
    int reached=-1;
    while(!frontier.empty()){
      int id=frontier.front();frontier.pop();int x=id%MW,y=id/MW;
      if(std::abs(x-goal.x)+std::abs(y-goal.y)<=1){reached=id;break;}
      for(int k=0;k<4;k++){
        int nx=x+dx[k],ny=y+dy[k];if(!valid(nx,ny)||at(nx,ny).terrain==Ocean)continue;
        int ni=ny*MW+nx;if(previous[ni]>=0)continue;
        bool blocked=false;
        for(const Unit& other:army)if(other.alive&&other.x==nx&&other.y==ny&&other.kind!=MISSIONARY){blocked=true;break;}
        if(blocked)continue;
        previous[ni]=id;frontier.push(ni);
      }
    }
    if(reached<0)return {-1,-1};
    while(previous[reached]!=origin&&reached!=origin)reached=previous[reached];
    return {reached%MW,reached/MW};
  }

  void aiProphetTurn(){
    for(Unit& u:army)if(u.alive&&u.hostile&&u.kind==PROPHET&&u.moves>0){
      for(City& c:aiCities)if(aiOwnerOfCity(c)==u.civilization&&
        std::abs(c.x-u.x)+std::abs(c.y-u.y)<=1){
        if(useProphet(u,c))break;
      }
    }
  }

  void aiMissionaryTurn(){
    for(int civ=0;civ<13;civ++){
      if(!rivalInGame(civ)||!rivalAlive(civ))continue;
      int faith=aiPreferredFaith(civ);
      if(faith<0||!aiKnown[civ][4])continue; // Mysticism
      // An AI cannot launch missionaries until a temple of that faith exists.
      bool temple=false;
      for(const City& c:aiCities)if(aiOwnerOfCity(c)==civ&&(c.sanctuaries&(1u<<faith)))temple=true;
      if(!temple)continue;
      int missionaries=0;
      for(const Unit& u:army)if(u.alive&&u.hostile&&u.civilization==civ&&u.kind==MISSIONARY)++missionaries;
      if(missionaries==0){
        for(City& city:aiCities)if(aiOwnerOfCity(city)==civ&&(city.sanctuaries&(1u<<faith))&&
          city.lastCompletedTurn!=turn&&city.shields>=ITEMS[MISSIONARY].cost){
          city.shields-=ITEMS[MISSIONARY].cost;city.lastCompletedTurn=turn;
          Unit u;u.x=city.x;u.y=city.y;u.fromX=u.x;u.fromY=u.y;
          u.kind=MISSIONARY;u.hostile=true;u.civilization=civ;u.missionaryFaith=faith;
          u.moves=0;u.ordersDone=true;army.push_back(u);break;
        }
      }
    }
    // Move existing AI missionaries and attempt one conversion per turn.
    // Work with indices; city/unit vectors may grow during production.
    for(size_t i=0;i<army.size();i++){
      if(!army[i].alive||!army[i].hostile||army[i].kind!=MISSIONARY||army[i].moves<=0)continue;
      int civ=army[i].civilization;
      if(civ<0||civ>=13)continue;
      int faith=aiPreferredFaith(civ);
      if(faith<0)continue;
      army[i].missionaryFaith=faith;
      City* target=nullptr;int targetFaith=-2;int best=999999;
      auto consider=[&](City& city){
        initializeReligionPercent(city);
        int secular=100;for(int v:city.religionPercent)secular-=v;
        int rival=-2,largest=0;
        if(secular>0){rival=-1;largest=secular;}
        for(int r=0;r<RELIGION_COUNT;r++)if(r!=faith){
          int floor=(city.sanctuaries&(1u<<r))?2:0;
          if(holyX[r]==city.x&&holyY[r]==city.y)floor=std::max(floor,1);
          int available=city.religionPercent[r]-floor;
          if(available>largest){largest=available;rival=r;}
        }
        if(rival==-2)return;
        auto route=missionaryNextStep(army[i],city);
        if(route.first<0) return;
        int distance=std::abs(city.x-army[i].x)+std::abs(city.y-army[i].y);
        int owner=aiOwnerOfCity(city);
        // Government controls whether wartime conversion is a priority.
        const Government gov=aiGovernments[civ];
        const bool freeGovernment=(gov==Republic||gov==Democracy);
        const bool zealot=(gov==Fundamentalism);
        // Fundamentalists defend their own cities first when rival religions
        // are present, and otherwise target enemy faiths during war.
        if(zealot&&owner==civ)distance-=25;
        if(owner<0&&atWarWith(civ)){
          if(zealot)distance-=18;
          else if(!freeGovernment)distance-=10;
        }
        if(owner<0&&!freeGovernment&&diplomaticTrust[civ]<-15)distance-=8;
        if(distance<best){best=distance;target=&city;targetFaith=rival;}
      };
      for(City& c:aiCities)consider(c);
      for(City& c:cities)consider(c);
      if(!target)continue;
      if(std::abs(target->x-army[i].x)+std::abs(target->y-army[i].y)<=1){
        if(missionaryMission(army[i],*target,targetFaith)){
          army[i].moves=0;army[i].ordersDone=true;
        }
      }else{
        // Use BFS each step; three movement points per turn (9 thirds).
        for(int step=0;step<3&&army[i].moves>=FULL_MOVE;step++){
          auto next=missionaryNextStep(army[i],*target);
          if(next.first<0||(next.first==army[i].x&&next.second==army[i].y))break;
          army[i].x=next.first;army[i].y=next.second;
          army[i].moves-=FULL_MOVE;
          if(std::abs(target->x-army[i].x)+std::abs(target->y-army[i].y)<=1)break;
        }
      }
    }
  }

  // Three rotating operational plans; no free units or teleportation.
  // Blitz concentrates on a city, feint draws toward a second city,
  // harassment pressures exposed improvements and isolated units.
  int aiWarPlan(int civ) const {
    if(civ<0||civ>=13)return 0;
    return ((turn/6)+civ)%3;
  }

  std::pair<int,int> aiWarObjective(const Unit& attacker) const {
    std::vector<std::pair<int,int>> objectives;
    for(const City& c:cities)objectives.push_back({c.x,c.y});
    if(objectives.empty()){
      if(settler.alive)return {settler.x,settler.y};
      for(const Unit& u:army)if(u.alive&&!u.hostile)return {u.x,u.y};
      return {attacker.x,attacker.y};
    }
    const int plan=aiWarPlan(attacker.civilization);
    std::sort(objectives.begin(),objectives.end(),[&](auto a,auto b){
      auto distance=[&](auto p){return std::abs(p.first-attacker.x)+std::abs(p.second-attacker.y);};
      return distance(a)<distance(b);
    });
    if(plan==1&&objectives.size()>1)return objectives[1]; // feint
    if(plan==2){
      // Harassment: prioritize exposed player units over attacking city walls.
      int best=99999;std::pair<int,int> point=objectives.front();
      for(const Unit& u:army)if(u.alive&&!u.hostile&&!u.fortified){
        int d=std::abs(u.x-attacker.x)+std::abs(u.y-attacker.y);
        if(d<best){best=d;point={u.x,u.y};}
      }
      if(best<99999)return point;
    }
    return objectives.front(); // blitz: nearest city
  }

  void aiTurn() {
    for(Unit& u:army)if(u.alive&&u.hostile&&!u.fortified&&!u.sleeping&&u.kind!=MISSIONARY&&u.kind!=PROPHET){
      u.moves=unitMoveAllowance(u.kind)*FULL_MOVE;
      u.ordersDone=false;
    }
    updateAiPoliticalPolicy();
    aiMissionaryTurn();
    // A peace treaty prevents AI attacks and hostile advances toward player cities.
    // Each civilization fights only if its own treaty permits war.
    // Spawn reinforcements first. Avoid keeping references into army across
    // push_back(), because vector reallocation invalidates references.
    for (const City& city : aiCities) {
      int owner=aiOwnerOfCity(city);
      if(!atWarWith(owner))continue;
      int defenders=0;
      for(const Unit& u:army)if(u.alive&&u.hostile&&u.fortified&&u.x==city.x&&u.y==city.y)++defenders;
      // No free instant units: city pays shields and one citizen for recruits.
      // During war allow one emergency defender, but never grow the army
      // beyond population without accepting a significant unrest penalty.
      const int armyCount=aiMilitaryCount(owner);
      const int population=aiPopulation(owner);
      const bool canRecruit=owner>=0&&owner<13&&city.population>=2&&
          aiGold[owner]>=0&&armyCount<population&&
          armyCount<2*std::max(1,(int)aiCities.size());
      if(city.lastCompletedTurn!=turn&&!isCityFocus(city.production)&&defenders<2&&canRecruit&&city.shields>=ITEMS[2].cost){
        City& producer=const_cast<City&>(city);
        producer.lastCompletedTurn=turn;
        producer.shields-=ITEMS[2].cost;
        draftCitizen(producer);
        Unit guard;guard.x=city.x;guard.y=city.y;guard.fromX=guard.x;guard.fromY=guard.y;
        guard.kind=2;guard.hostile=true;guard.fortified=true;
        for(int ci=0;ci<(int)aiCities.size();++ci)if(aiCities[ci].x==city.x&&aiCities[ci].y==city.y){guard.civilization=owner;break;}
        army.push_back(guard);
      }
      if (turn % 5 == 0 && city.lastCompletedTurn!=turn && canRecruit && city.population>=2 &&
          !isCityFocus(city.production)&&city.shields>=ITEMS[1].cost && defenders>=2) {
        City& producer=const_cast<City&>(city);
        producer.lastCompletedTurn=turn;
        producer.shields-=ITEMS[1].cost;
        draftCitizen(producer);
        Unit recruit;
        recruit.x=city.x; recruit.y=city.y;
        recruit.fromX=recruit.x; recruit.fromY=recruit.y;
        recruit.kind=1; recruit.hostile=true;
        for(int ci=0;ci<(int)aiCities.size();++ci)if(aiCities[ci].x==city.x&&aiCities[ci].y==city.y){recruit.civilization=owner;break;}
        army.push_back(recruit);
      }
    }

    for (size_t i=0; i<army.size(); ++i) {
      Unit& attacker=army[i];
      if (!attacker.alive || !attacker.hostile || attacker.fortified ||
          civilianUnit(attacker) || !atWarWith(attacker.civilization))continue;
      bool escorting=false;
      if(militaryUnit(attacker))for(const Unit& s:army)if(s.alive&&s.hostile&&s.kind==0&&
          s.civilization==attacker.civilization&&
          std::max(std::abs(s.x-attacker.x),std::abs(s.y-attacker.y))<=2){
        escorting=true;break;
      }
      if(escorting)continue;

      // Attack player units standing next to the AI before pursuing a city.
      // This includes the player's starting Settler.
      int defenderIndex=-2; // -1 = settler, >=0 = player army unit
      auto adjacent = [&](int x,int y) {
        return std::max(std::abs(x-attacker.x),std::abs(y-attacker.y))==1;
      };
      // Military escorts defend the tile before any Settler, Missionary,
      // Prophet, or Caravan. Select a fighting defender first.
      for(size_t j=0;j<army.size();++j){
        const Unit& candidate=army[j];
        if(candidate.alive&&!candidate.hostile&&militaryUnit(candidate)&&
           adjacent(candidate.x,candidate.y)){
          defenderIndex=static_cast<int>(j);break;
        }
      }
      if(defenderIndex==-2 && settler.alive && adjacent(settler.x,settler.y))
        defenderIndex=-1;
      if(defenderIndex==-2)for(size_t j=0;j<army.size();++j){
        const Unit& candidate=army[j];
        if(candidate.alive&&!candidate.hostile&&adjacent(candidate.x,candidate.y)){
          defenderIndex=static_cast<int>(j);break;
        }
      }
      if(defenderIndex!=-2){
        Unit& civilian=defenderIndex==-1?settler:army[defenderIndex];
        if(civilianUnit(civilian)){
          if(Unit* guard=protectingEscort(civilian)){
            for(size_t j=0;j<army.size();++j)if(&army[j]==guard){defenderIndex=(int)j;break;}
          }
        }
      }
      if (defenderIndex!=-2) {
        Unit& defender=defenderIndex==-1?settler:army[defenderIndex];
        if(civilianUnit(defender)){
          defender.alive=false;defender.hp=0;
          if(defenderIndex==activeUnit)activeUnit=-2;
          message="Enemy destroyed an undefended civilian unit!";
          continue;
        }
        showCombatWindow(attacker,defender);
        attacker.attacking=true;
        attacker.animStart=SDL_GetTicks();
        const int attackPower=unitAttackPower(attacker.kind)+(attacker.veteran?1:0)+governmentCombatBonus(attacker);
        const int defensePower=unitDefensePower(defender.kind,attacker.kind)+(defender.veteran?1:0)+terrainDefenseBonus(defender.x,defender.y)+governmentCombatBonus(defender);
        const bool hit=std::uniform_int_distribution<int>(1,attackPower+defensePower)(rng)<=attackPower;
        if(hit)--defender.hp;
        if (defender.hp<=0) {
          if(!attacker.veteran && std::uniform_int_distribution<int>(1,4)(rng)==1)attacker.veteran=true;
          defender.hp=0;
          defender.alive=false;
          recordMilitaryCasualty(defender);
          if (defenderIndex==activeUnit)activeUnit=-2;
          message="An enemy unit defeated one of your units!";
        } else {
          if(!hit)--attacker.hp;
          if (attacker.hp<=0) {
            if(!defender.veteran && std::uniform_int_distribution<int>(1,4)(rng)==1)defender.veteran=true;
            attacker.hp=0;
            attacker.alive=false;
            recordMilitaryCasualty(attacker);
            message="Your unit defeated an attacking enemy!";
          } else {
            message="Enemy attacked! Your unit HP: "+std::to_string(defender.hp);
          }
        }
        continue; // one attack per AI unit per turn
      }

      // Select an operational objective according to the current war plan.
      const auto objective=aiWarObjective(attacker);
      int targetX=objective.first,targetY=objective.second;

      const auto [nx,ny]=nextAiStep(attacker.x,attacker.y,targetX,targetY);
      if (nx==attacker.x && ny==attacker.y)continue;
      // AI units must not stack on one another; a player-occupied destination
      // is handled as an attack on the next turn, not a free move through it.
      bool occupied=false;
      for (size_t j=0;j<army.size();++j) {
        if (j==i)continue;
        const Unit& other=army[j];
        if (other.alive && other.x==nx && other.y==ny &&
            !(other.hostile && other.civilization==attacker.civilization && civilianUnit(other) && militaryUnit(attacker))) {occupied=true;break;}
      }
      if (settler.alive && settler.x==nx && settler.y==ny)occupied=true;
      if (occupied)continue;
      attacker.fromX=attacker.x;
      attacker.fromY=attacker.y;
      attacker.x=nx;
      attacker.y=ny;
      attacker.animStart=SDL_GetTicks();
      captureCity(nx,ny,true,attacker.kind);
    }
  }

  void drawMainMenu(int w,int h) {
    rect(0,0,(float)w,(float)h,{.065f,.10f,.16f,1});
    float x=std::max(30.f,w*.5f-260),y=std::max(45.f,h*.5f-250);
    rect(x,y,520,500,{.16f,.22f,.28f,1});
    rect(x+8,y+8,504,55,{.32f,.35f,.28f,1});
    label(x+95,y+26,"CLASSIC EMPIRE  -  MAIN MENU",{1,.92f,.59f,1});
    label(x+38,y+89,"SAVE SLOT: "+std::to_string(menuSlot)+"   [1] [2] [3]",{1,.92f,.60f,1});
    label(x+38,y+124,"AI CIVILIZATIONS: "+std::to_string(requestedOpponents),{1,.92f,.60f,1});
    // Actual buttons with distinct hitboxes (not character positions in a label).
    rect(x+352,y+115,48,37,{.32f,.40f,.46f,1});
    rect(x+410,y+115,48,37,{.32f,.40f,.46f,1});
    label(x+371,y+127,"-",{1,1,.8f,1});
    label(x+428,y+127,"+",{1,1,.8f,1});
    label(x+38,y+151,"Click - / + or use Left / Right arrows",{.75f,.84f,.90f,1});
    const char* buttons[]={"NEW GAME [N]","LOAD SLOT [L]","SAVE CURRENT GAME [S]","RETURN TO GAME [ESC]","QUIT [Q]"};
    for(int i=0;i<5;i++){
      float by=y+165+i*55;
      rect(x+45,by,430,43,{.27f,.34f,.38f,1});
      label(x+70,by+16,buttons[i],{1,.95f,.75f,1});
    }
    label(x+35,y+452,message.substr(0,60),{.75f,.95f,.78f,1});
  }
