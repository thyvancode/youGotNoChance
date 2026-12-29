static I researchButton;
static unsigned stagedStrict;
static void researchCaption(){
 SetWindowTextW(researchButton,stagedStrict?T("Nur Freigabeliste   •   Ändern","Allowlist only   •   Change"):T("Freie Recherche   •   Ändern","Open research   •   Change"));
}
static void studyControls(){
 collect=0;
 learn=ui(L"BUTTON",L"Lock In",0x1000b,391,34,137,51,50);
 hustleBtn=ui(L"BUTTON",L"No Mercy",0x1000b,538,34,137,51,62);
 cycleButton=ui(L"BUTTON",L"Pit Stop",0x1000b,685,34,137,51,58);
 powerButton=ui(L"BUTTON",L"Turn off",0x1000b,832,34,137,51,59);
 manage=ui(L"BUTTON",L"Freigabeliste",0x1000b,761,457,209,35,51);
 change=ui(L"BUTTON",L"Passwort ändern",0x1000b,761,497,209,35,52);
 langBtn=ui(L"BUTTON",L"",0x1000b,761,537,112,36,63);
 themeBtn=ui(L"BUTTON",L"",0x1000b,878,537,92,36,74);
 siteLabel=textat(L"Erlaubte Lernseiten",41,163,359,32,section);
 appLabel=textat(L"Lernprogramme",460,163,242,32,section);
 siteHint=textat(L"Eine zusätzliche Domain je Zeile",41,199,354,24,small);
 appHint=textat(L"Zusätzlich zu den Standard-Apps",460,199,245,24,small);
 siteBox=ui(L"EDIT",L"",0x2110c4,41,237,360,219,60);
 appBox=ui(L"EDIT",L"",0x2110c4,460,237,244,264,66);
 SendMessageW(siteBox,197,FMAX-1,0);SendMessageW(appBox,197,FMAX-1,0);
 researchButton=button(L"",41,465,360,67);
 commitPlan=button(L"Liste speichern",41,526,200,53);
 cancelPlan=button(L"Zurück",253,526,148,54);
}
static void panel(int on){
 config=on;int area[]={553,241,613,302};InvalidateRect(win,area,1);ShowWindow(researchButton,on);if(on){stagedStrict=strictSites;researchCaption();}
 for(int i=0;i<rc;i++)ShowWindow(regular[i],!on);
 domainView(0);
 I elements[]={siteLabel,appLabel,siteHint,appHint,siteBox,appBox,commitPlan,cancelPlan};
 for(int i=0;i<8;i++)ShowWindow(elements[i],on);
 if(on){
 SetWindowTextW(siteBox,plan.sites);SetWindowTextW(appBox,plan.apps);
 note(L"Pro Zeile eine EXE oder Domain. Die festen Freigaben stehen in der Anleitung.");
 SetFocus(siteBox);
 }else refresh();
 EnableWindow(hustleBtn,!on&&!init&&!changing&&!studying&&!poweredOff);
 EnableWindow(cycleButton,!on&&!init&&!changing&&!studying);
 EnableWindow(learn,!on&&!init&&!changing);EnableWindow(change,!on&&!init&&!studying);
}
static int replaceLocal(W*tmp,W*dest,void*data,unsigned size){
 I f=CreateFileW(tmp,0x40000000u,0,0,1,128,0);if(f==-1)return 0;
 unsigned written=0;int ok=WriteFile(f,data,size,&written,0)&&written==size&&FlushFileBuffers(f);
 CloseHandle(f);
 if(ok&&MoveFileExW(tmp,dest,9))return 1;
 DeleteFileW(tmp);return 0;
}
static void savePlan(){
 GetWindowTextW(siteBox,draft.sites,FMAX);GetWindowTextW(appBox,draft.apps,FMAX);
 if(!readPlan(&draft)){readPlan(&plan);note(L"Bitte 1–100 Domains und bis zu 100 EXE-Namen eintragen. Keine URLs, Pfade oder Platzhalter.");return;}
 if(!replaceLocal(L"Fokus.tmp",L"Fokus.dat",&draft,sizeof draft)){readPlan(&plan);note(L"Liste konnte nicht gespeichert werden. Ordner prüfen.");return;}
 for(unsigned i=0;i<sizeof plan;i++)((char*)&plan)[i]=((char*)&draft)[i];
 if(stagedStrict!=strictSites&&!replaceLocal(L"Policy.tmp",L"Policy.dat",&stagedStrict,4)){
 note(T("Liste gespeichert. Recherche-Einstellung konnte nicht gespeichert werden.","List saved. Could not save the research setting."));return;}
 strictSites=stagedStrict;readPlan(&plan);
 panel(0);note(L"Freigabeliste gespeichert. Mit einem Lernmodus aktivieren.");
}
static void newPassword(){
 unsigned char fresh[48]={0};
 int n=GetWindowTextW(pw,pass,130),m=GetWindowTextW(confirm,again,130);
 int ok=n>=10&&n<=128&&n==m;
 for(int i=0;i<n;i++)if(pass[i]!=again[i])ok=0;
 SetWindowTextW(pw,L"");SetWindowTextW(confirm,L"");
 if(ok)ok=!BCryptGenRandom(0,fresh,16,2)&&!BCryptDeriveKeyPBKDF2(alg,pass,n*2,fresh,16,600000,fresh+16,32,0);
 for(int i=0;i<130;i++)((volatile W*)pass)[i]=((volatile W*)again)[i]=0;
 if(!ok){note(L"Bitte zwei gleiche Passwörter mit 10 bis 128 Zeichen eingeben.");return;}
 if(!replaceLocal(L"schloss.neu",L"schloss.bin",fresh,48)){note(L"Speichern fehlgeschlagen. Das bisherige Passwort bleibt gültig.");return;}
 for(int j=0;j<48;j++)key[j]=fresh[j];
 changing=0;mode(0);note(L"Passwort geändert. Du kannst dich jetzt mit dem neuen Passwort anmelden.");
}
static I changeUntil;
static void passwordView(int step){
 changeUntil=GetTickCount64()+120000;
 changing=step;mode(0);
 if(!step)return;
 SetWindowTextW(change,tr(L"Abbrechen"));
 SetWindowTextW(headline,tr(step==1?L"Identität bestätigen":L"Neues Passwort"));
 SetWindowTextW(subhead,tr(step==1?L"Gib dein bisheriges Passwort ein.":L"10 bis 128 Zeichen, zweimal eingeben."));
 SetWindowTextW(unlock,tr(step==1?L"Weiter":L"Passwort speichern"));
 ShowWindow(repeat,step==2);ShowWindow(confirm,step==2);
 note(L"Das bisherige Passwort bleibt bis zum erfolgreichen Speichern gültig.");
}
static void startStudy(int timed){
 if(!timed&&MessageBoxW(win,strictSites?
 T("Nur freigegebene Seiten und Lernprogramme. Spiele speichern und schließen. Beenden mit Passwort.","Only approved sites and study apps. Save and close games. Password required to stop."):
 T("Freie Recherche mit gesperrten Ablenkungen. Unbekannte Seiten sind erreichbar. Spiele speichern und schließen. Beenden mit Passwort.","Open research with known distractions blocked. Unknown sites can load. Save and close games. Password required to stop."),L"Lock In",0x124)!=6)return;
 browserMask=installRules();
 if(rightsNeeded&&MessageBoxW(win,L"Windows hat das Setzen von Browserregeln verweigert. Für dieses Konto mit Windows-Bestätigung erneut versuchen? Bei einem anderen Administratorkonto wird abgebrochen.",L"youGotNoChance",0x124)==6){
 unsigned result=elevate(1,plan.sites);
 if(result>=32&&result<=39)browserMask|=result-32;
 }
 browserMask&=activePairs();
 if(!(browserMask&4)){
 if(hasRules()&&!stopBrowserRules())MessageBoxW(win,L"Restliche Regeln konnten nicht entfernt werden. Bitte Windows neu starten.",L"youGotNoChance",48);
 MessageBoxW(win,L"Brave-Regeln fehlen. Fokus nicht gestartet. Prüfe brave://policy auf bestehende URL-Listen und die Windows-Berechtigungen.",L"youGotNoChance",48);
 return;
 }
 if(browserMask!=7){
 browserStatus();
 lstrcpyW(browserNote+bytes(browserNote)/2-1,tr(L"\n\nBrowser ohne eigene Regeln würden minimiert. Mit den verfügbaren Browsern fortfahren?"));
 if(MessageBoxW(win,browserNote,L"Fokus eingeschränkt",0x124)!=6){
 if(!stopBrowserRules())note(L"Regeln konnten nicht vollständig entfernt werden. Bitte Windows neu starten.");
 browserMask=0;return;
 }
 }
 studying=1;mode(0);browserStatus();
}
