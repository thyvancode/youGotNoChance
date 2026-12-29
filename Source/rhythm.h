// A monotonic deadline drives each phase. Only the normal authentication
// path can finish a running cycle from the UI.


static int leftSeconds=-1;
static W rhythmFile[]=L"Rhythmus.dat";
static int savedPreset(){
 unsigned id=0;
 if(!disk(rhythmFile,&id,4,0))return -1;
 if(id==0x59475010)return 1;
 if(id==0x59475102u||id==0x59475104u)return 1;
 return id==0x59475100u||id==0x59475101u||id==0x59475103u?(int)(id-0x59475100u):-1;
}
static int remembered(){return savedPreset()>=0;}
static int remember(){
 unsigned id=0x59475100u+preset;
 return replaceLocal(L"Rhythmus.tmp",rhythmFile,&id,4);
}
static I workTime(){return 3000000;}
static I restTime(){return 600000;}
static void cycleLabel(){
 if(!cycle)return;
 I remaining=targetTime-GetTickCount64();
 int sec=remaining>0?(int)((remaining+999)/1000):0;
 if(leftSeconds==sec)return;
 leftSeconds=sec;
 W text[48];lstrcpyW(text,tr(recovery?L"Erholung  ·  ":liveState==2?L"Freizeit  ·  ":L"Lernen  ·  "));
 W *d=text+countW(text);
 d[0]='0'+sec/600;d[1]='0'+sec/60%10;d[2]=':';d[3]='0'+sec/10%6;d[4]='0'+sec%10;d[5]=0;
 SetWindowTextW(hero,tr(text));
 if(sec==60&&liveState==2)note(L"Noch eine Minute Freizeit. Bitte Spielstand speichern und Launcher schließen.");
}
static int setSession(unsigned target,int prompt){
 unsigned prev=liveState;
 if(prev==target&&(!pauseKind||pauseKind==target))return 1;
 if(!browserMask||!loadhosts())return 0;
 okweb=1;
 unsigned hostBefore=pauseKind;
 int hostsNeeded=chosen||domains[0]||hostBefore;
 // Release only after all policy keys pass identity and content checks.
 int ok=updateRules(browserMask,target);
 if(!ok&&prompt&&target<2&&prev<2){
 if(elevate(100+prev*32+target*8+browserMask,plan.sites)==0){liveState=target;ok=1;}
 }
 if(!ok)return 0;
 if(hostsNeeded&&hostBefore!=target){
 pauseKind=target;
 if(!writeNow(prompt)){
 pauseKind=hostBefore;
 if(!updateRules(browserMask,prev)&&prompt&&prev<2&&target<2){
 if(elevate(100+target*32+prev*8+browserMask,plan.sites)==0)liveState=prev;
 }
 return 0;
 }
 }
 RefreshPolicy(0);
 return 1;
}
static void toggleVideo(){
 if(cycle||!studying)return;
 busy=1;
 int ok=setSession(liveState==1?0:1,1);
 busy=0;
 mode(0);
 note(!ok?L"Änderung fehlgeschlagen. Bitte Windows-Berechtigungen prüfen.":liveState==1?L"YouTube ist im Fokus frei. Offenen Tab bei Bedarf mit Strg + F5 laden.":L"YouTube ist wieder gesperrt. Bereits geladene Videos können weiterlaufen.");
}
static int due(I now){return cycle&&now>=targetTime&&now>=nextTry;}
static void transition(){
 if(!due(GetTickCount64()))return;
 if(preset==3){
 recovery=!recovery;targetTime=GetTickCount64()+(recovery?restTime():workTime());
 leftSeconds=-1;mode(0);cycleLabel();
 note(recovery?L"Erholung. Nur Lernseiten und Lernprogramme bleiben freigegeben.":L"Lernzeit läuft wieder.");return;}
 if(breakEdit)mode(0);
 unsigned next=(resuming||liveState==2)?0:2;
 if(!next&&!resuming){resuming=1;publish();gameScan();}
 if(!setSession(next,0)){
 if(resuming)publish();
 nextTry=GetTickCount64()+10000;
 note(L"Wechsel fehlgeschlagen. Rechte und Browserregeln prüfen. Neuer Versuch in 10 Sekunden.");
 return;
 }
 resuming=0;if(next==2)releaseGames();
 targetTime=GetTickCount64()+(next==2?restTime():workTime());
 leftSeconds=-1;nextTry=0;mode(0);cycleLabel();
 note(next==2?L"Freizeit. Zum Bearbeiten Passwort eingeben und Bearbeiten wählen.":L"Lernzeit. Die Sperren sind wieder aktiv.");
}
static int writableRules(){
 if(!browserMask)return 0;
 for(int i=0;i<3;i++)if(browserMask&(1u<<i)){
 I k;
 if(RegOpenKeyExW(CU,roots[2*i],0,3,&k))return 0;
 RegCloseKey(k);
 if(RegOpenKeyExW(CU,roots[2*i+1],0,3,&k))return 0;
 RegCloseKey(k);
 }
 return 1;
}
static void beginFocus(int timed,int resume){
 if(timed){
 if(!okweb){MessageBoxW(win,L"Die hosts-Datei konnte nicht vollständig gelesen werden. Timer nicht gestartet.",L"youGotNoChance",48);return;}
 if(!canWriteHosts()){MessageBoxW(win,L"Windows verweigert den Schreibzugriff auf hosts. Prüfe Dateischutz und Berechtigungen.",L"youGotNoChance",48);return;}
 W*details=preset==3?T("No Mercy   /   50 + 10\\n\\n50 Minuten lernen, 10 Minuten Erholung. Die Fokusregeln bleiben in beiden Phasen aktiv. Wiederholt sich bis zum Passwort.","No Mercy   /   50 + 10\\n\\n50 minutes of study and 10 minutes of recovery. Focus rules stay active throughout. Repeats until stopped with the password."):
 T("Pit Stop   /   50 + 10\\n\\n50 Minuten lernen und 10 Minuten freie Nutzung. In der Pause sind auch 18+ und eigene Sperren auf dem gesamten PC aus. Wiederholt sich bis zum Passwort.","Pit Stop   /   50 + 10\\n\\n50 minutes of study and 10 minutes of free time. Breaks also release adult and custom blocks across the PC. Repeats until stopped with the password.");
 if(!resume&&MessageBoxW(win,details,L"youGotNoChance",0x124)!=6)return;
 }
 if(!studying)startStudy(timed||resume);
 if(!studying)return;
 if((timed&&!writableRules())||(!resume&&!remember())){
 if(stopBrowserRules()){browserMask=0;studying=0;mode(0);}
 note(L"Automatik nicht gestartet. Schreibrechte für Browserregeln oder App-Ordner fehlen.");
 return;
 }
 resuming=0;recovery=0;cycle=timed;targetTime=GetTickCount64()+workTime();nextTry=0;leftSeconds=-1;
 RefreshPolicy(0);gameScan();mode(0);
 if(cycle){cycleLabel();note(L"Timer aktiv. Vor jeder Lernphase Spiele speichern und schließen.");}
 else if(!held)note(L"Keine Launcher-Datei gesperrt. Gaming-Schutz prüfen. Offene Webseiten neu laden.");
 else browserStatus();
}
