// Classic Empire: render ui methods
// Included inside class Game by main.cpp.

  void startAdvisor() {
    advisorPlaying=true;
    advisorStart=SDL_GetTicks();
  }

  int currentEra() const  {
    return turn<30?0:turn<90?1:turn<160?2:3;
  }

  void stopAdvisor() {
    advisorPlaying=false;
  }

  std::string advisorAdvice()const {
    const int cycle=(turn/4)%4;
    const int units=playerMilitaryCount();
    const int pop=playerPopulation();
    int warCount=0;
    for(int civ=0;civ<13;civ++)if(atWarWith(civ))++warCount;
    switch(advisor){
      case 0:
        if(warCount&&units<pop/2)return "We are at war. Recruit defenders before expanding.";
        if(units>pop)return "Our army exceeds population. Unrest may spread.";
        if(cycle==0)return "Protect your capital and nearby productive tiles.";
        if(cycle==1)return "Barracks help train a reliable fighting force.";
        if(cycle==2)return "Watch rival borders before sending out settlers.";
        return "An army needs gold and citizens. Avoid over-recruiting.";
      case 1:
        if(research<0)return "Choose a discovery so our scholars can advance.";
        if(cycle==0)return std::string("Our scholars study ")+TECHS[research]+".";
        if(cycle==1)return "Libraries can improve the pace of discoveries.";
        if(cycle==2)return "Balance taxes with science for long-term growth.";
        return "New discoveries unlock stronger units and improvements.";
      case 2:
        if(gold<10)return "Treasury crisis! Reduce upkeep and increase revenue.";
        if(cycle==0)return "Each city provides five gold before expenses.";
        if(cycle==1)return "Markets and trade routes support a healthy treasury.";
        if(cycle==2)return "Avoid maintaining more troops than you can afford.";
        return "A strong treasury funds diplomacy and emergencies.";
      case 3:
        if(std::none_of(contacted.begin(),contacted.end(),[](bool x){return x;}))return "Explore nearby lands to establish first contact.";
        if(warCount)return "Request an audience after 25 turns of war.";
        if(cycle==0)return "Diplomacy can prevent expensive border wars.";
        if(cycle==1)return "Aggression damages trust with neighboring rulers.";
        if(cycle==2)return "Embassies reveal discoveries made by foreign nations.";
        return "Maintain peace while developing your infrastructure.";
      default:
        if(cities.empty())return "Found a capital so our people can prosper.";
        if(cycle==0)return "Irrigation supports growth; mines supply shields.";
        if(cycle==1)return "Temples and Colosseums can calm unhappy citizens.";
        if(cycle==2)return "Do not draft your cities down to one citizen.";
        return "Support traveling settlers with surplus food.";
    }
  }

  static SDL_FColor color(Terrain t) {
    switch(t) {
      case Ocean:return  {
        .10f,.29f,.52f,1
      };
      case Grassland:return  {
        .32f,.62f,.27f,1
      };
      case Plains:return  {
        .72f,.66f,.35f,1
      };
      case Forest:return  {
        .17f,.40f,.21f,1
      };
      case Hills:return  {
        .56f,.46f,.29f,1
      };
      case Mountains:return  {
        .58f,.59f,.56f,1
      };
    }
    return  {
      1,1,1,1
    };
  }

  void rect(float x,float y,float w,float h,SDL_FColor c) {
    SDL_SetRenderDrawColorFloat(renderer,c.r,c.g,c.b,c.a);
    SDL_FRect r {
      x,y,w,h
    };
    SDL_RenderFillRect(renderer,&r);
  }

  void line(float x,float y,float xx,float yy,SDL_FColor c) {
    SDL_SetRenderDrawColorFloat(renderer,c.r,c.g,c.b,c.a);
    SDL_RenderLine(renderer,x,y,xx,yy);
  }

  void label(float x,float y,const std::string& s,SDL_FColor c={1,1,1,1}) {
    SDL_SetRenderDrawColorFloat(renderer,c.r,c.g,c.b,c.a);
    SDL_RenderDebugText(renderer,x,y,s.c_str());
  }

  void outline(float x,float y,SDL_FColor c) {
    line(x,y-TH/2.f,x+TW/2.f,y,c);
    line(x+TW/2.f,y,x,y+TH/2.f,c);
    line(x,y+TH/2.f,x-TW/2.f,y,c);
    line(x-TW/2.f,y,x,y-TH/2.f,c);
  }

  int playerArmyExcess() const {
    return std::max(0,playerMilitaryCount()-playerPopulation());
  }

  void generate() {
    std::uniform_real_distribution<float> noise(0,1);
    for(int y=0;y<MH;y++)for(int x=0;x<MW;x++) {
      float e=.42f+.23f*std::sin(x*.19f)*std::cos(y*.17f)+.16f*std::sin(x*.08f+y*.14f)+.23f*(noise(rng)-.5f);
      Tile& t=at(x,y);
      t.terrain=e<.33f?Ocean:e<.49f?Grassland:e<.60f?Plains:e<.70f?Forest:e<.79f?Hills:Mountains;
      t.river=false; // connected river networks are generated below
    }
    // Trace continuous headwaters downhill to the nearest coast. Each river
    // occupies a chain of cardinally adjacent land tiles (not random dots).
    const int dx[4]={-1,1,0,0},dy[4]={0,0,-1,1};
    std::uniform_int_distribution<int> rx(2,MW-3),ry(2,MH-3);
    for(int riverIndex=0;riverIndex<16;riverIndex++){
      int x=rx(rng),y=ry(rng);
      if(at(x,y).terrain!=Mountains&&at(x,y).terrain!=Hills)continue;
      std::vector<unsigned char> visited(MW*MH,0);
      int length=0;
      for(int step=0;step<MW+MH;step++){
        if(!valid(x,y)||at(x,y).terrain==Ocean||visited[y*MW+x])break;
        visited[y*MW+x]=1;
        at(x,y).river=true;
        ++length;
        int best=-1;float bestScore=-1e9f;
        for(int k=0;k<4;k++){
          int nx=x+dx[k],ny=y+dy[k];
          if(!valid(nx,ny)||visited[ny*MW+nx])continue;
          const Terrain next=at(nx,ny).terrain;
          if(next==Ocean){best=k;break;}
          // Prefer lowlands and forward progress; noise avoids straight lines.
          float score=(next==Grassland?6:next==Plains?5:next==Forest?4:next==Hills?2:0)
            +noise(rng)*3.f + (float)ny/MH;
          if(score>bestScore){bestScore=score;best=k;}
        }
        if(best<0)break;
        int nx=x+dx[best],ny=y+dy[best];
        if(at(nx,ny).terrain==Ocean)break;
        x=nx;y=ny;
      }
    }
    at(settler.x,settler.y).terrain=Grassland;
    reveal(settler.x,settler.y);
  }

  void centerOn(int x,int y,int w,int h) {
    cameraX=(w-PANEL)/2.f-(x-y)*TW/2.f;
    cameraY=h/2.f-(x+y)*TH/2.f;
  }

  void drawMap(int w,int h) {
    for(int y=0;y<MH;y++)for(int x=0;x<MW;x++) {
      float sx=(x-y)*TW*.5f+cameraX,sy=(x+y)*TH*.5f+cameraY;
      if(sx < -TW||sx>w-PANEL+TW||sy < -TH||sy>h+TH)continue;
      Tile& t=at(x,y);
      SDL_FColor c=t.explored?color(t.terrain):SDL_FColor {
        .045f,.065f,.09f,1
      };
      if(t.explored && terrainTextures[(int)t.terrain]) {
        SDL_FRect dest {
          sx-32,sy-16,64,32
        };
        SDL_RenderTexture(renderer,terrainTextures[(int)t.terrain],nullptr,&dest);
      }
      else diamond(sx,sy,c);
      if(t.explored) {
        unsigned seed=(unsigned)(x*73856093u)^(unsigned)(y*19349663u);
        if(t.river) {
          // Connect tile center to adjacent river centers for a continuous
          // waterway. Short source/end segments remain visible at river tips.
          const int rdx[4]={-1,1,0,0},rdy[4]={0,0,-1,1};
          bool joined=false;
          for(int k=0;k<4;k++){
            int nx=x+rdx[k],ny=y+rdy[k];
            if(!valid(nx,ny)||!at(nx,ny).river)continue;
            float ex=sx+(rdx[k]-rdy[k])*TW*.25f;
            float ey=sy+(rdx[k]+rdy[k])*TH*.25f;
            line(sx,sy+2,ex,ey+2,{.12f,.38f,.66f,1});
            line(sx,sy,ex,ey,{.26f,.70f,.96f,1});
            joined=true;
          }
          if(!joined)line(sx-4,sy+2,sx+4,sy-2,{.26f,.70f,.96f,1});
        }
        if(t.mined){line(sx-10,sy-5,sx+1,sy-10,{.85f,.78f,.46f,1});line(sx+1,sy-10,sx+11,sy-1,{.85f,.78f,.46f,1});}
        if(t.irrigated) {
          line(sx-15,sy-2,sx+13,sy-2,{.28f,.74f,.98f,1});
          line(sx-10,sy+4,sx+18,sy+4,{.28f,.74f,.98f,1});
        }
        if(t.road) {
          // Join road segments to all adjacent road tiles, and to the tile edge for a continuous network.
          const int ddx[]= {
            -1,1,0,0,-1,-1,1,1
          },ddy[]= {
            0,0,-1,1,-1,1,-1,1
          };
          for(int k=0;k<8;k++) {
            int nx=x+ddx[k],ny=y+ddy[k];
            if(!valid(nx,ny)||!at(nx,ny).road)continue;
            float ex=sx+(ddx[k]-ddy[k])*TW*.25f,ey=sy+(ddx[k]+ddy[k])*TH*.25f;
            line(sx,sy+2,ex,ey+2,{.27f,.22f,.15f,1});
            line(sx,sy,ex,ey,{.84f,.68f,.39f,1});
          }
          rect(sx-3,sy-2,6,5,{.75f,.56f,.31f,1});
        }
        outline(sx,sy,{c.r*.8f,c.g*.8f,c.b*.8f,1});
      }
      if(x==selectedX&&y==selectedY)outline(sx,sy,{1,.94f,.2f,1});
    }
    // Enemy settlements share the same village/town/city art as player cities.
    // Unexplored settlements must not leak through fog of war.
    for(const auto& enemy:aiCities) {
      if(!at(enemy.x,enemy.y).explored)continue;
      float ex=(enemy.x-enemy.y)*TW*.5f+cameraX;
      float ey=(enemy.x+enemy.y)*TH*.5f+cameraY;
      int tier=enemy.population>=10?2:enemy.population>=7?1:0;
      int variant=(enemy.x*7+enemy.y*11)%3;
      SDL_Texture* tex=cityTextures[tier][variant];
      if(tex){
        SDL_FRect dest{ex-38,ey-67,76,70};
        SDL_RenderTexture(renderer,tex,nullptr,&dest);
      }else{
        rect(ex-13,ey-23,26,18,{.67f,.60f,.42f,1});
        rect(ex-9,ey-31,18,9,{.79f,.31f,.22f,1});
      }
      label(ex-22,ey-78,enemy.name+" ("+std::to_string(enemy.population)+")",{1,.45f,.40f,1});
      int faithCount=0;
      for(int r=0;r<RELIGION_COUNT;r++)if(enemy.religions&(1u<<r))++faithCount;
      int shown=0;
      for(int r=0;r<RELIGION_COUNT;r++)if(enemy.religions&(1u<<r)){
        float bx=ex+(shown-(faithCount-1)*.5f)*24.f;
        float by=ey-108.f;
        drawReligionSymbol(r,bx,by,1.f);
        // Highlight the holy city of each religion, including AI holy cities.
        if(holyX[r]==enemy.x && holyY[r]==enemy.y)
          rect(bx-9,by+11,18,2,{1.f,.82f,.23f,1});
        ++shown;
      }
    }
    for(const auto& c:cities) {
      float x=(c.x-c.y)*TW*.5f+cameraX,y=(c.x+c.y)*TH*.5f+cameraY;
      // Village: pop 1-6; Town: pop 7-9; City: pop 10+.
      int tier=c.population>=10?2:c.population>=7?1:0;
      int variant=(c.x*7+c.y*11)%3;
      SDL_Texture* tex=cityTextures[tier][variant];
      if(tex) {
        SDL_FRect dest {
          x-38,y-67,76,70
        };
        SDL_RenderTexture(renderer,tex,nullptr,&dest);
      }
      else  {
        rect(x-13,y-23,26,18,{.67f,.60f,.42f,1});
        rect(x-9,y-31,18,9,{.79f,.31f,.22f,1});
      }
      label(x-22,y-78,c.name+" ("+std::to_string(c.population)+")",{1,.92f,.55f,1});
      // Faith badges sit above the city name; show all religions present.
      // Holy cities get a golden underline on the appropriate badge.
      int faithCount=0;
      for(int r=0;r<RELIGION_COUNT;r++)if(c.religions&(1u<<r))++faithCount;
      int shown=0;
      for(int r=0;r<RELIGION_COUNT;r++)if(c.religions&(1u<<r)) {
        float bx=x+(shown-(faithCount-1)*.5f)*24.f;
        float by=y-108.f;
        drawReligionSymbol(r,bx,by,1.f);
        if(holyX[r]==c.x && holyY[r]==c.y)
          rect(bx-9,by+11,18,2,{1.f,.82f,.23f,1});
        ++shown;
      }

    }
    for(int i=0;i<(int)army.size();++i) {
      const auto& u=army[i];
      if(!u.alive)continue;
      if(u.hostile&&!at(u.x,u.y).explored)continue;
      // Fortified garrison units stay in the city roster but do not cover city artwork.
      if(u.fortified&&cityAt(u.x,u.y))continue;
      float ux=(u.x-u.y)*TW*.5f+cameraX,uy=(u.x+u.y)*TH*.5f+cameraY;
      int type=u.kind;
      if(unitSprite(type,0,&u)) {
        uint64_t elapsed=SDL_GetTicks()-u.animStart;
        bool attacking=u.attacking&&elapsed<500;
        bool moving=!attacking&&elapsed<350&&u.animStart>0;
        // Civilization II style: a single full-body map sprite.
        // Combat frames are used only by the separate battle window.
        int frame=0;
        if(moving) {
          float t=(float)elapsed/350.f;
          ux=((u.fromX+(u.x-u.fromX)*t)-(u.fromY+(u.y-u.fromY)*t))*TW*.5f+cameraX;
          uy=((u.fromX+(u.x-u.fromX)*t)+(u.fromY+(u.y-u.fromY)*t))*TH*.5f+cameraY;
        }
        const bool ship=navalUnit(type);
        const bool faithUnit=type==PROPHET||type==MISSIONARY;
        const float width=ship?38.f:(faithUnit?43.f:49.f);
        const float height=ship?34.f:(faithUnit?54.f:53.f);
        if(u.sleeping)SDL_SetTextureColorMod(unitSprite(type,frame,&u),115,115,115);
        drawContainedUnit(unitSprite(type,frame,&u),ux,uy-5,width,height);
        if(u.sleeping)SDL_SetTextureColorMod(unitSprite(type,frame,&u),255,255,255);
      }
      else  {
        rect(ux-8,uy-25,16,21,u.sleeping?SDL_FColor{.43f,.43f,.43f,1}:SDL_FColor{.72f,.24f,.17f,1});
        label(ux-12,uy-36,unitDisplayName(u.kind,u.civilization));
      }
      // Health bar: dark background, colored fraction, white edge.
      rect(ux-19,uy-58,38,6,{.06f,.07f,.09f,1});
      rect(ux-18,uy-57,36.f*std::clamp((float)u.hp/std::max(1,u.maxHp),0.f,1.f),4,        u.hostile?SDL_FColor{.92f,.23f,.22f,1}:SDL_FColor{.23f,.87f,.29f,1});
      if(u.fortified)label(ux-9,uy-49,"FORT",{1,.82f,.31f,1});
      if(u.sleeping)label(ux-14,uy-49,"SLEEP",{.75f,.79f,.86f,1});
      if(u.hostile)label(ux-15,uy-55,"ENEMY",{1,.30f,.25f,1});
      if(activeUnit==i)outline(ux,uy,{1,.95f,.12f,1});
    }
    if(settler.alive) {
      float x=(settler.x-settler.y)*TW*.5f+cameraX,y=(settler.x+settler.y)*TH*.5f+cameraY;
      if(unitSprite(0,0,&settler)) {
        SDL_FRect dest {
          x-28,y-65,56,60
        };
        if(settler.sleeping)SDL_SetTextureColorMod(unitSprite(0,0,&settler),115,115,115);
        drawContainedUnit(unitSprite(0,0,&settler),x,y-5,49,53);
        if(settler.sleeping)SDL_SetTextureColorMod(unitSprite(0,0,&settler),255,255,255);
      }
      else  {
        rect(x-6,y-19,12,16,settler.sleeping?SDL_FColor{.43f,.43f,.43f,1}:SDL_FColor{.93f,.92f,.88f,1});
        rect(x-4,y-26,8,8,settler.sleeping?SDL_FColor{.5f,.5f,.5f,1}:SDL_FColor{1,.82f,.36f,1});
      }
      rect(x-19,y-58,38,6,{.06f,.07f,.09f,1});
      rect(x-18,y-57,36.f*std::clamp((float)settler.hp/std::max(1,settler.maxHp),0.f,1.f),4,{.23f,.87f,.29f,1});
      if(settler.sleeping)label(x-14,y-49,"SLEEP",{.75f,.79f,.86f,1});
      if(activeUnit==-1)outline(x,y,{1,.95f,.12f,1});
    }
  }

  void drawPanel(int w,int h) {
    float left=(float)(w-PANEL);
    rect(left,0,PANEL,(float)h,{.10f,.13f,.17f,1});
    rect(left,0,3,(float)h,{.67f,.56f,.35f,1});
    rect(left,0,PANEL,32,{.24f,.28f,.24f,1});
    label(left+12,10,"CLASSIC EMPIRE 3.0",{1,.91f,.58f,1});
    label(left+12,45,"Turn: "+std::to_string(turn));
    label(left+12,62,"Cities: "+std::to_string(cities.size()));
    label(left+12,79,settler.alive?"Settler: "+std::to_string(settler.moves)+"/3 thirds":"Settler: city founded");
    label(left+12,105,"WORLD MAP",{1,.91f,.58f,1});
    const float ox=left+12,oy=125,cell=3.45f;
    for(int y=0;y<MH;y++)for(int x=0;x<MW;x++) {
      Tile& t=at(x,y);
      SDL_FColor c=t.explored?color(t.terrain):SDL_FColor {
        .035f,.055f,.075f,1
      };
      rect(ox+x*cell,oy+y*cell,cell,cell,c);
    }
    for(const auto& c:cities)rect(ox+c.x*cell-1,oy+c.y*cell-1,5,5,{1,.83f,.20f,1});
    if(settler.alive)rect(ox+settler.x*cell-1,oy+settler.y*cell-1,5,5,{1,1,1,1});
    for(const auto& u:army)if(u.alive&&(!u.hostile||at(u.x,u.y).explored)&&!(u.fortified&&cityAt(u.x,u.y)))rect(ox+u.x*cell-1,oy+u.y*cell-1,4,4,{1,.35f,.25f,1});
    float mapCx=((w-PANEL)/2.f-cameraX)/(TW*.5f),mapCy=(h/2.f-cameraY)/(TH*.5f);
    float wx=(mapCx+mapCy)*.5f,wy=(mapCy-mapCx)*.5f;
    rect(ox+wx*cell-3,oy+wy*cell-3,7,7,{1,.15f,.15f,1});
    int y0=312;
    rect(left+8,y0-7,PANEL-16,152,{.17f,.22f,.27f,1});
    rect(left+8,y0-7,PANEL-16,23,{.31f,.36f,.31f,1});
    label(left+18,y0,"KINGDOM REPORT",{1,.87f,.53f,1});
    label(left+18,y0+30,"Gold: "+std::to_string(gold)+"  "+GOVERNMENT_NAMES[government]);
    label(left+18,y0+48,"Tax "+std::to_string(tax)+"%  Science "+std::to_string(science)+"%");
    label(left+18,y0+66,"Research: "+std::string(research<0?"Choose (K)":TECHS[research]));
    label(left+18,y0+84,"Beakers: "+std::to_string(beakers));
    label(left+18,y0+97,"Faith: "+std::string(stateReligion<0?"None":RELIGION_NAMES[stateReligion]));
    Unit* u=active();
    label(left+18,y0+105,u?std::string("SELECTED: ")+unitDisplayName(u->kind,u->civilization):"No active unit",{1,.87f,.53f,1});
    if(u)label(left+18,y0+121,"A:"+std::to_string(unitAttackPower(u->kind))+" D:"+std::to_string(unitDefensePower(u->kind,-1))+" (Terrain +"+std::to_string(terrainDefenseBonus(u->x,u->y))+")  Moves:"+std::to_string(u->moves)+"/"+std::to_string(unitMoveAllowance(u->kind)*FULL_MOVE));
    if(cityAt(selectedX,selectedY))label(left+18,y0+125,"City: "+cityAt(selectedX,selectedY)->name);
    int cy=y0+158;
    rect(left+8,cy,PANEL-16,173,{.17f,.22f,.27f,1});
    rect(left+8,cy,PANEL-16,24,{.31f,.36f,.31f,1});
    label(left+18,cy+7,"COMMANDS",{1,.87f,.53f,1});
    label(left+18,cy+34,"Numpad: move   Tab: next unit");
    label(left+18,cy+53,"WASD: pan   Enter: next/turn");
    label(left+18,cy+72,"B: city R: road I: irrigate M: mine F: fortify");
    label(left+18,cy+91,"C: city production   K: research");
    label(left+18,cy+110,"T: taxes   G: government");
    label(left+18,cy+129,"X: pillage   F10: File menu");
    rect(left+18,cy+143,106,21,{.36f,.36f,.21f,1});
    label(left+23,cy+149,"NEXT UNIT");
    if(h>cy+350) {
      rect(left+8,cy+172,PANEL-16,67,{.17f,.22f,.27f,1});
      label(left+18,cy+185,"LATEST NEWS",{1,.87f,.53f,1});
      label(left+18,cy+205,message.substr(0,30));
    }
  }

  void drawCivilizationSelection(int w,int h) {
    rect(0,0,(float)w,(float)h,{.055f,.085f,.13f,1});
    float left=std::max(40.f,(w-760.f)*.5f),top=std::max(30.f,(h-650.f)*.5f);
    rect(left,top,760,650,{.14f,.20f,.25f,1});
    label(left+45,top+26,"CHOOSE YOUR CIVILIZATION",{1,.9f,.56f,1});
    label(left+45,top+58,"Select a culture before starting a new game",{.8f,.88f,.9f,1});
    for(int i=0;i<13;i++){
      int col=i%3,row=i/3;
      float x=left+35+col*240,y=top+95+row*86;
      rect(x,y,220,72,i==civilizationCursor?SDL_FColor{.42f,.48f,.30f,1}:SDL_FColor{.24f,.32f,.38f,1});
      label(x+12,y+22,std::to_string(i+1)+". "+CIV_NAMES[i],{1,.96f,.75f,1});
    }
    rect(left+38,top+553,330,50,{.26f,.48f,.29f,1});
    label(left+58,top+571,"START GAME [ENTER]",{1,1,.85f,1});
    rect(left+391,top+553,330,50,{.45f,.30f,.31f,1});
    label(left+416,top+571,"BACK [ESC]",{1,1,.85f,1});
  }

  void drawCompletion(int w,int h){
    if(completedProjects.empty()||bazaarMoviePlaying)return;
    const auto& n=completedProjects.front();
    float x=(w-PANEL-480)*.5f,y=(h-245)*.5f;
    rect(x,y,480,245,{.09f,.14f,.21f,1});
    rect(x+6,y+6,468,37,{.31f,.39f,.32f,1});
    label(x+18,y+18,"PRODUCTION COMPLETE",{1,.95f,.68f,1});
    label(x+22,y+67,n.city+" completed:");
    label(x+22,y+98,n.product,{1,.87f,.58f,1});
    // Show the actual production art used by the game, not a generic placeholder.
    // Units use the player's culture-specific animation frame where available.
    SDL_Texture* finishedArt=nullptr;
    SDL_FRect finishedDst{x+365,y+57,85,85};
    if((n.item>=0 && n.item<=4)||n.item==18||n.item==19)finishedArt=unitSprite(n.item,0);
    else if(n.item==12)finishedArt=unitSprite(12,0);
    else if(n.item==13)finishedArt=unitSprite(13,0);
    else if(n.item>=5 && n.item<12)finishedArt=itemTextures[n.item];
    if(n.item==BAZAAR_WONDER && bazaarSpriteSheet){
      SDL_FRect src{0,0,320,180};
      SDL_RenderTexture(renderer,bazaarSpriteSheet,&src,&finishedDst);
    } else if(finishedArt) {
      SDL_RenderTexture(renderer,finishedArt,nullptr,&finishedDst);
    }
    rect(x+24,y+173,205,44,{.28f,.44f,.31f,1});
    label(x+42,y+190,"GO TO CITY");
    rect(x+249,y+173,205,44,{.27f,.34f,.48f,1});
    label(x+290,y+190,"CONTINUE");
  }

  void drawBazaarMovie(int w,int h){
    if(!bazaarMoviePlaying)return;
    const uint64_t elapsed=SDL_GetTicks()-bazaarMovieStarted;
    if(elapsed>=BAZAAR_MOVIE_MS){bazaarMoviePlaying=false;return;}
    const float bw=std::min(840.f,float(w-80)),bh=std::min(565.f,float(h-80));
    const float x=(w-bw)*.5f,y=(h-bh)*.5f;
    rect(0,0,float(w),float(h),{.015f,.02f,.035f,1});
    rect(x,y,bw,bh,{.10f,.13f,.18f,1});
    rect(x+7,y+7,bw-14,44,{.48f,.32f,.15f,1});
    label(x+25,y+21,"THE GRAND BAZAAR - WONDER COMPLETED",{1,.96f,.70f,1});
    const float frameW=320.f,frameH=180.f;
    const int frame=int((elapsed/125)%24); // 8 frames/sec, 24-frame animated cycle.
    if(bazaarSpriteSheet){
      SDL_FRect src{float((frame%6)*320),float((frame/6)*180),frameW,frameH};
      SDL_FRect dst{x+22,y+64,bw-44,bh-142};
      SDL_RenderTexture(renderer,bazaarSpriteSheet,&src,&dst);
    }else{
      rect(x+22,y+64,bw-44,bh-142,{.30f,.20f,.10f,1});
      label(x+60,y+155,"Merchants gather from across the world!");
    }
    label(x+24,y+bh-60,"Your civilization's Marketplaces no longer cost maintenance.",{1,.95f,.73f,1});
    const int secondsLeft=int((BAZAAR_MOVIE_MS-elapsed+999)/1000);
    label(x+24,y+bh-35,"Celebration: "+std::to_string(secondsLeft)+" seconds   [ESC / ENTER / CLICK to skip]",{.85f,.90f,1,1});
  }

  void drawOverlay(int w,int h) {
    if(!researchScreen&&!taxScreen&&!advisorScreen&&!governmentScreen&&!religionScreen)return;
    float x=90,y=90,bw=(float)(w-PANEL-160),bh=540;
    rect(x,y,bw,bh,{.08f,.12f,.17f,1});
    rect(x+4,y+4,bw-8,40,{.32f,.34f,.29f,1});
    if(religionScreen) {
      label(x+20,y+16,"RELIGION - FOUND OR ADOPT A FAITH");
      label(x+20,y+64,"State religion: "+std::string(stateReligion<0?"None":RELIGION_NAMES[stateReligion]));
      label(x+20,y+91,"Polytheism: Greek / Aztec / Shinto");
      label(x+20,y+115,"Mysticism: Hinduism  |  Code of Laws: Buddhism");
      for(int i=0;i<RELIGION_COUNT;i++) {
        std::string status=religionFounders[i]<0?"[NOT FOUNDED]":religionFounders[i]==0?"[FOUNDED BY "+std::string(foundingCivilization(i))+"]":"[FOUNDED BY "+std::string(foundingCivilization(i))+"]";
        int worldPct=int(std::round(religionShare(i,false)));
      int ownPct=int(std::round(religionShare(i,true)));
      label(x+20,y+150+i*31,std::to_string(i+1)+". "+RELIGION_NAMES[i]+" "+status);
      label(x+36,y+166+i*31,"World: "+std::to_string(worldPct)+"%   Your civ: "+std::to_string(ownPct)+"%   Holy city controller: "+(holyCityController(i)==0?"You":holyCityController(i)>0?CIV_NAMES[holyCityController(i)-1]:"None"));
      }
      label(x+20,y+435,"1-8: choose a faith and receive a free Prophet");
      label(x+20,y+460,"R: ADOPT RELIGION (cycle faiths in your cities)");
      label(x+20,y+490,"Select the new Prophet beside your city; P to found. ESC: close.");
    }
    else if(researchScreen) {
      label(x+20,y+16,"SCIENCE ADVISOR - TECHNOLOGY TREE",{1,.93f,.65f,1});
      const auto positions=techPositions();
      const float originX=x+24,originY=y+68;
      const float viewportW=bw-48,viewportH=bh-123;
      SDL_Rect clip{int(originX),int(originY),int(viewportW),int(viewportH)};
      SDL_SetRenderClipRect(renderer,&clip);
      // Draw prerequisite links behind the technology cards.
      for(int i=0;i<TECH_COUNT;i++) {
        float destX=originX+positions[i].x-techScrollX;
        float destY=originY+positions[i].y-techScrollY+22;
        for(int req:{TECH_PREREQ[i],TECH_PREREQ2[i]}) {
          if(req<0)continue;
          float srcX=originX+positions[req].x-techScrollX+190;
          float srcY=originY+positions[req].y-techScrollY+22;
          SDL_FColor edge=known[req]?SDL_FColor{.39f,.79f,.47f,1}:SDL_FColor{.48f,.53f,.62f,1};
          float midX=(srcX+destX)*.5f;
          line(srcX,srcY,midX,srcY,edge);
          line(midX,srcY,midX,destY,edge);
          line(midX,destY,destX,destY,edge);
        }
      }
      for(int i=0;i<TECH_COUNT;i++) {
        float tx=originX+positions[i].x-techScrollX;
        float ty=originY+positions[i].y-techScrollY;
        if(tx+190<originX||tx>originX+viewportW||ty+48<originY||ty>originY+viewportH)continue;
        SDL_FColor fill=known[i]?SDL_FColor{.16f,.40f,.25f,1}:
          i==research?SDL_FColor{.53f,.39f,.16f,1}:
          canResearch(i)?SDL_FColor{.24f,.36f,.53f,1}:SDL_FColor{.24f,.26f,.31f,1};
        rect(tx,ty,190,48,fill);
        label(tx+7,ty+5,TECHS[i],{1,1,1,1});
        label(tx+7,ty+23,known[i]?"DISCOVERED":i==research?"RESEARCHING":
          canResearch(i)?"CLICK TO RESEARCH":"LOCKED",{.93f,.89f,.68f,1});
        // Small unlock badges (U=unit, B=building, R=religion, G=government).
        // Each badge has a distinct color and is displayed on the technology card.
        float badgeX=tx+114;
        auto unlockBadge=[&](const char* glyph,SDL_FColor color) {
          rect(badgeX,ty+28,17,16,color);
          label(badgeX+4,ty+29,glyph,{1,1,1,1});
          badgeX+=19;
        };
        for(int item=0;item<(int)(sizeof(ITEMS)/sizeof(ITEMS[0]));++item)
          if(ITEMS[item].tech==i)unlockBadge(ITEMS[item].building?"B":"U",
            ITEMS[item].building?SDL_FColor{.24f,.49f,.84f,1}:SDL_FColor{.70f,.30f,.24f,1});
        if(i==4||i==5||i==6||i==34)unlockBadge("R",{.54f,.30f,.68f,1});
        if(i==7||i==8||i==9||i==10||i==11)unlockBadge("G",{.55f,.45f,.17f,1});
      }
      SDL_SetRenderClipRect(renderer,nullptr);
      label(x+20,y+bh-45,"ARROWS: scroll tree  |  Click blue technology to research  |  ESC: close",{.94f,.89f,.68f,1});
      label(x+20,y+bh-24,"U: Unit  B: Building  R: Religion  G: Government  |  Beakers: "+std::to_string(beakers));
    }
    else if(governmentScreen) {
      label(x+20,y+16,"GOVERNMENT - CHANGE REGIME");
      label(x+20,y+65,std::string("Current: ")+GOVERNMENT_NAMES[government]);
      for(int i=0;i<8;i++) {
        if(i==Anarchy)continue;
        bool available=(GOV_TECH[i]<0||known[GOV_TECH[i]]) &&
          ((i!=Fundamentalism&&i!=DivineRight) || (stateReligion>=0 &&
           std::any_of(cities.begin(),cities.end(),[&](const City& c){return (c.religions&(1u<<stateReligion))!=0;})));
        const bool needsFaith=(i==Fundamentalism||i==DivineRight);
        const bool missingTech=GOV_TECH[i]>=0&&!known[GOV_TECH[i]];
        std::string status=missingTech?" [TECH REQUIRED]":(needsFaith&&!available?" [STATE RELIGION REQUIRED]":"");
        label(x+20,y+108+i*40,std::to_string(i+1)+"  "+GOVERNMENT_NAMES[i]+status,available?SDL_FColor{1,.91f,.59f,1}:SDL_FColor{.59f,.62f,.67f,1});
      }
      label(x+20,y+424,"Divine Right: +3 gold per Temple; requires state religion.");
      label(x+20,y+451,"Revolution causes one turn of Anarchy.");
    }
    else if(taxScreen) {
      label(x+20,y+16,"TREASURY - ALLOCATE TRADE");
      label(x+20,y+90,"Tax: "+std::to_string(tax)+"%   Science: "+std::to_string(science)+"%   Luxury: "+std::to_string(100-tax-science)+"%");
      label(x+20,y+135,"Left/Right: tax -/+ 10%   Up/Down: science +/- 10%");
      label(x+20,y+175,"Gold: "+std::to_string(gold)+"   Max rate: "+std::to_string(taxCap())+"%");
    }
    else {
      static constexpr const char* names[]= {
        "GENERAL MARA", "PROFESSOR ORIN", "MERCHANT VELA", "ENVOY SOL", "MINSTREL LYRA"
      };
      // Keep the entire council within the gameplay viewport, even at smaller sizes.
      float ox=x+20, oy=y+58;
      label(x+20,y+16,"THE HIGH COUNCIL - ANIMATED ADVISORS");
      float stageX=x+20,stageY=y+65,stageW=bw-235,stageH=300;
      rect(stageX-3,stageY-3,stageW+6,stageH+6,{.73f,.60f,.34f,1});
      rect(stageX,stageY,stageW,stageH,{.035f,.04f,.055f,1});
      int frame=0;
      if(advisorPlaying) {
        uint64_t elapsed=SDL_GetTicks()-advisorStart;
        frame=4+(int)((elapsed/220)%4);
      }
      SDL_Texture* portrait=advisorFrames[advisor][currentEra()][frame];
      if(portrait) {
        SDL_SetTextureScaleMode(portrait,SDL_SCALEMODE_NEAREST);
        float size=std::min(stageH-72,stageW-24);
        SDL_FRect dest {
          stageX+(stageW-size)*.5f,stageY+8,size,size
        };
        SDL_RenderTexture(renderer,portrait,nullptr,&dest);
      }
      else label(stageX+15,stageY+25,"Missing advisor frames. See README.");
      rect(stageX,stageY+stageH-50,stageW,50,{.025f,.03f,.04f,.94f});
      label(stageX+12,stageY+stageH-42,names[advisor]+std::string("  ERA ")+std::to_string(currentEra()+1),{1,.83f,.36f,1});
      std::string advice=advisorAdvice();
      // Debug font is fixed size: wrap captions to avoid clipping.
      for(size_t pos=0,lineNo=0;pos<advice.size()&&lineNo<3;lineNo++) {
        size_t len=std::min<size_t>(std::max(12,(int)(stageW/8)-4),advice.size()-pos);
        if(pos+len<advice.size()) {
          auto cut=advice.rfind(' ',pos+len);
          if(cut!=std::string::npos&&cut>pos)len=cut-pos;
        }
        label(stageX+12,stageY+stageH-28+(float)lineNo*11,advice.substr(pos,len));
        pos+=len;
        while(pos<advice.size()&&advice[pos]==' ')++pos;
      }
      for(int i=0;i<5;i++) {
        float bx=x+bw-205,by=y+65+i*54;
        rect(bx,by,188,46,i==advisor?SDL_FColor{.44f,.36f,.18f,1}:SDL_FColor{.19f,.24f,.30f,1});
        label(bx+8,by+10,std::to_string(i+1)+". "+names[i],{1,.96f,.78f,1});
        label(bx+8,by+26,i==advisor?"SELECTED":"CLICK TO SELECT",{.73f,.78f,.83f,1});
      }
      rect(stageX,stageY+stageH+14,140,32,{.31f,.43f,.28f,1});
      label(stageX+12,stageY+stageH+24,"TALK  [P]");
      rect(stageX+155,stageY+stageH+14,140,32,{.40f,.25f,.24f,1});
      label(stageX+166,stageY+stageH+24,"STOP  [S]");
      label(stageX,stageY+stageH+62,"Illustrated portraits with simple mouth and blink frames.",{.79f,.81f,.82f,1});
      label(stageX,stageY+stageH+80,"P: animate  S: stop  Esc: map");
    }
  }

  void draw() {
    int w=1280,h=800;
    SDL_GetRenderOutputSize(renderer,&w,&h);
    SDL_SetRenderDrawColor(renderer,17,25,36,255);
    SDL_RenderClear(renderer);
    if(mainMenu){if(civilizationSelection)drawCivilizationSelection(w,h);else drawMainMenu(w,h);SDL_RenderPresent(renderer);return;}
    drawMap(w,h);
    drawPanel(w,h);
    drawCity(w,h);
    drawOverlay(w,h);
    drawDiplomacy(w,h);
    if(faithDemandOpen&&pendingFaithDemand>=0){
      const float px=(w-PANEL-590.f)*.5f,py=h*.27f;
      rect(px,py,590,200,{.07f,.12f,.19f,.98f});
      rect(px+5,py+5,580,190,{.28f,.29f,.25f,1});
      label(px+20,py+22,"RELIGIOUS MAJORITY DEMANDS CHANGE",{1.f,.94f,.62f,1});
      label(px+20,py+65,std::string("Majority of cities follow ")+RELIGION_NAMES[pendingFaithDemand]);
      label(px+20,py+98,"Twenty consecutive turns of religious pressure.");
      label(px+20,py+133,"[A] Adopt faith   [R] Refuse: 5 turns of unrest");
      label(px+20,py+162,"Pressure returns if the majority remains unchanged.");
    }
    if(philosophyBonusOpen){
      auto options=philosophyBonusOptions();
      float px=(w-PANEL-610.f)*.5f,py=h*.17f;
      rect(px,py,610,470,{.07f,.12f,.19f,.98f});
      rect(px+5,py+5,600,460,{.29f,.28f,.23f,1});
      label(px+22,py+24,"OUR GREAT PHILOSOPHERS!",{1.f,.94f,.61f,1});
      label(px+22,py+56,"First to discover Philosophy! Choose one free technology:");
      for(int i=0;i<9;i++){
        int n=philosophyBonusPage*9+i;
        if(n>=int(options.size()))break;
        label(px+30,py+92+i*34,std::to_string(i+1)+". "+TECHS[options[n]]);
      }
      label(px+22,py+415,"1-9: select   Left/Right: change page");
      label(px+22,py+440,"Page "+std::to_string(philosophyBonusPage+1)+" / "+std::to_string(std::max(1,(int(options.size())+8)/9)));
    }
    if(conquestTechOpen){
      auto options=conquestTechOptions(conquestTechSource);
      float px=(w-PANEL-610.f)*.5f,py=h*.17f;
      rect(px,py,610,470,{.07f,.12f,.19f,.98f});
      rect(px+5,py+5,600,460,{.29f,.28f,.23f,1});
      label(px+22,py+24,"CAPTURED KNOWLEDGE — CHOOSE ONE TECHNOLOGY",{1.f,.94f,.61f,1});
      label(px+22,py+56,"Select one discovery from the defeated civilization:");
      for(int i=0;i<9;i++){
        int n=conquestTechPage*9+i;
        if(n>=int(options.size()))break;
        label(px+30,py+92+i*34,std::to_string(i+1)+". "+TECHS[options[n]]);
      }
      label(px+22,py+415,"1-9: select   Left/Right: change page");
      label(px+22,py+440,"Page "+std::to_string(conquestTechPage+1)+" / "+std::to_string(std::max(1,(int(options.size())+8)/9)));
    }
    if(conquestChoiceOpen){
      float px=(w-PANEL-490.f)*.5f,py=h*.32f;
      rect(px,py,490,150,{.08f,.13f,.19f,.98f});
      rect(px+5,py+5,480,140,{.30f,.29f,.23f,1});
      label(px+25,py+24,"CITY CONQUERED!",{1.f,.94f,.60f,1});
      label(px+25,py+66,"[K] Keep city and its buildings");
      label(px+25,py+98,"[R] Raze city permanently",{1.f,.64f,.58f,1});
    }
    if(conquestVictory()&&!victoryDismissed){
      float vx=(w-PANEL-550.f)*.5f,vy=h*.37f;
      rect(vx,vy,550,150,{.09f,.15f,.18f,.96f});
      rect(vx+8,vy+8,534,134,{.34f,.28f,.15f,1});
      label(vx+177,vy+44,"YOU WIN!",{1.f,.94f,.52f,1});
      label(vx+86,vy+89,"All rival civilizations have been defeated.",{1.f,1.f,.89f,1});
      label(vx+190,vy+115,"Press X to close");
    }

    if(conquestVictory()&&victoryDismissed)label(20,36,"YOU WIN!",{1.f,.94f,.52f,1});
    drawFileMenu(w);
    if(missionaryTargetOpen){
      float x=(w-PANEL-540.f)*.5f,y=h*.22f;
      rect(x,y,540,330,{.08f,.13f,.20f,.98f});
      label(x+18,y+20,"MISSIONARY: CHOOSE WHO TO CONVERT");
      label(x+18,y+48,"1: Unaffiliated / atheist");
      for(int r=0;r<RELIGION_COUNT;r++){
        label(x+18,y+78+r*31,std::to_string(r+2)+": "+RELIGION_NAMES[r]);
      }
      label(x+18,y+288,"Esc: Cancel  |  M: choose target near city");
    }
    drawCompletion(w,h);
    drawBazaarMovie(w,h);
    if(unitContextMenu) {
      rect(contextX,contextY,145,52,{.13f,.16f,.23f,1});
      rect(contextX+3,contextY+3,139,46,{.33f,.31f,.25f,1});
      label(contextX+9,contextY+17,"UNFORTIFY UNIT",{1,.91f,.59f,1});
    }
    SDL_RenderPresent(renderer);
  }

  void selectMouse(float mx,float my,int w,int h) {
    float ox=w-PANEL+12,oy=125,cell=3.45f;
    if(mx>=ox&&mx<ox+MW*cell&&my>=oy&&my<oy+MH*cell) {
      int x=(int)((mx-ox)/cell),y=(int)((my-oy)/cell);
      if(valid(x,y)) {
        centerOn(x,y,w,h);
        selectedX=x;
        selectedY=y;
      }
      return;
    }
    if(mx>=w-PANEL||cityScreen)return;
    float px=mx-cameraX,py=my-cameraY;
    int x=(int)std::round((px/(TW*.5f)+py/(TH*.5f))*.5f);
    int y=(int)std::round((py/(TH*.5f)-px/(TW*.5f))*.5f);
    if(valid(x,y)) {
      selectedX=x;
      selectedY=y;
      selectUnitAt(x,y);
    }
  }
