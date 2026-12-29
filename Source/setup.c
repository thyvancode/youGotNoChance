typedef long long I;
typedef unsigned short W;
#include "api.h"
extern I FindResourceW(I,I,I),LoadResource(I,I);
extern unsigned SizeofResource(I,I);
extern void*LockResource(I);
extern int CreateDirectoryW(W*,void*);
extern int CoInitializeEx(void*,unsigned),CoCreateInstance(void*,I,unsigned,void*,void**);
extern int SHGetFolderPathW(I,int,I,unsigned,W*);
extern int RegDeleteValueW(I,W*);
#define HKCU ((I)-2147483647)
static W dir[520],location[600],desktop[520],runCmd[640],target[520],tmp[520];
static int de,dark;
#define T(d,e) (de?L##d:L##e)
#include "wizard.h"
static int ask(W*s,unsigned style){return MessageBoxW(0,s,L"youGotNoChance",style);}
static void fail(W*s){ask(s,16);ExitProcess(1);}
static int len(W*s){int i=0;while(s[i])i++;return i;}
static W* join(W*d,W*base,W*end){lstrcpyW(d,base);lstrcpyW(d+len(base),end);return d;}
static W runKey[]=L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
static W hostsKeys[][140]={
 L"Software\\Google\\Chrome\\NativeMessagingHosts\\app.yougotnochance.study",
 L"Software\\Microsoft\\Edge\\NativeMessagingHosts\\app.yougotnochance.study",
 L"Software\\BraveSoftware\\Brave-Browser\\NativeMessagingHosts\\app.yougotnochance.study"};
