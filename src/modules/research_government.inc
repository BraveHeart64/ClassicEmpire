// Classic Empire: research government methods
// Included inside class Game by main.cpp.

  std::array<SDL_FPoint,TECH_COUNT> techPositions() const {
    std::array<SDL_FPoint,TECH_COUNT> positions{};
    std::array<int,TECH_COUNT> depths{};
    // Resolve longest prerequisite chain; bounded to prevent cyclic data
    // from causing recursion or infinite loops.
    for(int pass=0;pass<TECH_COUNT;pass++) {
      bool changed=false;
      for(int i=0;i<TECH_COUNT;i++) {
        int depth=0;
        if(TECH_PREREQ[i]>=0)depth=std::max(depth,depths[TECH_PREREQ[i]]+1);
        if(TECH_PREREQ2[i]>=0)depth=std::max(depth,depths[TECH_PREREQ2[i]]+1);
        depth=std::min(depth,TECH_COUNT-1);
        if(depth!=depths[i]) {depths[i]=depth;changed=true;}
      }
      if(!changed)break;
    }
    std::array<int,TECH_COUNT> rows{};
    for(int i=0;i<TECH_COUNT;i++) {
      int col=depths[i];
      positions[i]={float(col*235),float(rows[col]++*72)};
    }
    return positions;
  }

  // Free choice is restricted to technologies currently accessible in the tree.
  std::vector<int> philosophyBonusOptions() const {
    std::vector<int> choices;
    for(int i=0;i<TECH_COUNT;i++)if(canResearch(i))choices.push_back(i);
    return choices;
  }

  void awardPhilosophyBonus(int tech){
    auto options=philosophyBonusOptions();
    if(std::find(options.begin(),options.end(),tech)==options.end())return;
    known[tech]=true;
    philosophyBonusOpen=false;philosophyBonusPage=0;
    if(research==tech)research=-1;
    // Founding remains subject to the ordinary religion choice flow.
    if((tech==4||tech==5||tech==6||tech==34)&&religionUnclaimedForTechnology(tech)){
      religionChoiceTech=tech;religionScreen=true;
    }
    message=std::string("Our great philosophers have revealed ")+TECHS[tech]+"!";
  }

  bool canResearch(int id) const {
    return id>=0&&id<TECH_COUNT&&!known[id]&&
      (TECH_PREREQ[id]<0||known[TECH_PREREQ[id]])&&
      (TECH_PREREQ2[id]<0||known[TECH_PREREQ2[id]]);
  }

  int taxCap()const {
    return government==Despotism||government==Monarchy||government==DivineRight||government==Communism?60:government==Anarchy?50:80;
  }

  void capRates() {
    int cap=taxCap();
    tax=std::min(tax,cap);
    science=std::min(science,cap);
    if(tax+science>100)science=100-tax;
  }

  void startRevolution(Government g) {
    if(g==government||g==Anarchy||g==Despotism&&government==Despotism)return;
    if(GOV_TECH[g]>=0&&!known[GOV_TECH[g]]) {
      message="Government requires a discovery";
      return;
    }
    // Secular and ordinary monarchic governments never require a religion.
    // Only Fundamentalism and Divine Right are faith-gated.
    if((g==Fundamentalism||g==DivineRight) && (stateReligion<0 ||
        std::none_of(cities.begin(),cities.end(),[&](const City& c){return (c.religions&(1u<<stateReligion))!=0;}))) {
      message="This religious government requires a state religion present in one of your cities";return;
    }
    pendingGovernment=g;
    government=Anarchy;
    anarchyTurns=1;
    capRates();
    governmentScreen=false;
    message="Revolution! Anarchy for one turn.";
  }

  bool chooseTech(int i) {
    if(!canResearch(i))return false;
    research=i;
    researchScreen=false;
    message=std::string("Researching ")+TECHS[i];
    return true;
  }
