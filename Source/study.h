#define CU ((I)-2147483647)
#define LM ((I)-2147483646)
#include "leisure.h"
#define FMAX 4096
typedef struct {W sites[FMAX],apps[FMAX];} Plan;
static Plan plan={
 L"spengergasse.at\r\nmoodle.org\r\nmoodle.com\r\nwebuntis.com\r\n"
 L"teams.microsoft.com\r\nteams.cloud.microsoft\r\noutlook.office.com\r\nmicrosoft365.com\r\n"
 L"office.com\r\noffice365.com\r\nofficeapps.live.com\r\nsharepoint.com\r\n"
 L"login.microsoftonline.com\r\nlogin.live.com\r\nm365.cloud.microsoft\r\n"
 L"chatgpt.com\r\nauth.openai.com\r\naccounts.google.com\r\nw3schools.com\r\n"
 L"developer.mozilla.org\r\ngithub.com\r\ngithubusercontent.com\r\nlocalhost\r\n127.0.0.1",
 L"BlueJ.exe\r\ndbeaver.exe\r\nWINWORD.EXE\r\nEXCEL.EXE\r\nPOWERPNT.EXE\r\nONENOTE.EXE\r\nOUTLOOK.EXE\r\n"
 L"olk.exe\r\nMSACCESS.EXE\r\nTeams.exe\r\nms-teams.exe\r\nCode.exe\r\ndevenv.exe\r\n"
 L"idea64.exe\r\nidea.exe\r\nAcroRd32.exe\r\nAcrobat.exe\r\nSumatraPDF.exe\r\n"
 L"FoxitPDFReader.exe\r\nCalculatorApp.exe\r\nCalculator.exe\r\ncalc.exe"
};
static Plan draft;
static unsigned liveState;
static W allowed[256][254],programs[100][254];
static int videoSlots,nweb,napps,studying,config,changing;
static I learn,manage,change,siteBox,appBox,siteLabel,appLabel,siteHint,appHint,commitPlan,cancelPlan;
static int eq(W*a,W*b){return !lstrcmpiW(a,b);}
static int parseLines(W*s,W rows[][254],int apps){
 int count=0,i=0;
 while(i<FMAX&&s[i]){
 while(i<FMAX&&s[i]&&s[i]<=32)i++;
 if(i>=FMAX)return -1;
 if(!s[i])break;
 if(count>=100)return -1;
 int n=0;char d[254];
 while(i<FMAX&&s[i]&&s[i]!=13&&s[i]!=10){
 W c=s[i++];if(n>=253||c<32||c>126||c=='/'||c==92||c=='*'||c==':')return -1;
 if(c>='A'&&c<='Z')c+=32;
 rows[count][n]=c;d[n++]=c;
 }
 if(i>=FMAX)return -1;
 while(n&&d[n-1]==' ')n--;
 rows[count][n]=d[n]=0;
 if(apps){if(n<5||!eq(rows[count]+n-4,L".exe"))return -1;}
 else if(!eq(rows[count],L"localhost")&&!eq(rows[count],L"127.0.0.1")&&!domain(d))return -1;
 count++;
 }
 return count;
}
// Built-ins apply even to a plan imported from an earlier version.
static W studyHosts[][64]={
 L".google.com",L".google.at",L".google.de",L".google.ch",
 L"www.google.com",L"www.google.at",L"www.google.de",L"www.google.ch",
 L"consent.google.com",L"accounts.google.com",L"chatgpt.com",L"chat.openai.com",
 L"auth.openai.com",L"auth0.openai.com",L"oaistatic.com",L"oaiusercontent.com",
 L"netacad.com",L"cisco.com",L"skillsforall.com",L"challenges.cloudflare.com",L"accounts.spotify.com",L"nordaccount.com",
 L"geogebra.org",L"geogebra.com",L"desmos.com",L"serlo.org",L"mathebibel.de",
 L"khanacademy.org",L"kastatic.org",L"kasandbox.org",L"mathe-online.at",L"mathago.at",
 L"aufgabenpool.at",L"matura.gv.at",L"bmb.gv.at",L"mathecheck.at",L"mathe-lexikon.at",
 L"wolframalpha.com",L"mathworld.wolfram.com",L"symbolab.com",L"mathway.com",L"mathsisfun.com",
 L"studyflix.de",L"simpleclub.com",L"lernhelfer.de",L"bettermarks.com",L"mathespass.at",
 L"matheaufgaben.de",L"mathepower.com",L"matheguru.com",L"matheplanet.com",L"mathelounge.de",
 L"mathefragen.de",L"math.stackexchange.com",L"mathoverflow.net",L"matheaufgaben.net",
 L"integralrechner.de",L"ableitungsrechner.net",L"rechneronline.de",L"arndt-bruenner.de",
 L"brilliant.org",L"mathetrainer.com",L"web.dev",L"developer.chrome.com",L"css-tricks.com",L"w3.org",L"whatwg.org",
 L"caniuse.com",L"freecodecamp.org",L"javascript.info",L"developer.android.com",L"flutter.dev",
 L"cloudflare.com",L"wireshark.org",L"rfc-editor.org",L"ietf.org",L"networklessons.com",
 L"subnettingpractice.com",L"packetlife.net",L"learningnetwork.cisco.com",
 L"visualgo.net",L"graphonline.ru",L"cs.stackexchange.com",L"cstheory.stackexchange.com",
 L"cp-algorithms.com",L"ocw.mit.edu",L"geeksforgeeks.org",L"stackoverflow.com",L"wikipedia.org",
 L"tuwien.at",L"univie.ac.at",L"jflap.org",L"automata.cs.ru.nl",L"developer.mozilla.org",L"w3schools.com"
};
static W desktopApps[][48]={
 L"notepad.exe",L"Microsoft.Notes.exe",L"StikyNot.exe",L"Notepad++.exe",L"Monitorian.exe",L"obs64.exe",L"obs32.exe",L"obs.exe",L"NordVPN.exe",L"NordVPNApp.exe",
 L"Spotify.exe",L"POWERPNT.EXE",L"EXCEL.EXE",L"WINWORD.EXE",L"ONENOTE.EXE",L"onenoteim.exe",
 L"BlueJ.exe",L"BlueJ64.exe",L"Code.exe",L"dbeaver.exe",L"dbeaver-ce.exe",
 L"VirtualBox.exe",L"VirtualBoxVM.exe",L"VBoxManage.exe",L"VBoxHeadless.exe",
 L"Wireshark.exe",L"PacketTracer.exe",L"PacketTracer8.exe",L"PacketTracer9.exe",
 L"PacketTracer7.exe",L"Cisco Packet Tracer.exe",L"putty.exe"
};
static unsigned browserMask;
static int browserID(W*f){
 if(eq(f,L"chrome.exe"))return 1;
 if(eq(f,L"msedge.exe"))return 2;
 if(eq(f,L"brave.exe"))return 4;
 return 0;
}
static int readPlan(Plan*p){
 nweb=parseLines(p->sites,allowed,0);napps=parseLines(p->apps,programs,1);
 if(nweb<1||napps<0||!prepareFilters())return 0;
 for(int j=0;j<nweb;j++){
 W*r=allowed[j];
 if(eq(r,L"google.com")||eq(r,L"google.at")||eq(r,L"google.de")||eq(r,L"google.ch")){
 int k=0;while(r[k])k++;for(;k>=0;k--)r[k+1]=r[k];r[0]='.';
 }
 }
 for(unsigned i=0;i<sizeof studyHosts/sizeof studyHosts[0];i++){
 int found=0;
 for(int j=0;j<nweb;j++)if(eq(allowed[j],studyHosts[i]))found=1;
 if(!found){if(nweb>=256)return 0;lstrcpyW(allowed[nweb++],studyHosts[i]);}
 }
 videoSlots=nweb;
 for(int i=videoStart;i<videoEnd;i++){
 if(nweb>=256)return 0;
 lstrcpyW(allowed[nweb++],L"video-disabled.yougotnochance.invalid");
 }
 return 1;
}
static W core[][40]={L"explorer.exe",L"ShellExperienceHost.exe",L"StartMenuExperienceHost.exe",L"SearchHost.exe",L"SystemSettings.exe",L"Taskmgr.exe",L"SecurityHealthSystray.exe",L"SecHealthUI.exe",L"LockApp.exe",L"consent.exe",L"TextInputHost.exe",L"WindowsSecurity.exe",L"CredentialUIBroker.exe",L"Narrator.exe",L"Magnify.exe",L"osk.exe",L"ApplicationFrameHost.exe",L"RuntimeBroker.exe",L"WindowsShellExperienceHost.exe",L"LogonUI.exe",L"winlogon.exe",L"ctfmon.exe"};
static int permitted(W*file){
 for(unsigned i=0;i<sizeof core/sizeof core[0];i++)if(eq(core[i],file))return 1;
 int browser=browserID(file);
 if(browser)return !studying||(browserMask&browser)!=0;
 for(unsigned i=0;i<sizeof desktopApps/sizeof desktopApps[0];i++)if(eq(file,desktopApps[i]))return 1;
 for(int i=0;i<napps;i++)if(eq(file,programs[i]))return 1;
 return 0;
}
static W roots[6][100]={
 L"Software\\Policies\\Google\\Chrome\\URLAllowlist",L"Software\\Policies\\Google\\Chrome\\URLBlocklist",
 L"Software\\Policies\\Microsoft\\Edge\\URLAllowlist",L"Software\\Policies\\Microsoft\\Edge\\URLBlocklist",
 L"Software\\Policies\\BraveSoftware\\Brave\\URLAllowlist",L"Software\\Policies\\BraveSoftware\\Brave\\URLBlocklist"};
