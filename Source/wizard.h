#include "brand.h"
// Self-contained first-run and setup cards. No network or browser automation.
static int step,complete,proceed,live=1,resume,portableGuide;
static I shell,card,back,next,lang,appearance,linkChoice,loginChoice,heading1,kicker,blurb,miniTitle,miniBody,boxMark;
static I paperBrush,quietBrush,brandBrush,markBrush,mainType,heavyType,bodyType,tinyType;
static unsigned fgColor,softColor,actionColor;
static void wizPalette(){
 if(paperBrush){DeleteObject(paperBrush);DeleteObject(quietBrush);DeleteObject(brandBrush);DeleteObject(markBrush);}
 fgColor=dark?0xfef5ef:0x30271b;
 softColor=dark?0xc8c0b3:0x705e50;
 actionColor=dark?0xcce971:0x685e00;
 paperBrush=CreateSolidBrush(dark?0x24211d:0xffffff);
 quietBrush=CreateSolidBrush(dark?0x3a3930:0xf0f7e9);
 brandBrush=CreateSolidBrush(0x756800);markBrush=CreateSolidBrush(0xb6c752);
}
static I typeface(int size,int weight){return CreateFontW(-size,0,0,0,weight,0,0,0,1,0,0,5,0,L"Segoe UI");}
static void wizardCopy(){
 SetWindowTextW(lang,de?L"English":L"Deutsch");
 SetWindowTextW(appearance,dark?T("Hell","Light"):T("Dunkel","Dark"));
 SetWindowTextW(back,step==0?T("Abbrechen","Cancel"):T("Zurück","Back"));
 SetWindowTextW(next,step==0?T("Weiter  →","Next  →"):step==1?(portableGuide?T("Los geht’s","Get started"):T("Installieren","Install")):T("App öffnen","Open app"));
 SetWindowTextW(linkChoice,live?T("✓  Browser verbinden","✓  Browser link"):T("–  Browser verbinden","–  Browser link"));
 SetWindowTextW(loginChoice,resume?T("✓  Beim Anmelden starten","✓  Resume at sign-in"):T("–  Beim Anmelden starten","–  Resume at sign-in"));
 int choices=step==1&&!portableGuide;
 ShowWindow(linkChoice,choices);ShowWindow(loginChoice,choices);
 ShowWindow(back,step!=2);ShowWindow(miniTitle,!choices);ShowWindow(miniBody,!choices);
 ShowWindow(lang,step!=2);ShowWindow(appearance,step!=2);
 SetWindowTextW(kicker,step==0?T("01     WILLKOMMEN","01     WELCOME"):step==1?T("02     EINRICHTUNG","02     SETUP"):T("03     BEREIT","03     READY"));
 if(step==0){
 SetWindowTextW(heading1,T("Mehr Zeit zum Lernen","Make room for study"));
 SetWindowTextW(blurb,T("Mit Lock In lernst du ohne Zeitlimit. Pit Stop gibt dir nach 50 Minuten zehn freie Minuten. Bei No Mercy bleiben die Sperren auch in der Pause aktiv.","Lock In gives you uninterrupted study time. Pit Stop gives you 10 minutes of freedom after 50 minutes of study. No Mercy keeps distractions blocked during breaks."));
 SetWindowTextW(miniTitle,T("Dein Passwort, deine Regeln","Your password, your rules"));
 SetWindowTextW(miniBody,T("Lege in der App ein eigenes Passwort mit 10 bis 128 Zeichen fest. Damit kannst du Einstellungen ändern und mit Turn off alle Sperren pausieren. Es gibt keinen Passwort-Reset.","Set a unique password of 10 to 128 characters in the app. Use it to change settings or pause all blocks with Turn off. There is no password reset."));
 }else if(step==1){
 SetWindowTextW(heading1,T("Dein Lernbereich","Your study space"));
 SetWindowTextW(blurb,portableGuide?T("Die App braucht Administratorrechte. Website-Sperren wirken auf dem ganzen PC. Eigene Regeln und Passwörter bleiben lokal.","The app needs administrator access. Website blocks apply across this PC. Custom rules and passwords stay local."):
 T("Installation für dein Windows-Konto mit Desktop-Symbol. Die App benötigt Adminrechte für PC-weite Sperren. Der optionale Browser-Zusatz lädt täglich 18+ und Glücksspiel-Listen vom Block List Project.","Install for this account with a desktop shortcut. The app needs admin access for PC-wide blocks. The optional extension downloads adult and gambling lists daily from The Block List Project."));
 SetWindowTextW(miniTitle,T("2.675 Domains inklusive","2,675 domains included"));
 SetWindowTextW(miniBody,T("Türkis bedeutet gesperrt. Mit dem Installer kannst du zusätzlich die Browser-Verbindung einrichten. Die Erweiterung aktivierst du selbst im Browser.","Teal means blocked. Setup can register the optional browser link. Enable the extension in your browser to use it."));
 }else{
 SetWindowTextW(heading1,T("Installation abgeschlossen","Installation complete"));
 SetWindowTextW(blurb,live?T("Aktiviere den Zusatz einmal je Browserprofil. Öffne brave://extensions, chrome://extensions oder edge://extensions und aktiviere den Entwicklermodus.","Enable the extension once per browser profile. Open brave://extensions, chrome://extensions or edge://extensions and enable developer mode."):
 T("Der lokale Schutz ist installiert. Starte die App und bestätige die Windows-Abfrage.","Local protection is installed. Open the app and confirm the Windows prompt."));
 SetWindowTextW(miniTitle,live?T("Letzter Schritt im Browser","One last step in your browser"):T("Lokaler Schutz","Local protection"));
 SetWindowTextW(miniBody,live?T("Wähle „Entpackte Erweiterung laden“ und den Ordner Browser. Beim Update reicht „Neu laden“. Mit „App öffnen“ öffnet sich auch der Installationsordner.","Select Load unpacked and choose the Browser folder. For updates, reload the extension. Open app also opens the installation folder."):
 T("2.675 Domains sind offline verfügbar. Du kannst die Browser-Verbindung später über das Setup ergänzen.","2,675 domains are available offline. You can enable the browser link later using setup."));
 }
 InvalidateRect(shell,0,1);
}
static I wizardProc(I h,unsigned m,I a,I b){
 if(m==16){complete=1;return 0;}
 if(m==20){int r[]={0,0,720,560};FillRect(a,r,paperBrush);
 shield(a,36,18,40);
 int sep[]={38,417,622,418};FillRect(a,sep,quietBrush);
 return 1;}
 if(m==312||m==309){SetBkMode(a,1);SetTextColor(a,b==kicker?actionColor:b==blurb||b==miniBody?softColor:fgColor);return paperBrush;}
 if(m==43){
 struct draw{unsigned type,id,item,act,state;I hwnd,dc;int rect[4];I data;} *d=(void*)b;
 int main=d->hwnd==next;
 FillRect(d->dc,d->rect,paperBrush);
 I pen=SelectObject(d->dc,GetStockObject(8)),br=SelectObject(d->dc,main?brandBrush:quietBrush);
 RoundRect(d->dc,0,0,d->rect[2],d->rect[3],17,17);
 // Keep keyboard focus inside the same rounded silhouette as the button.
 if((d->state&16)&&!(d->state&0x200)){
 SelectObject(d->dc,main?markBrush:brandBrush);
 RoundRect(d->dc,2,2,d->rect[2]-2,d->rect[3]-2,14,14);
 SelectObject(d->dc,main?brandBrush:quietBrush);
 RoundRect(d->dc,4,4,d->rect[2]-4,d->rect[3]-4,11,11);
 }
 SelectObject(d->dc,br);SelectObject(d->dc,pen);
 I type=SelectObject(d->dc,tinyType);SetTextColor(d->dc,main?0xffffff:actionColor);SetBkMode(d->dc,1);
 W s[100];GetWindowTextW(d->hwnd,s,100);DrawTextW(d->dc,s,-1,d->rect,37|0x800);
 
 SelectObject(d->dc,type);return 1;}
 if(m==273&&a>=1&&a<=6){
 if(a==1){if(step==1||step==2){complete=proceed=1;return 0;}step++;}
 if(a==2){if(!step){complete=1;return 0;}step--;}
 if(a==3)de=!de;
 if(a==4){dark=!dark;wizPalette();}
 if(a==5)live=!live;
 if(a==6)resume=!resume;
 wizardCopy();if(a==1||a==2)SetFocus(next);return 0;}
 return DefWindowProcW(h,m,a,b);
}
static I tile(int id,W*s,int x,int y,int w,int ht,I f){
 I c=CreateWindowExW(0,id?L"BUTTON":L"STATIC",s,0x50000000u|(id?0x1000b:0x80),x,y,w,ht,shell,id,GetModuleHandleW(0),0);
 SendMessageW(c,48,f,0);return c;
}
static int wizard(int page){
 complete=proceed=0;step=page;
 if(!shell){
 wizPalette();
 struct {unsigned style;void *fn;int a,b;I instance,icon,cursor,bg;W *menu,*name;} cls={0};
 cls.fn=wizardProc;cls.instance=GetModuleHandleW(0);cls.icon=LoadIconW(cls.instance,101);cls.cursor=LoadCursorW(0,32512);cls.name=L"YgnSetup80";
 if(!RegisterClassW(&cls))return 0;
 shell=CreateWindowExW(0,cls.name,L"youGotNoChance",0xca0000,((int)GetSystemMetrics(0)-676)/2,((int)GetSystemMetrics(1)-548)/2,676,548,0,0,cls.instance,0);
 if(!shell)return 0;
 frame(shell);
 I captionIcon=LoadImageW(cls.instance,101,1,GetSystemMetrics(49),GetSystemMetrics(50),0x8000);
 if(captionIcon)SendMessageW(shell,128,0,captionIcon);
 if(cls.icon)SendMessageW(shell,128,1,cls.icon);
 mainType=typeface(33,700);heavyType=typeface(21,650);bodyType=typeface(17,400);tinyType=typeface(15,600);
 tile(0,L"youGotNoChance",86,26,270,36,heavyType);
 lang=tile(3,L"",382,22,114,37,tinyType);appearance=tile(4,L"",506,22,116,37,tinyType);
 kicker=tile(0,L"",38,95,580,25,tinyType);heading1=tile(0,L"",38,124,584,51,mainType);
 blurb=tile(0,L"",38,187,584,109,bodyType);
 miniTitle=tile(0,L"",38,308,584,32,heavyType);miniBody=tile(0,L"",38,344,584,71,bodyType);
 linkChoice=tile(5,L"",38,313,282,58,tinyType);loginChoice=tile(6,L"",336,313,286,58,tinyType);
 back=tile(2,L"",38,440,148,42,tinyType);next=tile(1,L"",420,440,202,42,tinyType);
 }
 wizardCopy();ShowWindow(shell,5);SetForegroundWindow(shell);SetFocus(next);
 I msg[8];while(!complete&&(int)GetMessageW(msg,0,0,0)>0){
 if((unsigned)msg[1]==256&&msg[2]==9&&IsDialogMessageW(shell,msg))continue;
 if((unsigned)msg[1]==256&&msg[2]==13){I f=GetFocus();PostMessageW(shell,273,f==back?2:f==lang?3:f==appearance?4:f==linkChoice?5:f==loginChoice?6:1,0);continue;}
 TranslateMessage(msg);DispatchMessageW(msg);}
 ShowWindow(shell,0);return proceed;
}
