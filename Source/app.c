typedef long long I;
typedef unsigned short W;
#include "api.h"
#include "language.h"
static int dark;
#include "wizard.h"
typedef struct {unsigned count;W paths[50][512];} List;
List db;
W path[1024],pass[130],again[130];
unsigned char key[48],hash[32];
I win,pw,confirm,status,list,add,del,unlock,alg,deadline,init,inst,font,busy;
struct {unsigned size;I owner,inst; W *filter,*custom; unsigned max,index;W *file;unsigned cap;W *title;unsigned titlecap;W *dir,*label;unsigned flags;short offset,ext;W *def;I more[5];} of;
int disk(W *name,void *data,unsigned size,int write){
 I h=CreateFileW(name,write?0x40000000u:0x80000000u,1,0,write?2:3,128,0);
 if(h==-1)return 0;
 unsigned n=0;
 int ok=write?WriteFile(h,data,size,&n,0):ReadFile(h,data,size,&n,0);
 CloseHandle(h);return ok&&n==size;
}
I white,green,pale,gray,title,medium,headline,subhead,repeat,label,heading,guide,web,webtip,help,empty,selected,timer;
int last=-1;
W clocktext[6];
I makefont(int size,int weight){return CreateFontW(-size,0,0,0,weight,0,0,0,1,0,0,5,0,L"Segoe UI");}
void note(W *s){SetWindowTextW(status,tr(s));}
static int startView,childCount;
static I skipLogin;
static struct {I handle;int x,y,w,h,visible;} children[128];
static I regular[64];static int rc,collect;
I ui(W *kind,W *label,unsigned style,int x,int y,int w,int h,int id){
 I c=CreateWindowExW(0,kind,tr(label),0x50000000u|style,x,y,w,h,win,(I)id,inst,0);
 if(c&&childCount<128){
 int i=childCount++;children[i].handle=c;children[i].x=x;children[i].y=y;children[i].w=w;children[i].h=h;
 }
 if(label&&*label&&ncaptions<100){captions[ncaptions].handle=c;captions[ncaptions++].label=label;}
 if(collect&&rc<64)regular[rc++]=c;
 SendMessageW(c,48,font,1);return c;
}
#include "web.h"
#include "study.h"
W *base(W *s){W *v=s;while(*s){if(*s==92)v=s+1;s++;}return v;}
#include "gaming.h"
void details(){
 unsigned i=SendMessageW(list,0x188,0,0);
 SetWindowTextW(selected,i<db.count?db.paths[i]:L"");
 EnableWindow(del,deadline&&i<db.count);
}
void refresh(){
 int iconArea[]={553,241,613,302};InvalidateRect(win,iconArea,1);
 SendMessageW(list,0x184,0,0);
 for(unsigned i=0;i<db.count;i++)SendMessageW(list,0x180,0,(I)base(db.paths[i]));
 ShowWindow(empty,!db.count);ShowWindow(list,db.count!=0);
 if(db.count)SendMessageW(list,0x186,0,0);
 details();
}
void countdown(){
 int sec=(int)((deadline-GetTickCount64()+999)/1000);
 if(sec==last||sec<0||sec>300)return;
 last=sec;clocktext[0]='0';clocktext[1]='0'+sec/60;clocktext[2]=':';
 clocktext[3]='0'+(sec%60)/10;clocktext[4]='0'+sec%10;
 SetWindowTextW(timer,clocktext);
}
static unsigned cycle,videoPending;
static int switchingOff, poweredOff,breakEdit,editRequest,recovery,resuming;
static int preset=1;
static int canExit(){return init||(!studying&&!changing&&deadline&&GetTickCount64()<deadline);}
static I targetTime,nextTry,cycleButton;
#include "layout.h"
void mode(int);
#include "planui.h"
#include "link.h"
#include "rhythm.h"
#include "hover.h"
#include "startup.h"
void mode(int on){
 if(startView)leaveStart();
 switchingOff=0;
 publish();
 SetWindowTextW(langBtn,localNames[locale]);
 SetWindowTextW(themeBtn,dark?T("Hell","Light"):T("Dunkel","Dark"));
 breakEdit=on&&cycle&&liveState==2;
 
 EnableWindow(hustleBtn,!init&&!changing&&!studying&&!poweredOff);
 EnableWindow(powerButton,!init&&!changing);
 SetWindowTextW(powerButton,tr(poweredOff?L"Turn on":L"Turn off"));
 if(config)panel(0);
 domainView(0);
 SetWindowTextW(pw,L"");SetWindowTextW(confirm,L"");
 SetWindowTextW(change,tr(L"Passwort ändern"));

 EnableWindow(cycleButton,!init&&!changing&&!studying&&!config&&!poweredOff);



 EnableWindow(learn,!init&&!changing&&!poweredOff&&!studying);EnableWindow(change,!init&&!studying);
 EnableWindow(manage,on&&!studying&&!changing&&!poweredOff);
 if(!on)deadline=0;
 ShowWindow(confirm,init);ShowWindow(repeat,init);
 ShowWindow(label,!on);ShowWindow(pw,!on);ShowWindow(timer,on);
 SetWindowTextW(headline,tr(init?L"Passwort festlegen":on?L"Bearbeitung offen":L"Geschützt"));
 SetWindowTextW(subhead,tr(init?L"10 bis 128 Zeichen, zweimal eingeben.":on?L"Websperren bleiben aktiv.":L"Passwort zum Bearbeiten eingeben."));
 SetWindowTextW(unlock,tr(init?L"Einrichten":on?L"Jetzt sperren":L"5 Min. entsperren"));
 EnableWindow(gameButton,studying&&liveState!=2);
 SetWindowTextW(web,L"Websites");
 SetWindowTextW(bar,tr(studying?L"Passwort zum Beenden":L"Türkis = gesperrt   ·   Schalter speichern sofort"));
 SetWindowTextW(hero,tr(studying?L"Lernmodus aktiv":L"Dein Lernbereich"));

 syncboxes();
 EnableWindow(add,on&&!poweredOff);refresh();if(poweredOff)EnableWindow(del,0);
 int can=on&&okweb&&!poweredOff;
 for(int i=0;i<GROUPS;i++)EnableWindow(boxes[i],can||(i==2&&studying==1&&!cycle&&okweb));
 SetWindowTextW(boxes[2],studying&&!cycle?(liveState?L"YouTube frei":L"YouTube"):L"YouTube");
 EnableWindow(editor,can);EnableWindow(focus,can);
 EnableWindow(customButton,can);
 EnableWindow(apply,can||studying);EnableWindow(reset,can);
 note(!okweb?L"Website-Liste nicht lesbar. Die Anleitung enthält Hinweise.":init?L"Willkommen. Wähle ein eigenes Passwort für diesen PC.":on?L"Schalter speichern sofort. Apps werden nach fünf Minuten wieder gesperrt.":L"Zum Fortsetzen Passwort eingeben. X minimiert das Fenster.");
 if(studying){
 SetWindowTextW(headline,tr(studying==1?L"Fokus geschützt":L"Fokus prüfen"));
 SetWindowTextW(subhead,tr(cycle?L"Nur mit Passwort beenden.":T("YouTube mit Passwort freigeben.","Use your password for YouTube.")));
 if(cycle){

 SetWindowTextW(headline,tr(recovery?L"Erholung":liveState==2?L"Freizeit":L"Lernzeit"));
 SetWindowTextW(web,L"Websites");

 SetWindowTextW(unlock,tr(L"Timer beenden"));
 last=-1;leftSeconds=-1;cycleLabel();
 }
 if(!cycle)SetWindowTextW(unlock,tr(L"Fokus beenden"));
 }
 if(breakEdit){
 SetWindowTextW(headline,tr(L"Pause bearbeiten"));SetWindowTextW(web,tr(L"Websites"));
 SetWindowTextW(subhead,tr(L"Änderungen für später. Die Pause bleibt frei."));SetWindowTextW(unlock,tr(L"Jetzt sperren"));
 SetWindowTextW(bar,tr(L"Normale Sperren nach dem Fokus"));
 note(L"Bearbeitung endet spätestens mit der Pause. Der Timer läuft weiter.");
 }
 if(poweredOff){
 SetWindowTextW(hero,T("Alles frei","All access"));
 SetWindowTextW(bar,tr(L"Auswahl bleibt gespeichert"));
 SetWindowTextW(headline,on?T("Entsperrt","Unlocked"):T("Schutz pausiert","Protection off"));
 SetWindowTextW(subhead,on?T("Mit X schließen. Die Sperren bleiben pausiert.","Close with X. Your blocks stay paused."):T("Zum Schließen das Passwort eingeben.","Enter your password to close the app."));
 note(T("Mit Turn on oder beim nächsten App-Start gelten deine Sperren wieder.","Turn on or reopen the app to restore your saved blocks."));
 }
 InvalidateRect(learn,0,0);InvalidateRect(cycleButton,0,0);InvalidateRect(hustleBtn,0,0);InvalidateRect(powerButton,0,0);
 hintIndex=-1;updateHint(0);
 if(on){last=-1;countdown();SetFocus(poweredOff?powerButton:add);}else SetFocus(pw);
}
static void powerView(){
 int open=!switchingOff;
 mode(0);
 if(!open)return;
 switchingOff=1;
 SetWindowTextW(headline,T("Alle Sperren lösen","Pause all blocks"));
 SetWindowTextW(subhead,T("Passwort eingeben, um alles freizugeben.","Enter your password to allow all apps and sites."));
 SetWindowTextW(unlock,T("Alles freigeben","Turn off blocks"));
 SetWindowTextW(powerButton,tr(L"Abbrechen"));hintIndex=-1;updateHint(0);
 EnableWindow(hustleBtn,0);EnableWindow(change,0);EnableWindow(learn,0);EnableWindow(cycleButton,0);EnableWindow(boxes[2],0);
 note(L"Passwort erforderlich. Der Timer endet. Die Website-Sperren pausieren auf dem ganzen PC.");
 SetFocus(pw);
}
static void finishPowerOff(){
 busy=1;
 int ok=loadhosts();
 if(ok&&(chosen||domains[0])){
 okweb=1;pauseKind=2;ok=writeNow(1)&&pauseKind==2;
 }
 if(!ok){
 okweb=loadhosts();busy=0;mode(0);
 note(L"App bleibt offen. Website-Sperren konnten nicht sicher aufgehoben werden. Rechte prüfen.");return;
 }
 releaseGames();RefreshPolicy(0);poweredOff=1;busy=0;deadline=GetTickCount64()+300000;mode(1);
}
static void powerOn(){
 busy=1;int ok=loadhosts();
 if(ok&&pauseKind){okweb=1;pauseKind=0;ok=writeNow(1);}
 busy=0;if(!ok){note(L"Schutz nicht aktiviert. Schreibrechte prüfen.");return;}
 poweredOff=0;okweb=1;mode(0);
}
void auth(){
 if(changing&&GetTickCount64()>=changeUntil){passwordView(0);note(L"Zeit abgelaufen. Bitte Passwortänderung neu starten.");return;}
 if(changing==2){newPassword();return;}
 if(deadline){mode(0);return;}
 int n=GetWindowTextW(pw,pass,130);
 int ok=n>=10&&n<=128;
 if(init){
 ok=ok&&GetWindowTextW(confirm,again,130)==n;
 for(int i=0;i<n;i++)if(pass[i]!=again[i])ok=0;
 SetWindowTextW(confirm,L"");
 }
 SetWindowTextW(pw,L"");
 if(ok)ok=!((int)BCryptDeriveKeyPBKDF2(alg,pass,2*n,key,16,(I)600000,hash,32,0));
 for(int i=0;i<130;i++)((volatile W*)pass)[i]=((volatile W*)again)[i]=0;
 if(!ok){note(init?L"Passwörter müssen gleich sein (10–128 Zeichen).":L"Passwort ungültig.");return;}
 if(init){
 for(int i=0;i<32;i++)key[16+i]=hash[i];
 if(!disk(L"schloss.bin",key,48,1)){note(L"Schreiben fehlgeschlagen. ZIP vollständig entpacken.");return;}
 init=0;ShowWindow(confirm,0);
 }else{
 int diff=0;for(int i=0;i<32;i++)diff|=hash[i]^key[i+16];
 if(diff){note(L"Passwort falsch.");return;}
 }

 if(changing==1){passwordView(2);return;}
 int turnOff=switchingOff;
 if(studying){
 if(editRequest&&cycle&&liveState==2){deadline=GetTickCount64()+300000;mode(1);return;}
 if(videoPending){toggleVideo();return;}
 busy=1;
 if((liveState||pauseKind)&&!setSession(0,1)){busy=0;note(L"Sperren konnten nicht wiederhergestellt werden. Windows-Rechte prüfen.");return;}
 if((cycle||remembered())&&!DeleteFileW(rhythmFile)&&remembered()){
 busy=0;note(L"Timerdatei konnte nicht entfernt werden. Ordnerrechte prüfen.");return;}
 int stopped=stopBrowserRules();busy=0;
 if(!stopped){if(cycle)remember();note(L"Browserregeln verändert. Windows abmelden und erneut anmelden.");return;}

 releaseGames();resuming=0;recovery=0;cycle=0;studying=0;browserMask=0;RefreshPolicy(0);mode(0);if(turnOff){finishPowerOff();return;}note(L"Fokus beendet. Normale Sperren aktiv. Offene Tabs bei Bedarf neu laden.");return;
 }
 if(turnOff){finishPowerOff();return;}
 deadline=GetTickCount64()+300000;mode(1);
 ShowWindow(win,9);SetForegroundWindow(win);
}
void tick(){
 if(cycle){busy=1;transition();cycleLabel();busy=0;}
 if(changing&&GetTickCount64()>=changeUntil){passwordView(0);note(L"Passwortänderung nach zwei Minuten abgebrochen.");}
 if(deadline&&GetTickCount64()>=deadline)mode(0);
 if(deadline)countdown();
 if(poweredOff||(cycle&&liveState==2&&!resuming)||init||deadline||(!studying&&!db.count))return;
 if(studying&&held<totalGames&&GetTickCount64()-lastRefresh>=2500){openGames();lastRefresh=GetTickCount64();}
 I fg=GetForegroundWindow();if(!fg||fg==win)return;
 unsigned pid=0,n=1024;GetWindowThreadProcessId(fg,&pid);
 if(studying&&pid==GetCurrentProcessId())return;
 I h=OpenProcess(0x1000,0,pid);if(!h)return;
 int ok=QueryFullProcessImageNameW(h,0,path,&n);CloseHandle(h);
 if(ok&&studying){
 caption[0]=0;
 W *process=base(path);
 if(eq(process,L"javaw.exe")||eq(process,L"java.exe")||eq(process,L"ApplicationFrameHost.exe"))GetWindowTextW(fg,caption,256);
 if((recovery&&eq(process,L"Spotify.exe"))||(resuming&&browserID(process))||!focusAllowed(path,caption)){
 checkGame(fg,path);
 ShowWindowAsync(fg,6);ShowWindow(win,9);SetForegroundWindow(win);SetFocus(pw);
 note(browserID(process)?L"Für diesen Browser fehlen Lernregeln. Bitte einen freigegebenen Browser verwenden.":L"Fokus aktiv. Nur freigegebene Programme sind verfügbar.");}
 return;
 }
 if(ok)for(unsigned i=0;i<db.count;i++)if(!(int)lstrcmpiW(path,db.paths[i])){
 SendMessageW(list,0x186,i,0);details();ShowWindowAsync(fg,6);ShowWindow(win,9);SetForegroundWindow(win);SetFocus(pw);note(L"App minimiert. Passwort eingeben und erneut öffnen.");break;}
}
#include "activate.h"
#include "welcome.h"
I proc(I h,unsigned m,I a,I b){
 if(m==OPEN_WINDOW&&!webmode)return activate(h);
 if(m==20){background(a);return 1;}
 if(m==309||m==312||m==307||m==308)return colors(a,b,m);
 if(m==43)return drawControl(b);
 if(m==16){
 if(busy)return 0;
 if(canExit())ExitProcess(0);
 if(switchingOff)mode(0);
 if(changing)passwordView(0);
 note(L"Zum Schließen erst mit Passwort entsperren.");
 ShowWindow(h,6);return 0;}
 if(m==275){if(!busy){tick();updateHint(hoverMode());}return 0;}
 if(m==273&&!busy){
 if(startView){
 if(a==1){auth();if(startView)SetFocus(pw);}
 else if(a==73)mode(0);
 return 0;
 }
 if(a==63){language();return 0;}
 if(a==74){switchTheme();return 0;}

 if(a==1){auth();return 0;}
 if(a==59&&!init&&!changing){if(poweredOff)powerOn();else powerView();return 0;}
 if(switchingOff)return 0;
 if(poweredOff&&a!=52)return 0;
 if(a==65&&cycle&&liveState==2&&!deadline){editRequest=1;auth();editRequest=0;if(!deadline){SetFocus(pw);note(L"Passwort eingeben, dann Bearbeiten anklicken.");}return 0;}
 if(a==32&&studying==1&&!cycle&&okweb){
 if(liveState==1)toggleVideo();
 else{videoPending=1;auth();videoPending=0;if(!liveState){SetFocus(pw);note(L"Rechts Passwort eingeben, dann den YouTube-Schalter anklicken. Der Fokus bleibt aktiv.");}}
 return 0;}
 if((a==58||a==62)&&!init&&!changing&&!config&&!studying){preset=a==62?3:1;busy=1;beginFocus(1,0);busy=0;return 0;}
 if(a==47&&studying){showWebStatus();return 0;}
 if(a==55&&studying){gameReport();return 0;}
 if(a==50&&!init&&!changing&&!config&&!studying){preset=0;busy=1;beginFocus(0,0);busy=0;return 0;}
 if(a==52&&!init&&!studying&&!config){passwordView(changing?0:1);return 0;}
 if(a==51&&!studying&&deadline&&GetTickCount64()<deadline){panel(!config);return 0;}
 if(a==67&&config&&!studying&&deadline&&GetTickCount64()<deadline){
 stagedStrict=!stagedStrict;researchCaption();
 note(stagedStrict?T("Nur eingetragene und integrierte Lernseiten. Zum Übernehmen Liste speichern.","Built-in and listed study sites only. Save the list to apply."):T("Unbekannte Seiten sind erlaubt. Bekannte Ablenkungen bleiben gesperrt. Liste speichern.","Unknown sites are allowed. Known distractions stay blocked. Save the list to apply."));return 0;}
 if(a==54&&config){panel(0);note(L"Freigabeliste unverändert.");return 0;}
 if(a==53&&!studying&&config&&deadline&&GetTickCount64()<deadline){savePlan();return 0;}
 if(a==0x30014&&deadline&&custom){editingDomains=1;note(L"Eigene Einträge mit „Speichern“ übernehmen.");}
 if(deadline&&GetTickCount64()<deadline&&okweb){
 if(a==46&&!config&&!custom){domainView(1);return 0;}
 if(a==48&&custom){domainView(0);note(L"Eigene Sperren unverändert.");return 0;}
 if(a==21&&custom){busy=1;int ok=saveweb(0);busy=0;if(ok){domainView(0);publish();}else loadhosts();return 0;}
 if(custom||config)return 0;
 if((a>=30&&a<=45)||a==49||a==56||a==71||a==72){
 unsigned before=chosen;toggle((int)a);busy=1;
 if(!saveweb(0)){chosen=before;syncboxes();}else publish();
 busy=0;return 0;}
 if(a==22){if(!saveweb(1)){loadhosts();syncboxes();}else publish();return 0;}
 }
 if(a==65540)details();
 if(!deadline||GetTickCount64()>=deadline)return 0;
 if(a==2||a==3){
 if(a==2){
 if(db.count>=50){note(L"Maximal 50 Apps.");return 0;}
 W *target=db.paths[db.count];target[0]=0;
 of.size=152;of.owner=h;of.filter=L"Programme (*.exe)\0*.exe\0";of.file=target;of.cap=512;of.flags=0x1808;
 int chosen=GetOpenFileNameW(&of);
 if(!chosen||!deadline||GetTickCount64()>=deadline)return 0;
 GetModuleFileNameW(0,path,1024);if(!(int)lstrcmpiW(path,target))return 0;
 for(unsigned i=0;i<db.count;i++)if(!(int)lstrcmpiW(target,db.paths[i])){note(L"Diese App steht bereits in der Liste.");return 0;}
 db.count++;
 }else{
 unsigned i=SendMessageW(list,0x188,0,0);if(i>=db.count)return 0;
 db.count--;if(i!=db.count)lstrcpyW(db.paths[i],db.paths[db.count]);
 }
 refresh();note(a==2?L"App hinzugefügt. Jetzt sperren oder weitere App wählen.":L"App entfernt.");if(!disk(L"Apps.dat",&db,sizeof db,1))note(L"Liste nur bis zum Neustart gespeichert.");
 }
 return 0;
 }
 return DefWindowProcW(h,m,a,b);
}
struct {unsigned style;void *fn;int a,b;I instance,icon,cursor,bg;W *menu,*name;} wc;
I msg[8];
static void fail(W *reason){
 MessageBoxW(0,reason,L"youGotNoChance",16);ExitProcess(1);
}
void start(){
 SetProcessDPIAware();
 int argc=0;
 W **argv=(W**)CommandLineToArgvW(GetCommandLineW(),&argc);
 if(argv&&argc==3&&!lstrcmpiW(argv[1],L"/apply"))ExitProcess(helper(argv[2]));
 {
 I mutex=CreateMutexW(0,0,L"Local\\LernSchloss31");
 if(!mutex){MessageBoxW(0,L"Start fehlgeschlagen. Windows-Sitzung prüfen.",L"youGotNoChance",16);ExitProcess(1);}
 if((unsigned)GetLastError()==183){
 int state=reopen();
 if(state!=1)MessageBoxW(0,state<0?L"R1: Das Fenster antwortet nicht. Bitte beide Starts mit denselben Rechten ausführen.":L"R2: Kein sichtbares Fenster gefunden. Bitte Windows neu starten und nur Version 8.2 öffnen.",L"youGotNoChance",48);
 ExitProcess(0);}
 }
 int n=GetModuleFileNameW(0,path,1024);
 if(!n||n>=1024)fail(L"S1 – Der Pfad zur EXE ist zu lang.");
 lstrcpyW(exe,path);
 while(n&&path[n-1]!=92)n--;
 path[n]=0;
 if(!SetCurrentDirectoryW(path))fail(L"S2 – Ordner nicht erreichbar. ZIP vollständig entpacken.");
 int first=!disk(L"Language.dat",&locale,4,0);
 if(locale>=20)locale=0;
 de=locale==1;
 if(!disk(L"Theme.dat",&dark,4,0)||dark!=1)dark=0;
 int fromSetup=argv&&argc==2&&(!lstrcmpiW(argv[1],L"/setupDD")||!lstrcmpiW(argv[1],L"/setupDL")||!lstrcmpiW(argv[1],L"/setupED")||!lstrcmpiW(argv[1],L"/setupEL"));
 if(first||fromSetup){
 if(fromSetup){de=argv[1][6]=='D';dark=argv[1][7]=='D';}
 else{portableGuide=1;if(!wizard(0))ExitProcess(0);}
 if(first||locale<2)locale=de;else de=0;
 disk(L"Language.dat",&locale,4,1);disk(L"Theme.dat",&dark,4,1);}
 if(BCryptOpenAlgorithmProvider(&alg,L"SHA256",0,8))fail(L"S3 – Windows konnte das Passwortverfahren nicht starten.");
 init=!disk(L"schloss.bin",key,48,0);
 if(init){
 unsigned err=GetFileAttributesW(L"schloss.bin");
 if(err!=0xffffffffu||GetLastError()!=2)fail(L"S4 – schloss.bin ist nicht lesbar oder unvollständig. Bitte die Datei aufbewahren.");
 }
 if(init&&webmode){MessageBoxW(0,L"Bitte zuerst in youGotNoChance ein Passwort einrichten.",L"youGotNoChance",48);ExitProcess(1);}
 if(init&&(int)BCryptGenRandom(0,key,16,2))fail(L"S5 – Zufallswerte fehlen.");
 if(webmode||!disk(L"Apps.dat",&db,sizeof db,0)||db.count>50)db.count=0;
 for(unsigned i=0;i<db.count;i++)db.paths[i][511]=0;
 inst=GetModuleHandleW(0);wc.instance=inst;wc.fn=proc;wc.name=webmode?L"yougotnochanceWeb3":L"LernSchloss31";initTheme();wc.bg=0;wc.icon=LoadIconW(inst,101);wc.cursor=LoadCursorW(0,32512);
 if(!RegisterClassW(&wc))fail(L"S6 – Fensterklasse konnte nicht registriert werden.");
 font=makefont(16,400);title=makefont(30,700);medium=makefont(16,600);
 win=CreateWindowExW(0,wc.name,L"youGotNoChance",0xca0000,0x80000000u,0,1032,703,0,0,inst,0);
 if(!win)fail(L"S7 – Das Hauptfenster konnte nicht erstellt werden.");
 frame(win);
 I smallIcon=LoadImageW(inst,101,1,GetSystemMetrics(49),GetSystemMetrics(50),0x8000);
 if(smallIcon)SendMessageW(win,128,0,smallIcon);
 if(wc.icon)SendMessageW(win,128,1,wc.icon);
 okweb=loadhosts();
 if(!okweb){domains[0]=0;chosen=0;}
 if(disk(L"Fokus.dat",&draft,sizeof draft,0)&&draft.apps[FMAX-1]==0&&draft.sites[FMAX-1]==0&&readPlan(&draft)){
 for(unsigned j=0;j<sizeof plan;j++)((char*)&plan)[j]=((char*)&draft)[j];}
 if(!disk(L"Policy.dat",&strictSites,4,0)||strictSites!=1)strictSites=0;
 readPlan(&plan);if(!init&&hasRules()){
 liveState=pauseKind;browserMask=activePairs();
 if(!browserMask){
 for(liveState=0;liveState<3;liveState++){browserMask=activePairs();if(browserMask)break;}
 if(!browserMask)liveState=0;
 }
 studying=(browserMask&4)?1:2;
 }
 page();studyControls();panel(0);
 if(!hustleBtn||!powerButton||!cycleButton||!pw||!confirm||!unlock||!editor||!apply||!list||!learn||!change||!manage||!siteBox||!appBox)fail(L"S9 – Bedienelemente konnten nicht erstellt werden.");
 mode(0);
 if(studying)gameScan();
 for(int i=0;i<GROUPS;i++)if(!boxes[i])fail(L"S9 – Schalter fehlen.");
 if(!SetTimer(win,1,200,0))fail(L"S8 – Die App-Prüfung konnte nicht starten.");
 skipLogin=button(T("Ohne Bearbeitung fortfahren","Continue without editing"),328,434,360,73);
 if(!skipLogin)fail(L"S9 - Login");
 ShowWindow(skipLogin,0);
 if(!init&&!studying&&!remembered())enterStart();
 ShowWindow(win,5);activate(win);SetFocus(pw);
 busy=1;

 if(okweb&&upgrade71&&!pauseKind&&!writeNow(1)){
 MessageBoxW(win,T("Aktualisierung der Website-Sperren fehlgeschlagen. Berechtigungen prüfen.","Could not update website rules. Check permissions."),L"youGotNoChance",48);
 }
 if(pauseKind||liveState){
 if(studying&&browserMask){if(!setSession(0,1))note(L"Unterbrochene Pause. Bitte die Sperren mit Passwort prüfen.");}
 else if(!studying){pauseKind=0;if(!writeNow(1)){
 MessageBoxW(win,L"Die Website-Sperren sind noch pausiert. Bitte erneut mit Schreibrechten starten.",L"Schutz inaktiv",48);ExitProcess(1);
 }}
 }
 if(!init&&remembered()){
 preset=savedPreset();
 if(!liveState&&!pauseKind&&okweb&&canWriteHosts()&&(!studying||studying==1))beginFocus(preset!=0,1);
 if(!cycle&&!(preset==0&&studying==1)){
 if(!studying){studying=2;mode(0);gameScan();}
 note(L"Timer unterbrochen. Rechte prüfen und als Administrator neu öffnen.");
 }
 }else if(!studying&&okweb&&GetFileAttributesW(L"Webstart70.dat")==0xffffffffu){
 unsigned done=1;
 if(chosen==ALL_GROUPS)disk(L"Webstart70.dat",&done,4,1);
 else if(MessageBoxW(win,L"Alle 2.675 Domains für diesen PC sperren? Die 18 Schalter umfassen auch Sport und Unterhaltung. 18+ enthält auch Cannabis-Seiten. Eigene Domains bleiben erhalten. Schalter werden künftig sofort gespeichert.",L"Standardsperren einrichten",0x24)==6){
 unsigned before=chosen;chosen=ALL_GROUPS;
 if(writeNow(1)){disk(L"Webstart70.dat",&done,4,1);note(L"Alle Kategorien sind gesperrt.");}
 else{chosen=before;note(L"Standardsperren nicht gespeichert. Bitte „Alle sperren“ verwenden.");}
 }
 }
 if(studying&&!cycle&&!remembered()&&!liveState&&!pauseKind)mode(0);
 syncboxes();publish();busy=0;SetFocus(pw);
 while((int)GetMessageW(msg,0,0,0)>0){if((unsigned)msg[1]==256&&msg[2]==13&&(msg[0]==pw||msg[0]==confirm)){if((init||changing==2)&&msg[0]==pw)SetFocus(confirm);else auth();continue;}if((unsigned)msg[1]==256&&msg[2]==9&&IsDialogMessageW(win,msg))continue;TranslateMessage(msg);DispatchMessageW(msg);}
 ExitProcess(0);
}
