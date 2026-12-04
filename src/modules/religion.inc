// Classic Empire: religion methods
// Included inside class Game by main.cpp.

  static int religionTechnology(int religionId) {
    return religionId == 5 ? 4 : (religionId == 7 ? 6 : ((religionId < 2 || religionId == 6) ? 5 : 34));
  }

  bool religionUnclaimedForTechnology(int technology) const {
    for (int id = 0; id < RELIGION_COUNT; ++id) {
      if (religionTechnology(id) == technology && religionFounders[id] == -1)
        return true;
    }
    return false;
  }

  bool canChooseReligion(int id) const {
    if (id < 0 || id >= RELIGION_COUNT || religionFounders[id] != -1 || cities.empty())
      return false;
    const int technology = religionTechnology(id);
    for (int other = 0; other < RELIGION_COUNT; ++other)
      if (religionTechnology(other) == technology && religionFounders[other] == 0)
        return false; // One founded religion per technology per civilization.
    return known[technology] && religionChoiceTech == technology;
  }

  // Original founder is permanent. Holy-city ownership changes through conquest.
  int holyCityController(int faith) const {
    if(faith<0||faith>=RELIGION_COUNT||holyX[faith]<0)return -1;
    for(const City& c:cities)if(c.x==holyX[faith]&&c.y==holyY[faith])return 0;
    for(const City& c:aiCities)if(c.x==holyX[faith]&&c.y==holyY[faith])return aiOwnerOfCity(c)+1;
    return -1;
  }
  const char* foundingCivilization(int faith) const {
    if(faith<0||faith>=RELIGION_COUNT||religionFounders[faith]<0)return "Not founded";
    int original=religionFounders[faith];
    return CIV_NAMES[original==0?playerCivilization:original-1];
  }
  bool establishHolyCity(int faith,int owner,City& city){
    if(faith<0||faith>=RELIGION_COUNT||religionFounders[faith]>=0||
       pendingProphetFaith[owner]!=faith)return false;
    religionFounders[faith]=owner;
    holyX[faith]=city.x;holyY[faith]=city.y;
    city.religions|=1u<<faith;
    shiftReligion(city,faith,45);
    pendingProphetFaith[owner]=-1;
    if(owner==0)stateReligion=faith;
    else aiStateReligions[owner-1]=faith;
    message=std::string(RELIGION_NAMES[faith])+" founded by "+foundingCivilization(faith)+" in "+city.name;
    return true;
  }
  void foundReligion(int id) {
    if(!canChooseReligion(id)||pendingProphetFaith[0]>=0){
      message="Cannot commission another Prophet for this faith yet";return;
    }
    pendingProphetFaith[0]=id;
    religionChoiceTech=-1;religionScreen=false;
    // Technology grants the Prophet automatically once a faith is chosen.
    // Spawn in a friendly city so the player can found the holy city immediately.
    const City& home=cities.front();
    Unit prophet; prophet.kind=PROPHET; prophet.x=home.x; prophet.y=home.y;
    prophet.fromX=home.x; prophet.fromY=home.y;
    prophet.hostile=false; prophet.moves=3*FULL_MOVE; prophet.ordersDone=false;
    prophet.homeX=home.x; prophet.homeY=home.y;
    army.push_back(prophet);
    message=std::string("A Prophet has appeared in ")+home.name+" for "+RELIGION_NAMES[id]+". Select him and press P to found the faith.";
  }
  void aiFoundReligion(int civ,int technology) {
    if(civ<0||civ>=13||!aiKnown[civ][technology]||pendingProphetFaith[civ+1]>=0)return;
    bool hasCity=false;
    for(const City& c:aiCities)if(aiOwnerOfCity(c)==civ)hasCity=true;
    if(!hasCity)return;
    for(int id=0;id<RELIGION_COUNT;id++)if(religionTechnology(id)==technology&&religionFounders[id]<0){
      pendingProphetFaith[civ+1]=id;
      return;
    }
  }
  bool useProphet(Unit& prophet,City& city){
    if(prophet.kind!=PROPHET||!prophet.alive||prophet.moves<=0)return false;
    int owner=prophet.hostile?prophet.civilization+1:0;
    if(owner<0||owner>13)return false;
    if(owner==0 && city.owner!=-1)return false;
    if(owner>0 && aiOwnerOfCity(city)!=owner-1)return false;
    int faith=pendingProphetFaith[owner];
    if(faith<0||faith>=RELIGION_COUNT)return false;
    if(std::abs(city.x-prophet.x)+std::abs(city.y-prophet.y)>1)return false;
    if(!establishHolyCity(faith,owner,city))return false;
    prophet.alive=false;prophet.moves=0;prophet.ordersDone=true;
    return true;
  }
  void holyCityIncome(){
    // The controller receives a tithe for each city worldwide with followers.
    for(int faith=0;faith<RELIGION_COUNT;faith++){
      int controller=holyCityController(faith);
      if(controller<0)continue;
      int followers=0;
      for(const City& c:cities)if(c.religionPercent[faith]>0)++followers;
      for(const City& c:aiCities)if(c.religionPercent[faith]>0)++followers;
      if(controller==0)gold+=2*followers;
      else aiGold[controller-1]+=2*followers;
    }
  }
  void holyCityDestroyed(int x,int y,const std::string& name){
    for(int faith=0;faith<RELIGION_COUNT;faith++)if(holyX[faith]==x&&holyY[faith]==y){
      holyX[faith]=holyY[faith]=-1; // no controller after destruction
      for(int civ=0;civ<13;civ++)if(aiStateReligions[civ]==faith || std::any_of(aiCities.begin(),aiCities.end(),[&](const City& c){return aiOwnerOfCity(c)==civ && c.religionPercent[faith]>30;})){
        diplomaticTrust[civ]=std::max(-100,diplomaticTrust[civ]-40);
        audienceCooldown[civ]=std::max(audienceCooldown[civ],turn+15);
      }
      for(City& c:cities)if(c.religionPercent[faith]>0)
        c.unrestUntilTurn=std::max(c.unrestUntilTurn,turn+5);
      message=std::string("Holy city destroyed: ")+name+". Followers of "+RELIGION_NAMES[faith]+" condemn the atrocity!";
    }
  }

  void aiReligionTurn() {
    for (int civ = 0; civ < 13; ++civ) {
      for (int technology : {4, 5, 34}) {
        if (!aiKnown[civ][technology])
          continue;
        bool alreadyFounded = false;
        for (int id = 0; id < RELIGION_COUNT; ++id) {
          if (religionTechnology(id) == technology && religionFounders[id] == civ + 1) {
            alreadyFounded = true;
            break;
          }
        }
        if (!alreadyFounded && pendingProphetFaith[civ+1]<0)
          aiFoundReligion(civ, technology);
      }
    }
  }

  // Adjust a faith's share, taking followers proportionally from rival faiths
  // and unaffiliated citizens. Integer rounding is deterministic and bounded.
  void shiftReligion(City& city,int faith,int points) {
    if(faith<0||faith>=RELIGION_COUNT||points<=0)return;
    int& target=city.religionPercent[faith];
    const int gain=std::min(points,100-target);
    int others=100-target;
    if(others<=0)return;
    int remaining=gain;
    // Competing religions resist conversion according to their current shares.
    for(int r=0;r<RELIGION_COUNT;r++)if(r!=faith){
      const int floor=(city.sanctuaries&(1u<<r))?2:0;
      const int take=std::min(std::max(0,city.religionPercent[r]-floor),gain*city.religionPercent[r]/others);
      city.religionPercent[r]-=take;remaining-=take;
    }
    int secular=100-target;
    for(int r=0;r<RELIGION_COUNT;r++)if(r!=faith)secular-=city.religionPercent[r];
    remaining-=std::min(secular,remaining);
    for(int r=0;r<RELIGION_COUNT&&remaining>0;r++)if(r!=faith){
      int floor=(city.sanctuaries&(1u<<r))?2:0;
      int take=std::min(remaining,std::max(0,city.religionPercent[r]-floor));
      city.religionPercent[r]-=take;remaining-=take;
    }
    target+=gain;
    city.religions=0;
    for(int r=0;r<RELIGION_COUNT;r++)if(city.religionPercent[r]>0)city.religions|=1u<<r;
  }

  void initializeReligionPercent(City& city) {
    int sum=0;
    for(int v:city.religionPercent)sum+=v;
    if(sum)return;
    int count=0;
    for(int r=0;r<RELIGION_COUNT;r++)if(city.religions&(1u<<r))++count;
    if(!count)return;
    int remaining=100;
    for(int r=0;r<RELIGION_COUNT;r++)if(city.religions&(1u<<r)){
      city.religionPercent[r]=remaining/count;
      remaining-=city.religionPercent[r];--count;
    }
    if((city.buildings&(1u<<7))&&city.sanctuaryReligion>=0)
      city.sanctuaries|=1u<<city.sanctuaryReligion;
  }

  void religionTurn() {
    // Both human and AI cities participate in passive spread.
    std::vector<City*> all;
    for(City& c:cities){initializeReligionPercent(c);all.push_back(&c);}
    for(City& c:aiCities){initializeReligionPercent(c);all.push_back(&c);}
    // Snapshot prevents spread cascading across the entire map in one turn.
    std::vector<City> sourceCopies;
    for(const City* c:all)sourceCopies.push_back(*c);
    for(City* target:all)for(int r=0;r<RELIGION_COUNT;r++){
      int closest=10000;
      int bonus=0;
      for(const City& sourceCity:sourceCopies)if((sourceCity.x!=target->x||sourceCity.y!=target->y)&&sourceCity.religionPercent[r]>0){
        const City* source=&sourceCity;
        int distance=std::abs(source->x-target->x)+std::abs(source->y-target->y);
        if(distance<closest){closest=distance;bonus=(source->sanctuaries&(1u<<r))?10:0;}
      }
      if(closest<=12&&std::uniform_int_distribution<int>(0,99)(rng)<std::min(95,std::max(1,18-closest)+bonus))
        shiftReligion(*target,r,1);
    }
  }

  // Domestic inquisition: Fundamentalism, own city, and a competing faith.
  bool performInquisition(City& city,int faith) {
    if(city.owner!=-1||government!=Fundamentalism||faith<0||faith>=RELIGION_COUNT||
       faith==stateReligion||city.religionPercent[faith]==0)return false;
    city.religionPercent[faith]=0;
    city.religions&=~(1u<<faith);
    city.sanctuaries&=~(1u<<faith);
    city.conversionProgress[faith]=0;
    for(int civ=0;civ<aiCivilizations;civ++)if(religionFounders[faith]==civ+1){
      diplomaticTrust[civ]-=40;
      if(diplomaticTrust[civ]<-50)wars[civ]=true;
    }
    return true;
  }

  int nextSanctuaryReligion(const City& city) const {
    if(city.plannedSanctuaryFaith>=0&&city.plannedSanctuaryFaith<RELIGION_COUNT &&
       city.religionPercent[city.plannedSanctuaryFaith]>0 &&
       !(city.sanctuaries&(1u<<city.plannedSanctuaryFaith)))return city.plannedSanctuaryFaith;
    if(stateReligion>=0&&stateReligion<RELIGION_COUNT&&
       city.religionPercent[stateReligion]>0&&!(city.sanctuaries&(1u<<stateReligion)))
      return stateReligion;
    for(int r=0;r<RELIGION_COUNT;r++)if(city.religionPercent[r]>0&&
       !(city.sanctuaries&(1u<<r)))return r;
    return -1;
  }

  void completeSanctuary(City& city) {
    int faith=nextSanctuaryReligion(city);
    if(faith<0)return;
    city.sanctuaries|=1u<<faith;
    city.buildings|=1u<<7; // legacy happiness and upkeep logic
    city.sanctuaryReligion=faith;
    city.plannedSanctuaryFaith=-1;
    shiftReligion(city,faith,10);
  }

  // Missionaries require three successful actions against a rival faith.
  // The holy city's founding faith cannot be eliminated by missionaries.
  bool missionaryConvert(City& city,int promoted,int rival) {
    if(promoted<0||promoted>=RELIGION_COUNT||rival<0||rival>=RELIGION_COUNT||
       promoted==rival||city.religionPercent[rival]<=0)return false;
    shiftReligion(city,promoted,10);
    if(++city.conversionProgress[rival]>=3){
      city.conversionProgress[rival]=0;
      if(!(holyX[rival]==city.x&&holyY[rival]==city.y)){
        city.religionPercent[rival]=0;
        city.religions&=~(1u<<rival);
      }
    }
    return true;
  }

  // Target is -1 for unaffiliated citizens, or 0..5 for a competing faith.
  // One mission counts +1 for the promoted faith and -1 for the targeted faith.
  bool missionaryMission(Unit& missionary,City& city,int targetFaith){
    int faith=missionary.missionaryFaith;
    if(faith<0||faith>=RELIGION_COUNT||targetFaith>=RELIGION_COUNT||targetFaith< -1||targetFaith==faith)return false;
    initializeReligionPercent(city);
    int secular=100;for(int v:city.religionPercent)secular-=v;
    int available=targetFaith<0?secular:city.religionPercent[targetFaith];
    int floor=targetFaith>=0&&(city.sanctuaries&(1u<<targetFaith))?2:0;
    if(targetFaith>=0&&holyX[targetFaith]==city.x&&holyY[targetFaith]==city.y)floor=std::max(floor,1);
    if(available<=floor)return false;
    int transfer=std::min(10,available-floor);
    if(targetFaith>=0)city.religionPercent[targetFaith]-=transfer;
    city.religionPercent[faith]+=transfer;
    city.conversionProgress[faith]=std::min(3,city.conversionProgress[faith]+1);
    for(int r=0;r<RELIGION_COUNT;r++)if(r!=faith)
      city.conversionProgress[r]=std::max(0,city.conversionProgress[r]-1);
    if(city.conversionProgress[faith]>=3){
      // Three consecutive net successes can eliminate the selected rival,
      // except for protected holy cities and surviving sanctuaries.
      if(targetFaith>=0){
        int remaining=std::max(0,city.religionPercent[targetFaith]-floor);
        city.religionPercent[targetFaith]-=remaining;
        city.religionPercent[faith]+=remaining;
      }
      city.conversionProgress[faith]=0;
    }
    city.religions=0;
    for(int r=0;r<RELIGION_COUNT;r++)if(city.religionPercent[r]>0)city.religions|=1u<<r;
    message=std::string(RELIGION_NAMES[faith])+" missionary converted "+std::to_string(transfer)+"% in "+city.name;
    return true;
  }

  int cityTempleReligion(const City& city) const {
    // Prefer the player's state religion if it is actually present in this city.
    if (stateReligion >= 0 && stateReligion < RELIGION_COUNT &&
        (city.religions & (1u << stateReligion))) return stateReligion;
    for (int religion = 0; religion < RELIGION_COUNT; ++religion)
      if (city.religions & (1u << religion)) return religion;
    return -1;
  }

  void drawReligionSymbol(int religion,float x,float y,float scale) {
    auto color = [&]() -> SDL_FColor {
      switch(religion) {
        case 0:return {.97f,.82f,.23f,1}; // Greek lightning: gold
        case 1:return {.28f,.86f,.51f,1}; // Aztec serpent: jade
        case 2:return {.96f,.77f,.29f,1}; // Menorah: gold
        case 3:return {.95f,.94f,.91f,1}; // Cross: ivory
        case 5:return {.98f,.66f,.22f,1};
        case 6:return {.95f,.23f,.24f,1}; // Japanese rising sun
        case 7:return {.95f,.75f,.28f,1}; // Dharma wheel // Hindu Om: saffron
        default:return {.26f,.87f,.37f,1}; // Crescent: green
      }
    }();
    const float a=scale;
    // Dark plaque makes icons legible against bright terrain and city sprites.
    rect(x-10*a,y-10*a,20*a,20*a,{.08f,.12f,.14f,.95f});
    auto segment=[&](float x1,float y1,float x2,float y2) {
      line(x+x1*a,y+y1*a,x+x2*a,y+y2*a,color);
      line(x+(x1+0.8f)*a,y+y1*a,x+(x2+0.8f)*a,y+y2*a,color);
    };
    auto arc=[&](float cx,float cy,float radius,float from,float to) {
      const int n=24;
      for(int k=0;k<n;k++) {
        float t1=from+(to-from)*k/n,t2=from+(to-from)*(k+1)/n;
        segment(cx+radius*std::cos(t1),cy+radius*std::sin(t1),
                cx+radius*std::cos(t2),cy+radius*std::sin(t2));
      }
    };
    switch(religion) {
      case 0: // Lightning bolt
        segment(2,-8,-4,0);segment(-4,0,1,0);
        segment(1,0,-2,8);segment(-2,8,6,-2);segment(6,-2,1,-2);
        break;
      case 1: // Coiled snake with head and forked tongue
        arc(-1,1,5,0.25f,5.65f);
        segment(3,-2,7,-6);segment(7,-6,9,-5);
        segment(7,-6,8,-8);segment(7,-6,5,-8);
        break;
      case 2: // Seven-branched menorah
        segment(0,-6,0,7);segment(-5,7,5,7);
        for(int k=-3;k<=3;k++) {
          float bx=k*2.0f;
          segment(bx,-6,bx,-3);
          if(k!=0)segment(bx,-3,0,3+std::abs(k)*0.4f);
          segment(bx,-8,bx,-6);
        }
        break;
      case 3: // Christian cross
        rect(x-1.6f*a,y-8*a,3.2f*a,16*a,color);
        rect(x-6*a,y-3.5f*a,12*a,3.2f*a,color);
        break;
      case 4: // Green crescent and star
        arc(1,0,7,0.65f,5.63f);
        arc(-1,0,5.1f,0.65f,5.63f);
        for(int k=0;k<5;k++) {
          float t1=-1.57f+k*6.2831853f/5;
          float t2=-1.57f+((k+2)%5)*6.2831853f/5;
          segment(5+2.1f*std::cos(t1),-1+2.1f*std::sin(t1),
                  5+2.1f*std::cos(t2),-1+2.1f*std::sin(t2));
        }
        break;
      case 6: { // Japanese sun-disc symbol for Shinto
        for(int k=0;k<12;k++){
          float t=6.2831853f*k/12;
          segment(7*std::cos(t),7*std::sin(t),9*std::cos(t),9*std::sin(t));
        }
        arc(0,0,5,0,6.2831853f);
        rect(x-2*a,y-2*a,4*a,4*a,color);
        break;
      }
      case 7: { // Eight-spoked Buddhist Dharma wheel
        arc(0,0,7,0,6.2831853f);
        arc(0,0,2,0,6.2831853f);
        for(int k=0;k<8;k++){
          float t=6.2831853f*k/8;
          segment(2*std::cos(t),2*std::sin(t),7*std::cos(t),7*std::sin(t));
        }
        break;
      }
      case 5: { // Stylized Om (ॐ): original vector/pixel strokes, saffron.
        // The icon is drawn procedurally, so it scales with the city's religion marker.
        arc(-3,-1,3.4f,0.1f,5.6f);
        arc(2,0,3.4f,-2.7f,2.2f);
        segment(-6,3,-3,6);segment(-3,6,1,6);
        arc(1,-4,2.0f,0.0f,3.0f);
        segment(1,-7,2,-8);
        rect(x+1.2f*a,y-9*a,1.8f*a,1.8f*a,color);
        break;
      }
    }
  }

  double religionShare(int religion,bool ownOnly) const {
    double believers=0,total=0;
    auto tally=[&](const City& city){
      total+=city.population;
      believers+=city.population*city.religionPercent[religion]/100.0;
    };
    for(const City& c:cities)tally(c);
    if(!ownOnly)for(const City& c:aiCities)tally(c);
    return total>0?100.0*believers/total:0.0;
  }

  // A faith has the majority only if it exceeds 50% in strictly more
  // than half of a civilization's cities. No majority means no pressure.
  int majorityCityFaith(int owner) const {
    std::array<int,RELIGION_COUNT> count{};
    int cityCount=0;
    auto countCity=[&](const City& c){
      ++cityCount;
      for(int r=0;r<RELIGION_COUNT;r++)
        if(c.religionPercent[r]>50)++count[r];
    };
    if(owner==0){for(const City& c:cities)countCity(c);}
    else for(const City& c:aiCities)
      if(aiOwnerOfCity(c)==owner-1)countCity(c);
    if(cityCount==0)return -1;
    for(int r=0;r<RELIGION_COUNT;r++)
      if(count[r]*2>cityCount)return r;
    return -1;
  }

  void applyFaithPressure(){
    for(int owner=0;owner<=13;owner++){
      if(owner>0&&(!rivalInGame(owner-1)||!rivalAlive(owner-1))){
        faithPressureTurns[owner]=0;faithPressureReligion[owner]=-1;
        continue;
      }
      const int majority=majorityCityFaith(owner);
      const int adopted=owner==0?stateReligion:aiStateReligions[owner-1];
      if(majority<0||majority==adopted){
        faithPressureTurns[owner]=0;faithPressureReligion[owner]=-1;
        continue;
      }
      if(faithPressureReligion[owner]!=majority){
        faithPressureReligion[owner]=majority;faithPressureTurns[owner]=0;
      }
      ++faithPressureTurns[owner];
      if(faithPressureTurns[owner]<20)continue;
      faithPressureTurns[owner]=0; // repeat every 20 uninterrupted turns
      if(owner==0){
        pendingFaithDemand=majority;
        faithDemandOpen=true;
        message=std::string("Citizens demand adoption of ")+RELIGION_NAMES[majority];
      }else{
        const int civ=owner-1;
        const bool resistant=aiGovernments[civ]==Fundamentalism ||
                             aiGovernments[civ]==DivineRight;
        const bool foundingFaith=adopted>=0&&religionFounders[adopted]==owner;
        if(!resistant&&!foundingFaith){
          aiStateReligions[civ]=majority;
        }else{
          for(City& c:aiCities)if(aiOwnerOfCity(c)==civ)
            c.unrestUntilTurn=std::max(c.unrestUntilTurn,turn+5);
        }
      }
    }
  }

  void answerFaithDemand(bool adopt){
    if(!faithDemandOpen||pendingFaithDemand<0)return;
    const int demanded=pendingFaithDemand;
    if(adopt){
      adoptReligion(demanded);
      faithPressureTurns[0]=0;faithPressureReligion[0]=-1;
    }else{
      for(City& c:cities)c.unrestUntilTurn=std::max(c.unrestUntilTurn,turn+5);
      message=std::string("Religious unrest: citizens demand ")+RELIGION_NAMES[demanded];
    }
    pendingFaithDemand=-1;faithDemandOpen=false;
  }

  void adoptReligion(int religion) {
    if(religion<0||religion>=RELIGION_COUNT)return;
    bool present=std::any_of(cities.begin(),cities.end(),[&](const City& c){return (c.religions&(1u<<religion))!=0;});
    if(!present){message="Adoption requires followers in one of your cities";return;}
    stateReligion=religion;
    message=std::string("Adopted ")+RELIGION_NAMES[religion]+" as state religion";
  }