static void number(int n,W*s){
 int i=0;if(n>=100)s[i++]='0'+n/100;if(n>=10)s[i++]='0'+n/10%10;s[i++]='0'+n%10;s[i]=0;
}
static unsigned bytes(W*s){unsigned i=0;while(s[i])i++;return (i+1)*2;}
static W *blockValue(unsigned i,unsigned state){
 return state==2||(state==1&&(int)i>=videoStart&&(int)i<videoEnd)?L"paused.yougotnochance.invalid":blocked[i];
}
static W *policyValue(int key,int i,unsigned state){
 if(key&1)return blockValue(i,state);
 if(state==1&&i>=videoSlots)return blocked[videoStart+i-videoSlots];
 return allowed[i];
}
static W marker[]=L"yougotnochance.session";
static int owner(I key,unsigned *total){
 unsigned type=0,size=4,value=0;
 if(RegQueryValueExW(key,marker,0,&type,&value,&size)||type!=4||size!=4||value<0x59470001u||value>0x59470384u)return 0;
 *total=value&65535;return 1;
}
static int hasRules(){
 for(int i=0;i<6;i++){
 I k;unsigned n;
 if(!RegOpenKeyExW(CU,roots[i],0,1,&k)){
 int mine=owner(k,&n);RegCloseKey(k);if(mine)return 1;
 }
 }
 return 0;
}
// Only our own unchanged volatile keys may be removed.
static int removeRange(int first,int last){
 int ok=1;
 for(int i=last;i>=first;i--){
 I k;unsigned num=0,sub=0,values=0;
 int r=RegOpenKeyExW(CU,roots[i],0,0x20019,&k);
 if(r==2)continue;
 if(r){ok=0;continue;}
 if(!owner(k,&num)){RegCloseKey(k);continue;}
 int valid=!RegQueryInfoKeyW(k,0,0,0,&sub,0,0,&values,0,0,0,0)&&!sub&&values<=num+1;
 if(num!=(unsigned)((i&1)?nblock:nweb))valid=0;
 for(unsigned j=0;valid&&j+1<values;j++){
 W name[5],buf[254];unsigned size=sizeof buf,type=0;number(j+1,name);
 W*expected=policyValue(i,j,liveState);
 if(RegQueryValueExW(k,name,0,&type,buf,&size)||type!=1||size!=bytes(expected)||buf[size/2-1]||!eq(buf,expected))valid=0;
 }
 RegCloseKey(k);
 if(!valid||RegDeleteKeyW(CU,roots[i]))ok=0;
 }
 return ok;
}
static int removeRules(){return removeRange(0,5);}
static int rightsNeeded;
static int installPair(int start){
 for(int i=start;i<start+2;i++)for(int x=0;x<2;x++){
 I k;int r=RegOpenKeyExW(x?CU:LM,roots[i],0,1,&k);
 if(!r)RegCloseKey(k);
 if(r!=2)return 0;
 }
 for(int i=start;i<start+2;i++){
 I k;unsigned created=0;
 int err=RegCreateKeyExW(CU,roots[i],0,0,1,3,0,&k,&created);
 if(err){if(err==5)rightsNeeded=1;goto rollback;}
 if(created!=1){RegCloseKey(k);goto rollback;}
 int num=(i&1)?nblock:nweb;
 unsigned id=0x59470000u+num;
 if(RegSetValueExW(k,marker,0,4,&id,4)){RegCloseKey(k);RegDeleteKeyW(CU,roots[i]);goto rollback;}
 for(int j=0;j<num;j++){
 W name[5];number(j+1,name);W*v=policyValue(i,j,liveState);
 if(RegSetValueExW(k,name,0,1,v,bytes(v))){RegCloseKey(k);goto rollback;}
 }
 RegCloseKey(k);
 }
 return 1;
 rollback:removeRange(start,start+1);return 0;
}

