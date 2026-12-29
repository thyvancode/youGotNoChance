#include "app.c"
unsigned GetDriveTypeW(W*d){return *d=='C'?3:4;}
unsigned GetFileAttributesW(W*p){return gameFile(p)?128:0xffffffffu;}
int requests=0;
int PostMessageW(I h,unsigned m,I a,I b){if(m==16)requests++;return 1;}
#define check(x) if(!(x))return (__LINE__%255)+1
I now=10,mini,foreground;
int tries,stuck,shown,savecount,failWrite;
unsigned char stored[48];
I GetTickCount64(void){return now;}
I GetForegroundWindow(void){return 123;}
unsigned GetWindowThreadProcessId(I h,unsigned *p){*p=42;return 1;}
I OpenProcess(unsigned a,int b,unsigned c){return 1;}
int released=0;int CloseHandle(I h){if(h==101)released++;return 1;}
int QueryFullProcessImageNameW(I a,unsigned b,W*c,unsigned*d){path[0]=11;return 1;}
int lstrcmpiW(W*a,W*b){for(;;){int x=*a++,y=*b++;if(x>=65&&x<=90)x+=32;if(y>=65&&y<=90)y+=32;if(x!=y||!x)return x-y;}}
int ShowWindowAsync(I a,int b){mini++;return 1;}
int EnableWindow(I h,int b){return 1;}
int SetWindowTextW(I h,W*s){return 1;}
I SetFocus(I h){return 1;}
void Sleep(unsigned n){}
I FindWindowW(W *a,W *b){return ++tries>=3&&tries<10?99:0;}
I GetLastActivePopup(I h){return 0;}
int ShowWindow(I h,int c){if(h==99)shown=c!=6&&c!=0;return 1;}
I SendMessageW(I h,unsigned m,I a,I b){return 0;}
int SetForegroundWindow(I h){foreground=h;return 1;}
int AllowSetForegroundWindow(unsigned id){return 1;}
int GetSystemMetrics(int i){return i?1080:1920;}
int GetWindowRect(I h,int *r){r[0]=10;r[1]=10;r[2]=770;r[3]=600;return 1;}
int GetWindowLongW(I h,int i){return 0x10000000;}
int IsWindowVisible(I h){return shown;}
int IsIconic(I h){return !shown;}
int SetWindowPos(I h,I after,int x,int y,int w,int height,unsigned flags){return 1;}
I SendMessageTimeoutW(I h,unsigned m,I a,I b,unsigned f,unsigned t,I *reply){
 if(stuck||m!=OPEN_WINDOW)return 0;
 *reply=activate(h);return 1;
}
static unsigned fakeFlag;
static char fakeHosts[CAP];static unsigned fakeSize;static int simulate,denyWrite;
unsigned GetLastError(void){return 80;}
unsigned GetLogicalDrives(void){return 0;}
unsigned GetEnvironmentVariableW(W*a,W*b,unsigned n){return 0;}
unsigned SetFilePointer(I a,int b,int*c,unsigned d){return 0;}
int SetEndOfFile(I a){return 1;}
int occupied=0;I CreateFileW(W *s,unsigned access,unsigned share,void*sec,unsigned type,unsigned attr,I temp){if(simulate&&(s==rhythmFile||eq(s,L"Rhythmus.tmp")))return 901;if(simulate&&s==hosts)return denyWrite&&access==0xc0000000u?-1:900;if(simulate&&s==backup)return -1;if(attr==0x00200000u)return !occupied&&access==0x80000000u&&share==0&&type==3?101:-1;return temp||sec?-1:100;}
int ReadFile(I h,void*d,unsigned n,unsigned *r,void *over){
 if(h==901&&n==4){*(unsigned*)d=fakeFlag;*r=4;return 1;}
 if(h==900){for(unsigned i=0;i<n;i++)((char*)d)[i]=fakeHosts[i];*r=n;return 1;}
 if(over||!savecount||n!=48)return 0;
 for(int i=0;i<48;i++)((unsigned char*)d)[i]=stored[i];
 *r=n;return 1;
}
int WriteFile(I h,const void*d,unsigned n,unsigned *r,void*over){
 if(h==901&&n==4){fakeFlag=*(unsigned*)d;*r=4;return 1;}
 if(h==900){for(unsigned i=0;i<n;i++)fakeHosts[i]=((char*)d)[i];*r=fakeSize=n;return 1;}
 if(over||failWrite||n!=48)return 0;
 for(int i=0;i<48;i++)stored[i]=((unsigned char*)d)[i];
 savecount++;*r=n;return 1;
}
W testchar=97;int GetWindowTextW(I h,W *s,int n){if(simulate&&h==editor&&n==LIMIT+1){lstrcpyW(s,L"orf.at");return 6;}for(int i=0;i<11;i++)s[i]=testchar;s[11]=0;return 11;}
int BCryptDeriveKeyPBKDF2(I a,void*b,unsigned c,void*d,unsigned e,I f,void*g,unsigned z,unsigned k){
 for(int i=0;i<32;i++)((unsigned char*)g)[i]=i+2+*(W*)b-97;return 0;
}
#undef MessageBoxW
int MessageBoxW(I a,W*b,W*c,unsigned d){return 0;}
static int exits;void ExitProcess(unsigned n){if(n)__builtin_trap();exits++;}
unsigned GetSystemDirectoryW(W*a,unsigned b){a[0]='T';return simulate;}
W *lstrcpyW(W*a,W*b){W*d=a;while((*d++=*b++));return a;}
unsigned GetFileSize(I a,unsigned*b){return a==900?fakeSize:0;}
#include "registrytest.h"
__attribute__((sysv_abi)) int main(){
char sample[]="# existing\r\n192.0.2.1 test.example";
length=sizeof(sample)-1;
for(unsigned i=0;i<length;i++)original[i]=sample[i];
check(parsehosts()&&prefix==length);
W *input=L"Example.org\r\nm.example.org";
for(int i=0;(domains[i]=input[i]);i++);
check(buildhosts()&&used>length);
for(unsigned i=0;i<used;i++)original[i]=out[i];
length=used;
check(parsehosts()&&prefix==sizeof(sample)-1);
check(match(original+prefix,"\r\n# LernSchloss 3 BEGIN\r\n# domain example.org\r\n127.0.0.1 example.org\r\n::1 example.org\r\n127.0.0.1 www.example.org\r\n"));
domains[0]=0;check(buildhosts()&&used==sizeof(sample)-1);
for(unsigned i=0;i<used;i++)check(out[i]==sample[i]);
original[length++]='X';check(!parsehosts());
W *bad[]={L"https://example.org",L"a-.com",L"example.org xyz",L"127.0.0.1",L"test..com",L"# test",L"*.example.org"};
for(int j=0;j<7;j++){for(int i=0;(domains[i]=bad[j][i]);i++);check(!buildhosts());}
length=sizeof(sample)-1;
for(unsigned i=0;i<length;i++)original[i]=sample[i];
check(parsehosts()&&!chosen);
toggle(39);check(chosen==255);toggle(38);check(chosen==511);
toggle(32);check(chosen==507);toggle(39);check(chosen==511);
toggle(39);check(chosen==256);toggle(38);check(!chosen);
toggle(40);check(chosen==512);toggle(39);check(chosen==767);toggle(40);check(chosen==255);
toggle(41);check(chosen==ALL_GROUPS);for(int id=42;id<=45;id++)toggle(id);toggle(49);toggle(56);toggle(71);toggle(72);check(chosen==1023);toggle(39);check(chosen==768);toggle(40);toggle(38);check(!chosen);
for(int manual=0;manual<2;manual++){
 if(manual)for(int i=0;(domains[i]=input[i]);i++);
 for(unsigned mask=0;mask<1024;mask++){
 chosen=mask;check(buildhosts());length=used;
 for(unsigned i=0;i<length;i++)original[i]=out[i];
 check(parsehosts()&&chosen==mask&&prefix==sizeof(sample)-1);
 check((domains[0]!=0)==manual);
 for(unsigned i=0;i<prefix;i++)check(original[i]==sample[i]);
 }
}
unsigned found=0;
for(unsigned i=prefix;i<length;i++){
 if(match(original+i,"127.0.0.1 instagram.com\r\n"))found|=1;
 if(match(original+i,"::1 www.tiktok.com\r\n"))found|=2;
 if(match(original+i,"127.0.0.1 m.youtube.com\r\n"))found|=4;
 if(match(original+i,"::1 clips.twitch.tv\r\n"))found|=8;
 if(match(original+i,"::1 www.pornhub.com\r\n"))found|=16;
}
for(unsigned i=prefix;i<length;i++){
 if(match(original+i,"127.0.0.1 orf.at\r\n"))found|=32;
 if(match(original+i,"::1 www.derstandard.at\r\n"))found|=64;
 if(match(original+i,"::1 edition.cnn.com\r\n"))found|=128;
 if(match(original+i,"127.0.0.1 www.cnn.com\r\n"))found|=256;
 if(match(original+i,"127.0.0.1 news.orf.at\r\n"))found|=512;
 check(!match(original+i,"127.0.0.1 google.com\r\n"));
}
check(found==1023);original[length-30]='!';check(!parsehosts());
chosen=0;domains[0]=0;check(buildhosts()&&used==sizeof(sample)-1);
length=sizeof(sample)-1;
for(unsigned j=0;j<length;j++)request.prior[j]=original[j]=sample[j];
request.bytes=length;request.mask=1023;
check(parsehosts()&&acceptChange());
check(used>length);
request.prior[0]='X';check(!acceptChange());request.prior[0]=sample[0];
request.mask=ALL_GROUPS+1;check(!acceptChange());request.mask=0;
request.lines[0]='/';check(!acceptChange());request.lines[0]=0;
check(acceptChange()&&used==length);
check(param[16]=='-'&&param[17]==0);
lstrcpyW(draft.sites,L"spengergasse.at\r\ngoogle.com");lstrcpyW(draft.apps,L"Code.exe");check(readPlan(&draft)&&nweb>10&&eq(allowed[1],L".google.com")&&permitted(L"putty.exe"));
int math=0;for(int i=0;i<nweb;i++){if(eq(allowed[i],L"geogebra.org"))math|=1;if(eq(allowed[i],L"aufgabenpool.at"))math|=2;if(eq(allowed[i],L"mathebibel.de"))math|=4;if(eq(allowed[i],L"desmos.com"))math|=8;}
check(math==15);
check(!strictSites);for(int i=0;i<nblock;i++)check(!eq(blocked[i],L"https://*")&&!eq(blocked[i],L"http://*"));
strictSites=1;check(readPlan(&plan));check(nweb>20&&napps>15);
check(!parseLines(L"",allowed,0));
check(parseLines(L"*",allowed,0)==-1);
check(parseLines(L"example.org/path",allowed,0)==-1);
check(parseLines(L"invalid",programs,1)==-1);
check(readPlan(&plan));
check(focusAllowed(L"C:\\BlueJ\\BlueJ.exe",L""));
check(focusAllowed(L"C:\\BlueJ\\jdk\\bin\\javaw.exe",L"Project"));
check(focusAllowed(L"C:\\Java\\javaw.exe",L"BlueJ: Editor"));
check(focusAllowed(L"C:\\Programs\\DBeaver\\dbeaver.exe",L""));
check(!focusAllowed(L"C:\\Java\\javaw.exe",L"Minecraft 1.21"));
check(!focusAllowed(L"C:\\Steam\\steamapps\\common\\game\\Code.exe",L""));
check(!focusAllowed(L"ApplicationFrameHost.exe",L"Minecraft Launcher"));
check(!focusAllowed(L"C:\\Games\\NotListed.exe",L""));
check(!localExe(L"C:\\Windows\\Steam.exe")&&!localExe(L"D:\\Steam.exe")&&!localExe(L"C:\\javaw.exe"));
for(unsigned i=0;i<sizeof gameNames/sizeof gameNames[0];i++)check(!focusAllowed(gameNames[i],L""));
scanRoot(L"C:\\Program Files");check(totalGames==sizeof common/sizeof common[0]);
scanRoot(L"C:\\Program Files");check(totalGames==sizeof common/sizeof common[0]);
occupied=1;openGames();check(!held);occupied=0;openGames();check(held==totalGames);
checkGame(71,L"C:\\Program Files\\Steam\\Steam.exe");check(requests==1);
checkGame(71,L"C:\\Program Files\\Steam\\Steam.exe");check(requests==1);
checkGame(72,L"C:\\BlueJ\\BlueJ.exe");check(requests==1);
int expected=held;releaseGames();check(!held&&!totalGames&&released==expected);
studying=1;browserMask=7;
W screen[18][42]={L"msedge.exe",L"chrome.exe",L"brave.exe",L"Monitorian.exe",L"obs64.exe",L"NordVPN.exe",L"spotify.exe",L"powerpnt.exe",L"excel.exe",L"winword.exe",L"onenote.exe",L"bluej.exe",L"code.exe",L"dbeaver.exe",L"VirtualBox.exe",L"wireshark.exe",L"PacketTracer.exe",L"putty.exe"};
for(int i=0;i<18;i++)check(focusAllowed(screen[i],L""));
check(focusAllowed(L"VirtualBoxVM.exe",L""));
browserMask=4;check(focusAllowed(L"brave.exe",L"")&&!focusAllowed(L"chrome.exe",L""));
browserMask=7;
check(!permitted(L"Steam.exe")&&!permitted(L"Fortnite.exe")&&!permitted(L"EpicGamesLauncher.exe"));
check(permitted(L"Chrome.exe")&&permitted(L"brave.exe")&&permitted(L"msedge.exe")&&permitted(L"WINWORD.EXE")&&permitted(L"code.exe")&&permitted(L"idea64.exe")&&permitted(L"Taskmgr.exe"));
studying=2;browserMask=0;check(!permitted(L"chrome.exe"));
studying=0;
R[2].exists=1;check(installRules()==5&&R[2].exists&&R[0].exists);check(removeRules()&&R[2].exists);R[2].exists=0;
for(refusal=0;refusal<6;refusal++){check(installRules()==(7u^(1u<<(refusal/2))));check(removeRules()&&!hasRules());}
refusal=-1;check(installRules()&&hasRules());
check(activePairs()==7);
cycle=1;targetTime=3000000;check(!due(2999999)&&due(3000000));cycle=0;
check(updateRules(7,1)&&activePairs()==7);
check(eq(R[0].s[videoSlots],L"youtube.com"));
check(includes(R[1].s[videoStart],L"paused.yougotnochance.invalid")&&includes(R[1].s[0],L"instagram"));
check(updateRules(7,2)&&activePairs()==7&&includes(R[5].s[0],L"paused.yougotnochance.invalid"));
check(updateRules(7,0)&&activePairs()==7&&includes(R[1].s[videoStart],L"youtube"));
static W allTargets[][128]={L"www.xvideos.com",L"www.pornhub.com",L"xhamster.com",L"www.xnxx.com",L"www.youporn.com",L"www.eporner.com",L"www.redtube.com",L"www.porn.com",L"www.justporn.com",L"www.ixxx.com",L"www.pornhat.com",L"www.porn300.com",L"pornone.com",L"spankbang.com",L"www.sexvid.xxx",L"www.tnaflix.com",L"www.fuq.com",L"ok.xxx",L"beeg.com",L"www.tubegalore.com",L"xgroovy.com",L"www.superporn.com",L"sxyprn.com",L"www.tube8.com",L"letsporn.com",L"zbporn.com",L"www.perfectgirls.xxx",L"www.pussyspace.com",L"www.rat.xxx",L"www.tiava.com",L"www.3movs.com",L"www.cumlouder.com",L"porndoe.com",L"xbabe.com",L"www.alohatube.com",L"www.maturetube.com",L"www.tubev.sex",L"vipwank.com",L"www.qorno.com",L"www.4tube.com",L"www.melonstube.com",L"www.megatube.xxx",L"www.bigporn.com",L"www.jennymovies.com",L"colliderporn.com",L"www.dinotube.com",L"hqporn.xxx",L"bustybus.com",L"www.lobstertube.com",L"www.pornid.xxx",L"www.grannytube.net",L"shameless.com",L"www.hotporntubes.com",L"zzztube.com",L"handjobhub.com",L"xcafe.com",L"xxxbunker.com",L"www.youjizz.com",L"iporntv.net",L"mopoga.com",L"pornplanner.com",L"mypornbible.com",L"www.badjojo.com",L"www.pornmd.com",L"awejmp.com",L"go.stripchat.com",L"imlive.com",L"www.jerkroulette.com",L"chaturbate.lat",L"www.camsoda.com",L"www.flirt4free.com",L"camhours.com",L"www.rabbitscams.sex",L"www.amateur.tv",L"jerkmate.com",L"ichatonline.com",L"www.camsfinder.com",L"xtease.com",L"royalcamslive.com",L"sweepsex.com",L"dirtyroulette.com",L"skyprivate.click",L"sexymeet.tv",L"lizalive.com",L"adultrandomchat.com",L"mirami.chat",L"www.camsoda.com",L"superips.com",L"voyeur-house.tv",L"www.gptgirlfriend.online",L"spicychat.ai",L"clk.ourdream.ai",L"sexy.ai",L"www.camsoda.ai",L"animatorhub.ai",L"www.tckcandy.com",L"www.sugarlab.ai",L"www.secrets.ai",L"igenfun.com",L"seduced.com",L"made.porn",L"www.homemadegalore.com",L"www.homepornking.com",L"lovehomeporn.com",L"www.abbywinters.com",L"www.assoass.com",L"www.analgalore.com",L"bigassporn.tv",L"www.youx.xxx",L"viewgals.com",L"pornpic.com",L"www.pichunter.com",L"www.redgifs.com",L"www.zenra.net",L"vjav.com",L"jav.guru",L"www.tubebdsm.com",L"bdsmstreak.com",L"www.clips4sale.com",L"parasited.com",L"xanimu.com",L"hentaigasm.com",L"www.fakku.net",L"porcore.com",L"vrporn.com",L"vrbangers.com",L"www.vrsmash.com",L"www.czechvr.com",L"www.sexlikereal.com",L"go.stripchat.com",L"astalavr.com",L"badoinkvr.com",L"www.wankzvr.com",L"onlyfans.com",L"onlyfans.com",L"onlyfans.com",L"www.xxxfollow.com",L"tik.porn",L"fyptt.to",L"xxxtik.com",L"www.gaymaletube.com",L"www.gayxo.com",L"www.youporn.com",L"homo.xxx",L"www.boyfriendtv.com",L"www.penispictures.com",L"www.machotube.tv",L"gay0day.com",L"myporngay.com",L"www.freeones.com",L"www.camsoda.com",L"www.babepedia.com",L"www.tubepornstars.com",L"www.girlsway.com",L"lesbify.com",L"lesbosland.com",L"landing.twistysnetwork.com",L"www.milfporn.tv",L"www.milfmovs.com",L"hotmilfsfuck.com",L"www.milfy.com",L"www.bemyhole.com",L"www.anyshemale.com",L"www.ashemaletube.com",L"www.tranny.one",L"futanari.xxx",L"transvideochat.tv",L"besttrannypornsites.com",L"porngameshub.com",L"69games.xxx",L"gamcore.com",L"www.camsoda.com",L"www.porngames.tv",L"feelex.fun",L"www.nutaku.net",L"www.gamesofdesire.com",L"landing.brazzersnetwork.com",L"natour.naughtyamerica.com",L"www.g2fame.com",L"landing.rk.com",L"www.digitalplayground.com",L"landing.mofosnetwork.com",L"fhgte.com",L"teenmegaworld.net",L"join.teamskeet.com",L"www.bang.com",L"www.dorcelclub.com",L"join.newsensations.com",L"landing.bangbrosnetwork.com",L"private.com",L"www.g2fame.com",L"hentaied.com",L"www.elegantangel.com",L"www.videosz.com",L"enter.javhd.com",L"join.pornprosnetwork.com",L"join.spizoo.com",L"join.alljapanesepass.com",L"bestpaypornsites.com",L"bangstars.com",L"www.fling.com",L"flirt.com",L"adultfriendfinder.com",L"www.findafuckbuddy.net",L"www.freelocalsex.net",L"www.highreply.com",L"flingster.com",L"arousr.com",L"www.forhertube.com",L"www.bellesa.co",L"www.frolicme.com",L"www.stasyq.com",L"www.literotica.com",L"www.eroticbeauties.net",L"eroticmv.com",L"myspicyvanilla.com",L"www.lushstories.com",L"avn.com",L"www.menshealth.com",L"www.nakednews.com",L"toppornsites.com",L"www.toppornsites.com"};
chosen=256;domains[0]=0;
legacy71=oldBlock=1;check(buildhosts());legacy71=oldBlock=0;length=used;
for(unsigned j=0;j<length;j++)original[j]=out[j];
check(parsehosts()&&chosen==256&&oldBlock==0);
check(buildhosts()&&used>length);
out[used]=0;
for(unsigned t=0;t<sizeof allTargets/sizeof allTargets[0];t++){
 W *v=allTargets[t];W *normal=includes(v,L"www.")&&v[0]=='w'&&v[1]=='w'&&v[2]=='w'&&v[3]=='.'?v+4:v;
 for(int b=1;b<=5;b+=2){
 int hit=0;
 for(unsigned j=0;j<R[b].count;j++)if(eq(R[b].s[j],normal))hit=1;
 check(hit);
 }
 char d[135];d[0]=' ';int j=0;
 for(;v[j];j++)d[j+1]=v[j];
 d[j+1]=13;d[j+2]=10;d[j+3]=0;
 int hits=0;for(unsigned k=prefix;k<used;k++)if(out[k]==' '&&match(out+k,d))hits++;
 check(hits>=2);
}
for(int b=0;b<6;b+=2){
 int flags=0;
 for(unsigned j=0;j<R[b].count;j++){
 W*value=R[b].s[j];
 if(eq(value,L"www.google.com"))flags|=1;
 if(eq(value,L"chatgpt.com"))flags|=2;
 if(eq(value,L"www.google.at"))flags|=4;
 check(!eq(value,L"google.com")&&!eq(value,L"news.google.com")&&!eq(value,L"youtube.com")&&!eq(value,L"*"));
 }
 check(flags==7);
 int checkSites=0;
 for(unsigned j=0;j<R[b].count;j++){
 W *v=R[b].s[j];
 if(eq(v,L"netacad.com"))checkSites|=1;
 if(eq(v,L"cisco.com"))checkSites|=2;
 if(eq(v,L"skillsforall.com"))checkSites|=4;
 }
 for(unsigned j=0;j<R[b+1].count;j++){
 W*v=R[b+1].s[j];
 check(!eq(v,L"*")&&!eq(v,L"example.org")&&!eq(v,L"netacad.com")&&!eq(v,L"cisco.com")&&!eq(v,L"chatgpt.com"));
 if(eq(v,L"instagram.com"))checkSites|=8;
 if(eq(v,L"netflix.com"))checkSites|=16;
 if(eq(v,L"steampowered.com"))checkSites|=32;
 if(eq(v,L"youtube.com"))checkSites|=64;
 if(eq(v,L"news.orf.at"))checkSites|=128;
 if(eq(v,L"willhaben.at"))checkSites|=256;
 if(eq(v,L"win2day.at"))checkSites|=512;
 if(eq(v,L"kkplants.com"))checkSites|=1024;
 if(eq(v,L"zalando.ch"))checkSites|=2048;
 if(eq(v,L"zalando.at"))checkSites|=4096;
 if(eq(v,L"zalando.de"))checkSites|=8192;
 if(eq(v,L"http://*"))checkSites|=16384;
 if(eq(v,L"https://*"))checkSites|=32768;
 }
 check(checkSites==65535&&R[b+1].count==nblock&&nblock>255);
}
R[3].s[0][0]='x';check(activePairs()==5);R[3].s[0][0]='i';
check(eq(R[1].s[0],L"instagram.com")&&eq(R[2].s[0],L"spengergasse.at"));
check(removeRules()&&!hasRules());
check(installRules());R[2].s[0][0]='!';check(!removeRules()&&R[2].exists);
R[2].s[0][0]='s';check(removeRules()&&!hasRules());
win=99;pw=22;confirm=23;init=1;failWrite=1;
auth();check(init&&!deadline&&!savecount);
failWrite=0;auth();check(!init&&deadline==300010&&savecount==1&&foreground==99&&shown);
for(int i=0;i<48;i++)key[i]=0;
deadline=0;init=!disk(L"schloss.bin",key,48,0);
check(!init&&key[16]==2&&key[47]==33);
for(locale=2;locale<20;locale++){for(int k=0;k<38;k++)check(phrases[locale-1][k][0]&&eq(tr(phrases[0][k]),phrases[locale-1][k]));}
locale=0;de=0;check(eq(tr(L"Freigabeliste"),L"Allowed apps & sites")&&eq(tr(names[17]),L"Entertainment"));
de=1;check(eq(tr(L"Freigabeliste"),L"Freigabeliste")&&eq(tr(names[17]),L"Unterhaltung"));de=0;
mode(0);enterStart();check(startView&&!deadline);
testchar=98;auth();check(startView&&!deadline);
testchar=97;auth();check(!startView&&deadline==300010&&savecount==1);
mode(0);enterStart();mode(0);check(!startView&&!deadline&&!canExit());
mode(0);
for(int i=0;i<100;i++){
 ShowWindow(win,6);foreground=tries=0;
 check(!shown&&reopen()==1&&shown&&foreground==99&&!deadline);
}
tries=0;stuck=1;check(reopen()==-1);stuck=0;tries=10;check(!reopen());
mode(0);passwordView(1);testchar=98;auth();check(changing==1);
testchar=97;auth();check(changing==2);
testchar=98;failWrite=1;auth();check(changing==2&&key[16]==2);
failWrite=0;auth();check(changing==0&&key[16]==3&&key[0]==42);
testchar=97;auth();check(!deadline);testchar=98;auth();check(deadline);mode(0);
check(installRules());studying=1;enterStart();check(!startView);testchar=97;auth();check(studying&&hasRules());
testchar=98;auth();check(!studying&&!hasRules()&&!deadline);
passwordView(1);auth();check(changing==2);now=changeUntil;tick();check(!changing);now=10;
studying=1;tick();check(mini==1);mini=0;studying=0;
check(sizeof(of)==152);check(sizeof(wc)==72);
check(*base(L"C:\\Spiele\\Test.exe")==84);deadline=300010;countdown();check(clocktext[1]==53);now=299010;countdown();check(clocktext[4]==49);deadline=0;now=10;
tick();check(!mini);
db.count=1;tick();check(!mini);
db.paths[0][0]=11;tick();check(mini==1);
deadline=100;tick();check(mini==1);
now=101;tick();check(mini==2);check(!deadline);
simulate=1;okweb=1;check(loadhosts());
chosen=65535;legacy71=1;check(buildhosts());legacy71=0;fakeSize=used;
for(unsigned j=0;j<used;j++)fakeHosts[j]=out[j];
check(loadhosts()&&upgrade71&&chosen==ALL_GROUPS&&writeNow(0)&&!upgrade71);
chosen=16383;legacy71=legacyShop=1;check(buildhosts());legacy71=legacyShop=0;fakeSize=used;
for(unsigned j=0;j<used;j++)fakeHosts[j]=out[j];
check(loadhosts()&&upgrade71&&chosen==(16383|196608));
chosen=ALL_GROUPS;domainView(1);check(custom&&saveweb(0));domainView(0);
check(!custom&&includes(domains,L"orf.at"));toggle(42);check(saveweb(0)&&!(chosen&1024)&&includes(domains,L"orf.at"));
toggle(42);check(saveweb(0)&&chosen==ALL_GROUPS&&includes(domains,L"orf.at"));
domainView(1);mode(0);check(!custom);
check(publicJson()>100&&match(publicState,"{\"focus\":false"));
 int saw=0;for(int z=0;publicState[z];z++)if(match(publicState+z,"zalando.ch"))saw=1;check(saw);
 unsigned listed=0,ndr=0;for(unsigned i=prefix;i<fakeSize;i++){
 if(match(fakeHosts+i,"127.0.0.1 www.ndr.de\r\n"))ndr=1;
 if(match(fakeHosts+i,"127.0.0.1 ")&&!match(fakeHosts+i+10,"www."))listed++;
}
check(ndr&&listed>=2675);
unsigned normal=fakeSize;browserMask=installRules();check(browserMask==7);studying=1;
check(setSession(1,0)&&pauseKind==1&&liveState==1&&fakeSize>normal);
check(setSession(0,0)&&!pauseKind&&!liveState&&fakeSize==normal);
check(remember()&&remembered());beginFocus(1,1);check(cycle&&targetTime==now+3000000);
for(int round=0;round<3;round++){
 now=targetTime-1;tick();check(!liveState&&cycle&&activePairs()==7);
 now++;tick();check(liveState==2&&pauseKind==2&&targetTime==now+600000&&fakeSize>normal);
 for(int k=1;k<=5;k+=2)for(int i=0;i<nblock;i++)check(eq(R[k].s[i],L"paused.yougotnochance.invalid"));
 for(unsigned i=prefix;i<fakeSize;i++)if(!i||fakeHosts[i-1]==10)check(fakeHosts[i]=='#'||fakeHosts[i]==13);
 check(!held&&!totalGames);check(publicJson()>0&&match(publicState,"{\"focus\":false,\"allow\":[],\"deny\":[],\"breakTime\":true"));
 testchar=97;auth();check(cycle&&studying&&liveState==2);
 now=targetTime-1;tick();check(liveState==2&&cycle);
 if(round==2)break;
 if(round==1){
 denyWrite=1;now++;tick();check(publicJson()>0&&match(publicState,"{\"focus\":true"));check(resuming&&cycle&&nextTry==now+10000&&liveState==2);
 denyWrite=0;now=nextTry-1;
 }
 now++;tick();check(!liveState&&!pauseKind&&targetTime==now+3000000&&fakeSize==normal&&chosen==ALL_GROUPS);
}
testchar=98;auth();check(!cycle&&!studying&&!hasRules()&&!pauseKind&&fakeSize==normal&&!remembered());
powerView();testchar=97;auth();check(!exits&&switchingOff&&!pauseKind);
powerView();check(!switchingOff&&!exits);
testchar=98;auth();check(deadline);powerView();check(!deadline&&switchingOff);
denyWrite=1;auth();check(!exits&&!pauseKind);denyWrite=0;
powerView();auth();check(poweredOff&&canExit()&&!exits&&pauseKind==2&&chosen==ALL_GROUPS&&includes(domains,L"orf.at"));
powerOn();check(!poweredOff&&!canExit()&&fakeSize==normal);
browserMask=installRules();studying=1;check(remember());beginFocus(1,1);
powerView();testchar=97;auth();check(cycle&&studying&&hasRules()&&!exits);
testchar=98;auth();check(poweredOff&&canExit()&&!exits&&pauseKind==2&&!studying&&!cycle&&!remembered()&&!hasRules());
check(publicJson()>0&&match(publicState,"{\"focus\":false,\"allow\":[],\"deny\":[],\"off\":true,\"breakTime\":true"));
I savedNow=now;now=deadline+1;tick();check(poweredOff&&!deadline&&!canExit()&&!hasRules()&&pauseKind==2);
now=savedNow;
powerOn();check(!poweredOff&&!canExit()&&permitted(L"notepad.exe")&&permitted(L"Microsoft.Notes.exe"));
strictSites=0;check(readPlan(&plan));for(preset=0;preset<=3;preset++){if(preset==2)continue;
 check(remember()&&savedPreset()==preset);browserMask=installRules();studying=1;beginFocus(preset!=0,1);
 check(!canExit()&&studying);
 for(int b=1;b<=5;b+=2)for(unsigned j=0;j<R[b].count;j++)check(!eq(R[b].s[j],L"http://*")&&!eq(R[b].s[j],L"https://*"));
 check(publicJson()>0);int tagged=0;for(int q=0;publicState[q];q++)if(match(publicState+q,"\"research\":true"))tagged=1;check(tagged);
 if(preset){
 check(targetTime-now==3000000);
 now=targetTime;tick();check((targetTime-now)==600000);
 if(preset==3){check(recovery&&!liveState&&!pauseKind&&permitted(L"brave.exe")&&!permitted(L"steam.exe"));}
 else{editRequest=1;auth();editRequest=0;check(breakEdit&&deadline&&!canExit()&&liveState==2);}
 now=targetTime;tick();check(!recovery&&!liveState&&!pauseKind&&!deadline&&!breakEdit);
 }
 auth();check(!cycle&&!studying&&!remembered());
}
return 0;}

int InvalidateRect(I h,void*r,int erase){return 1;}