static int setting(W*k,W*name,W*val,int remove){
 I h;unsigned c;
 if(remove){
 if(RegOpenKeyExW(HKCU,k,0,3,&h))return 1;
 unsigned type=0,size=sizeof tmp;
 if(!RegQueryValueExW(h,name,0,&type,tmp,&size)&&type==1&&size==2*(len(val)+1)&&!lstrcmpiW(tmp,val))RegDeleteValueW(h,name);
 RegCloseKey(h);return 1;
 }
 if(RegCreateKeyExW(HKCU,k,0,0,0,3,0,&h,&c))return 0;
 int ok=!RegSetValueExW(h,name,0,1,val,2*(len(val)+1));
 RegCloseKey(h);return ok;
}
typedef struct {I(**v)();} Object;
static int shortcut(){
 static unsigned cls[]={0x21401,0,0xc0,0x46000000};
 static unsigned iid[]={0x214f9,0,0xc0,0x46000000};
 static unsigned persist[]={0x10b,0,0xc0,0x46000000};
 Object *lnk=0,*pf=0;
 if(CoInitializeEx(0,2)<0||CoCreateInstance(cls,0,1,iid,(void**)&lnk)<0)return 0;
 if((int)lnk->v[20](lnk,target)<0||(int)lnk->v[9](lnk,dir)<0||(int)lnk->v[17](lnk,target,0)<0||(int)lnk->v[0](lnk,persist,&pf)<0)return 0;
 return (int)pf->v[6](pf,desktop,1)>=0;
}
static W files[][50]={L"yougotnochance.exe",L"StudyLink.exe",L"host.json",L"Browser\\manifest.json",L"Browser\\filter.js",L"Browser\\worker.js",L"Guide.txt",L"Browser\\lists.js",L"Browser\\focus16.png",L"Browser\\focus32.png",L"Browser\\focus48.png",L"Browser\\focus128.png"};
static int extract(int i){
 I res=FindResourceW(0,101+i,10);if(!res)return 0;
 unsigned size=SizeofResource(0,res),written=0;
 void *p=LockResource(LoadResource(0,res));if(!p||!size)return 0;
 I f=CreateFileW(L"Install.tmp",0x40000000u,0,0,1,128,0);if(f==-1)return 0;
 int ok=WriteFile(f,p,size,&written,0)&&written==size&&FlushFileBuffers(f);
 CloseHandle(f);
 if(ok&&MoveFileExW(L"Install.tmp",files[i],9))return 1;
 DeleteFileW(L"Install.tmp");return 0;
}
void start(){
 SetProcessDPIAware();
 if(SHGetFolderPathW(0,28,0,0,dir)||SHGetFolderPathW(0,16,0,0,desktop))fail(L"Windows folders unavailable.");
 lstrcpyW(dir+len(dir),L"\\yougotnochance");
 int endDir=len(desktop);
 lstrcpyW(desktop+endDir,L"\\youGotNoChance 7.lnk");
 if(GetFileAttributesW(desktop)==0xffffffffu)lstrcpyW(desktop+endDir,L"\\youGotNoChance.lnk");
 join(target,dir,L"\\yougotnochance.exe");join(location,dir,L"\\host.json");
 join(runCmd,L"\"",dir);lstrcpyW(runCmd+len(runCmd),L"\\StudyLink.exe\" /resume");
 int remove=0;
 if(GetFileAttributesW(target)!=0xffffffffu){
 int r=ask(T("Ja = aktualisieren. Nein = deinstallieren. Abbrechen = nichts ändern.","Yes to update, No to uninstall, Cancel to leave unchanged."),0x123);
 if(r==2)ExitProcess(0);
 remove=r==7;}
 if(FindWindowW(L"LernSchloss31",0))fail(T("Zuerst Turn off und mit X schließen.","Use Turn off and close the app with X first."));
 if(remove){
 if(ask(T("Hast du Turn off verwendet? Dateien der App entfernen? Eigene Einstellungen bleiben erhalten.","Did you use Turn off? Remove application files? Personal settings will be kept."),0x124)!=6)ExitProcess(0);
 if(!SetCurrentDirectoryW(dir)||GetFileAttributesW(L"Rhythmus.dat")!=0xffffffffu)fail(L"Stop focus first.");
 setting(runKey,L"yougotnochance",runCmd,1);
 for(int j=0;j<3;j++)setting(hostsKeys[j],L"",location,1);
 DeleteFileW(desktop);
 int locked=0;for(int i=0;i<12;i++)if(!DeleteFileW(files[i])&&GetLastError()!=2)locked=1;
 ask(locked?T("Dateien in Verwendung. Browser schließen und Ordner prüfen.","Files in use. Close browsers and check the folder."):T("Entfernt. Browser-Zusatz im Browser entfernen.","Removed. Remove the optional extension in your browser."),64);ExitProcess(0);}
 if(GetFileAttributesW(target)!=0xffffffffu){
 static W pref[600];unsigned val=0,r=0;
 I fd=CreateFileW(join(pref,dir,L"\\Theme.dat"),0x80000000u,1,0,3,128,0);
 if(fd!=-1){if(ReadFile(fd,&val,4,&r,0)&&r==4)dark=val==1;CloseHandle(fd);}
 fd=CreateFileW(join(pref,dir,L"\\Language.dat"),0x80000000u,1,0,3,128,0);
 if(fd!=-1){if(ReadFile(fd,&val,4,&r,0)&&r==4)de=val==1;CloseHandle(fd);}
 }
 if(!wizard(0))ExitProcess(0);
 if((!CreateDirectoryW(dir,0)&&GetLastError()!=183)||!SetCurrentDirectoryW(dir)||(!CreateDirectoryW(L"Browser",0)&&GetLastError()!=183))fail(L"Installation folder unavailable.");
 for(int i=11;i>=0;i--)if(!extract(i))fail(T("Installation unvollständig. Browser und App schließen und erneut versuchen.","Incomplete installation. Close browsers and the app and retry."));
 if(!shortcut())ask(T("Verknüpfung fehlt. Installationsordner verwenden.","Shortcut unavailable. Use the installation folder."),48);
 if(!setting(runKey,L"yougotnochance",runCmd,!resume))ask(L"Startup setting failed.",48);
 for(int j=0;j<3;j++)if(!setting(hostsKeys[j],L"",location,!live))ask(L"Browser registration failed.",48);
 if(!wizard(2))ExitProcess(0);
 if(live)ShellExecuteW(0,L"open",dir,0,0,1);
 W *options=de?(dark?L"/setupDD":L"/setupDL"):(dark?L"/setupED":L"/setupEL");
 if(ShellExecuteW(0,L"runas",target,options,dir,1)<=32)ask(T("App nicht gestartet. Windows-Meldung prüfen.","App did not start. Check the Windows message."),48);
 ExitProcess(0);
}