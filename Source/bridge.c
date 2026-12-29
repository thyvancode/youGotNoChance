typedef long long I;
typedef unsigned short W;
#include "api.h"
extern I GetStdHandle(int);
static W file[1024];
static char current[131072],prior[131072];
void start(){
 unsigned n=GetModuleFileNameW(0,file,990);
 if(!n||n>=990)ExitProcess(1);
 while(n&&file[n-1]!=92)n--;
 file[n]=0;
 if(!SetCurrentDirectoryW(file))ExitProcess(1);
 int argc=0;W**argv=CommandLineToArgvW(GetCommandLineW(),&argc);
 if(argc==2&&!lstrcmpiW(argv[1],L"/resume")){
 if(GetFileAttributesW(L"Rhythmus.dat")!=0xffffffffu){
 lstrcpyW(file+n,L"yougotnochance.exe");
 if(ShellExecuteW(0,L"runas",file,0,0,1)<=32)MessageBoxW(0,L"Focus did not resume. Open youGotNoChance to continue. / Fokus nicht gestartet. Bitte App öffnen.",L"youGotNoChance",48);
 }
 ExitProcess(0);
 }
 I out=GetStdHandle(-11);unsigned prev=0,age=0;
 for(;;){
 I f=CreateFileW(L"BrowserState.json",0x80000000u,7,0,3,128,0);
 unsigned r=0,w=0;
 if(f!=-1){if(!ReadFile(f,current,sizeof current,&r,0))r=0;CloseHandle(f);}
 if(!r||r>=sizeof current||current[0]!='{'||current[r-1]!='}'){
 if(!prev){char empty[]="{\"focus\":false,\"allow\":[]}";r=sizeof empty-1;for(unsigned i=0;i<r;i++)current[i]=empty[i];}
 else {r=prev;for(unsigned i=0;i<r;i++)current[i]=prior[i];}
 }
 int changed=r!=prev;
 for(unsigned i=0;!changed&&i<r;i++)changed=current[i]!=prior[i];
 if(changed||age++>=60){
 if(!WriteFile(out,&r,4,&w,0)||w!=4||!WriteFile(out,current,r,&w,0)||w!=r)break;
 for(unsigned i=0;i<r;i++)prior[i]=current[i];
 prev=r;age=0;
 }
 Sleep(250);
 }
 ExitProcess(0);
}
