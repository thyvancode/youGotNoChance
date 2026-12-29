// Keep information out of the web card. Works for disabled buttons too.
static int hintIndex=-1;
static int hoverMode(){
 if(IsIconic(win)||GetForegroundWindow()!=win)return 0;
 int pt[2],r[4];I buttons[4]={learn,hustleBtn,cycleButton,powerButton};
 if(GetCursorPos(pt))for(int i=0;i<4;i++){
 if(GetWindowRect(buttons[i],r)&&pt[0]>=r[0]&&pt[0]<r[2]&&pt[1]>=r[1]&&pt[1]<r[3])return i+1;
 }
 I f=GetFocus();for(int i=0;i<4;i++)if(f==buttons[i])return i+1;
 return 0;
}
static W *hintText(int index){
 if(switchingOff)return T("Bestätige rechts mit deinem Passwort. Der Timer endet und alle Sperren pausieren.","Enter your password on the right to stop the timer and pause all blocks.");
 if(poweredOff)return T("Alle Apps und Websites sind frei. Mit Turn on aktivierst du deine Sperren wieder.","All apps and websites are available. Choose Turn on to restore your blocks.");
 if(index==1)return T("Lerne ohne Zeitlimit. Nur mit dem Passwort kannst du den Fokus beenden.","Study at your own pace. Enter your password when you want to end the session.");
 if(index==2)return T("Nach 50 Minuten Lernen hast du 10 Minuten Pause. Die Sperren bleiben aktiv.","Study for 50 minutes, then rest for 10. Your blocks stay active during the break.");
 if(index==3)return T("Lerne 50 Minuten, dann ist 10 Minuten lang alles frei. Der Timer startet danach neu.","Study for 50 minutes, enjoy 10 minutes of full access, then repeat.");
 if(index==4)return T("Mit Passwort beendest du den Timer und gibst alle Apps und Websites frei.","Use your password to stop the timer and allow all apps and websites.");
 if(studying){
 if(recovery)return T("No Mercy   ·   Erholung mit aktiven Lernregeln.","No Mercy   ·   Recovery with study rules still on.");
 if(liveState==2)return T("Pit Stop   ·   Freie Pause. Mit Passwort kannst du die normalen Sperren bearbeiten.","Pit Stop   ·   Free time. Enter your password to edit your normal rules.");
 if(preset==3)return strictSites?T("No Mercy   ·   Nur Freigabeliste. Danach 10 Minuten Erholung.","No Mercy   ·   Allowlist only. Then 10 minutes of recovery."):T("No Mercy   ·   Freie Recherche. Auch in der Erholung bleiben Ablenkungen gesperrt.","No Mercy   ·   Open research. Distractions stay blocked during recovery.");
 if(preset==1)return strictSites?T("Pit Stop   ·   Nur Freigabeliste. Danach 10 Minuten Freizeit.","Pit Stop   ·   Allowlist only. Next up, 10 minutes off."):T("Pit Stop   ·   Freie Recherche. Danach 10 Minuten Freizeit.","Pit Stop   ·   Open research. Next up, 10 minutes off.");
 return strictSites?T("Lock In   ·   Nur Freigabeliste. Zum Beenden rechts das Passwort eingeben.","Lock In   ·   Allowlist only. Enter your password on the right to finish."):T("Lock In   ·   Freie Recherche. Bekannte Ablenkungen bleiben gesperrt.","Lock In   ·   Open research. Known distractions remain blocked.");
 }
 return T("Wie möchtest du lernen? Halte den Mauszeiger über eine Option für Details.","Choose a study mode. Hover over an option to see how it works.");
}
static void updateHint(int index){
 if(hintIndex==index)return;
 hintIndex=index;SetWindowTextW(heroHint,hintText(index));
}
