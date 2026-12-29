// Win32 COLORREF palettes, shared geometry for day and night.
#define BG (dark?0x191613:0xf7f7f5)
#define PAPER (dark?0x24211d:0xffffff)
#define HERO (dark?0x343028:0xf0f7e9)
#define FIELD (dark?0x302d28:0xf7f7f4)
#define INK (dark?0xf9f7f1:0x30271b)
#define SOFT (dark?0xc8c0b3:0x72665a)
#define BLUE (dark?0xcce971:0x685e00)
#define EDGE (dark?0x383530:0xe9e9e4)
#define SOFTBLUE (dark?0x3a3930:0xf0f7e9)
#define TEAL 0x675708
static I knob,solid;
static I inset,accent,activeFill,line,gold;
static void initTheme(){
 white=CreateSolidBrush(PAPER);green=CreateSolidBrush(dark?0x867700:0x756800);knob=CreateSolidBrush(0xffffff);solid=CreateSolidBrush(0x37241a);
 pale=CreateSolidBrush(SOFTBLUE);gray=CreateSolidBrush(FIELD);
 navy=CreateSolidBrush(HERO);canvas=CreateSolidBrush(BG);
 inset=CreateSolidBrush(FIELD);accent=CreateSolidBrush(dark?0x756800:INK);
 line=CreateSolidBrush(EDGE);gold=CreateSolidBrush(0x4699ee);
 activeFill=CreateSolidBrush(dark?0x5b5750:0xd9d6ce);
}
static void rounded(I dc,int x,int y,int w,int h,int r,I brush){
 I p=SelectObject(dc,GetStockObject(8)),b=SelectObject(dc,brush);
 RoundRect(dc,x,y,x+w,y+h,r,r);
 SelectObject(dc,b);SelectObject(dc,p);
}
static void background(I dc){
 block(dc,0,0,1050,700,canvas);
 if(startView){
 rounded(dc,283,88,450,484,28,line);rounded(dc,284,89,448,482,27,white);
 shield(dc,324,129,42);
 return;
 }
 int tops[]={22,142,428},heights[]={105,271,160};
 for(int i=1;i<3;i++){rounded(dc,741,tops[i],249,heights[i],23,line);rounded(dc,742,tops[i]+1,247,heights[i]-2,22,white);}
 for(int i=0;i<4;i++)block(dc,40+9*(i%2),608+9*(i/2),8,8,green);

 rounded(dc,20,22,970,105,25,navy);
 rounded(dc,438,142,289,446,23,line);rounded(dc,439,143,287,444,22,white);
 rounded(dc,20,142,403,446,23,line);rounded(dc,21,143,401,444,22,white);
 if(!config&&!db.count){
 rounded(dc,557,246,51,51,21,pale);
 for(int j=0;j<4;j++)rounded(dc,571+13*(j%2),260+13*(j/2),10,10,5,j==3?accent:green);
 }
 if(!config&&!custom)block(dc,41,357,360,1,line);
 rounded(dc,285,610,8,8,8,gold);
}
static I colors(I dc,I h,unsigned msg){
 int top=h==hero||h==heroHint,field=msg==307||msg==308||h==editor||h==appBox||h==siteBox||h==list||h==pw||h==confirm;
 unsigned bg=startView?(field?FIELD:PAPER):top?HERO:(h==status||h==version)?BG:field?FIELD:PAPER;
 unsigned fg=h==timer||h==sideHint?BLUE:h==subhead||h==selected||h==webtip||h==status||h==appHint||h==siteHint||h==bar||h==heroHint||h==empty?SOFT:INK;
 SetBkColor(dc,bg);SetTextColor(dc,fg);
 if(startView)return field?inset:white;
 return top?navy:(h==status||h==version)?canvas:field?inset:white;
}
static I drawControl(I b){
 struct draw{unsigned type,id,item,act,state;I hwnd,dc;int rect[4];I data;} *d=(void*)b;
 int id=d->id,w=d->rect[2],h=d->rect[3],off=d->state&4;
 int row=(id>=30&&id<=45&&id!=41)||id==49||id==56||id==71||id==72,primary=id==46||id==21||id==53;
 unsigned mask=row?(id>=71?1u<<(id-55):id==49?16384u:id==56?32768u:id==40?512u:1u<<(id>=42?id-32:id-30)):0u;
 unsigned picked=poweredOff?0:studying&&!breakEdit?(liveState==2?0u:liveState==1?(ALL_GROUPS&~4u):ALL_GROUPS):chosen;
 int marked=(picked&mask)!=0;
 I dc=d->dc;
 FillRect(dc,d->rect,(id==50||id==58||id==62||id==59)?navy:white);
 int r[4]={0,(d->state&1)?2:0,w,h};
 W text[96];GetWindowTextW(d->hwnd,text,96);
 I old=SelectObject(dc,medium);
 int prev=SetBkMode(dc,1);
 if(id==50||id==58||id==62||id==59){
 int active=id==59?poweredOff:studying&&(id==50?preset==0:id==58?preset==1:preset==3);
 int bright=active||(id==59&&switchingOff);
 rounded(dc,0,0,w,h,18,bright?green:off?gray:white);
 SetTextColor(dc,bright?0xffffff:off?SOFT:BLUE);
 int top[]={2,r[1]+4,w-2,27+r[1]},bot[]={2,25+r[1],w-2,h-3+r[1]};
 DrawTextW(dc,text,-1,top,37);
 SelectObject(dc,small);
 W *detail=id==59?(poweredOff?T("Alles frei","Unrestricted"):switchingOff?T("Zurück","Go back"):T("Mit Passwort","Password")):
 active?T("Aktiv","Active"):id==50?T("Ohne Timer","No timer"):L"50 / 10";
 DrawTextW(dc,detail,-1,bot,37);
 }else if(row){
 int partial=marked&&(picked&mask)!=mask;
 if(d->state&1)rounded(dc,0,0,w,h,14,pale);
 rounded(dc,w-44,(h-18)/2,34,18,18,partial?gold:marked?green:activeFill);
 rounded(dc,w-41+(marked?16:0),(h-12)/2,12,12,12,knob);
 SelectObject(dc,font);SetTextColor(dc,INK);r[0]=4;r[2]-=46;
 DrawTextW(dc,text,-1,r,36|0x800|0x8000);
 }else{
 I brush=off?gray:primary?green:id==1?accent:id==61?gray:id==52?white:pale;
 unsigned fg=off?(dark?0xae9e92:0x847465):primary||id==1?0xffffff:BLUE;
 rounded(dc,0,0,w,h,17,brush);SetTextColor(dc,fg);
 DrawTextW(dc,text,-1,r,37|0x800|0x8000);
 }
 if(d->state&16){int f[4]={4,3,w-4,h-3};DrawFocusRect(dc,f);}
 SetBkMode(dc,prev);SelectObject(dc,old);return 1;
}