static unsigned installRules(){
 rightsNeeded=0;unsigned mask=0;
 for(int i=0;i<3;i++)if(installPair(2*i))mask|=1u<<i;
 return mask;
}
static W browserNote[600];
static void browserStatus(){
 lstrcpyW(browserNote,tr(L"Regeln gesetzt für"));
 if(browserMask&4)lstrcpyW(browserNote+bytes(browserNote)/2-1,tr(L"  Brave"));
 if(browserMask&1)lstrcpyW(browserNote+bytes(browserNote)/2-1,tr(L"  Chrome"));
 if(browserMask&2)lstrcpyW(browserNote+bytes(browserNote)/2-1,tr(L"  Edge"));
 lstrcpyW(browserNote+bytes(browserNote)/2-1,tr(L". Offene Tabs bei Bedarf neu laden."));
 note(browserNote);
}

static int updateRules(unsigned mask,unsigned next){
 if(next>2||mask>7||!mask)return 0;
 I keys[6]={0};int open[6]={0},wrote[6]={0},ok=0;
 for(int i=0;i<6;i++)if(mask&(1u<<(i/2))){
 unsigned n=0;
 if(RegOpenKeyExW(CU,roots[i],0,3,&keys[i]))goto finish;
 open[i]=1;
 if(!owner(keys[i],&n)||n!=(unsigned)((i&1)?nblock:nweb))goto finish;
 for(int j=0;j<((i&1)?nblock:nweb);j++){
 W name[5],buf[254];unsigned size=sizeof buf,type=0;number(j+1,name);
 W *v=policyValue(i,j,liveState);
 if(RegQueryValueExW(keys[i],name,0,&type,buf,&size)||type!=1||size!=bytes(v)||buf[size/2-1]||!eq(buf,v))goto finish;
 }
 }
 for(int i=0;i<6;i++)if(open[i])for(int j=0;j<((i&1)?nblock:nweb);j++){
 W*v=policyValue(i,j,next);
 if(v==policyValue(i,j,liveState))continue;
 W name[5];number(j+1,name);
 if(RegSetValueExW(keys[i],name,0,1,v,bytes(v)))goto finish;
 wrote[i]=j+1;
 }
 ok=1;liveState=next;
 finish:
 for(int i=0;i<6;i++)if(open[i]){
 if(!ok)for(int j=0;j<wrote[i];j++){
 W name[5];number(j+1,name);W*v=policyValue(i,j,liveState);
 if(v!=policyValue(i,j,next))RegSetValueExW(keys[i],name,0,1,v,bytes(v));
 }
 RegCloseKey(keys[i]);
 }
 return ok;
}
static int ruleHelper(void){
 strictSites=request.strict==1;
 unsigned char sid[68];
 if(!userSID(sid)||request.lines[FMAX-1])return 9;
 for(int i=0;i<68;i++)if(sid[i]!=request.sid[i])return 9;
 for(int i=0;i<FMAX;i++)draft.sites[i]=request.lines[i];
 if(!readPlan(&draft))return 9;
 if(request.action>=100&&request.action<=199){
 unsigned x=request.action-100;liveState=x/32;
 return liveState<=1&&((x/8)%4)<=1&&updateRules(x%8,(x/8)%4)?0:9;
 }
 if(request.action==1)return 32+installRules();
 if(request.action==2)return removeRules()?0:9;
 return 9;
}
static int stopBrowserRules(void){
 if(!hasRules())return 1;
 if(removeRules()&&!hasRules())return 1;
 if(hasRules()&&MessageBoxW(win,L"Zum Entfernen der temporären Browserregeln braucht die App eine Windows-Bestätigung für dasselbe Konto. Fortfahren?",L"youGotNoChance",0x124)==6){
 elevate(2,plan.sites);
 }
 return !hasRules();
}
static unsigned activePairs();
static void showWebStatus(){
 unsigned saved=browserMask;browserMask=activePairs();browserStatus();browserMask=saved;
 if(liveState==2){MessageBoxW(win,L"Pause aktiv. Die Website-Sperren sind vorübergehend aus.",L"Freizeit",64);return;}
 lstrcpyW(browserNote+bytes(browserNote)/2-1,strictSites?
 T("\n\nNur Freigabeliste. Teste NetAcad und GeoGebra. Andere Seiten wie example.org sollten gesperrt sein.","\n\nAllowlist only. Try NetAcad and GeoGebra. Other sites such as example.org should be blocked."):
 T("\n\nFreie Recherche. Neue Lernseiten sind erlaubt. Teste auch Zalando und Instagram. Beide sollten gesperrt sein.","\n\nOpen research. New study sites are allowed. Also try Zalando and Instagram. Both should be blocked."));
 lstrcpyW(browserNote+bytes(browserNote)/2-1,L"\n\nbrave://policy   •   chrome://policy   •   edge://policy");
 MessageBoxW(win,browserNote,L"youGotNoChance  /  Browser",64);
}
static unsigned activePairs(){
 unsigned mask=0;
 for(int i=0;i<3;i++){
 int pair=1;
 for(int j=2*i;j<2*i+2;j++){
 I k;unsigned n=0;
 if(RegOpenKeyExW(CU,roots[j],0,1,&k)){pair=0;break;}
 if(!owner(k,&n)||n!=(unsigned)((j&1)?nblock:nweb))pair=0;
 for(unsigned v=0;pair&&v<n;v++){
 W keyName[5],value[254];unsigned size=sizeof value,type=0;number(v+1,keyName);
 W*expected=policyValue(j,v,liveState);
 if(RegQueryValueExW(k,keyName,0,&type,value,&size)||type!=1||size!=bytes(expected)||value[size/2-1]||!eq(value,expected))pair=0;
 }
 RegCloseKey(k);
 }
 if(pair)mask|=1u<<i;
 }
 return mask;
}
