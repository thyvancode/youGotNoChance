#define CAP 1048576
#define LIMIT 12000
static char original[CAP+1],out[CAP+1];
static W domains[LIMIT+1],hosts[512],backup[540];
static unsigned length,prefix,used;
static I editor,webmode;
static const char begin[]="\r\n# LernSchloss 3 BEGIN\r\n";
static const char end[]="# LernSchloss 3 END\r\n";
static int match(const char *s,const char *t){
 while(*t)if(*s++!=*t++)return 0;
 return 1;
}
static int append(const char *s){
 while(*s){if(used>=CAP)return 0;out[used++]=*s++;}
 return 1;
}
static int domain(char *s){
 int dots=0,k=0,alpha=0;
 for(int i=0;s[i];i++){
 char c=s[i];
 if(c=='.'){if(!k||s[i-1]=='-')return 0;k=alpha=0;dots++;continue;}
 if(c>='a'&&c<='z')alpha=1;
 else if(!(c>='0'&&c<='9')&&(c!='-'||!k))return 0;
 if(++k>63)return 0;
 }
 int len=0;while(s[len])len++;return dots&&alpha&&k>=2&&s[len-1]!='-';
}
#include "presets.h"
static int tooMany;
static int buildhosts(){
 tooMany=0;
 used=prefix;
 int i=0,count=0;
 while(domains[i]){
 while(domains[i]&&domains[i]<=32)i++;
 if(!domains[i])break;
 char d[254];int n=0;
 while(domains[i]>32){
 unsigned c=domains[i++];
 if(n>=253||c>127)return 0;
 d[n++]=c>=65&&c<=90?c+32:c;
 }
 d[n]=0;
 while(domains[i]==' '||domains[i]==9)i++;
 if(domains[i]&&domains[i]!=10&&domains[i]!=13)return 0;
 if(!domain(d))return 0;
 if(++count>200){tooMany=1;return 0;}
 if(count==1&&!append(begin))return 0;
 if(!append("# domain ")||!append(d)||!append("\r\n"))return 0;
 if(!emitname(d,!match(d,"www.")&&n<=249))return 0;
 }
 if(chosen){
 if(!count&&!append(begin))return 0;
 if(!emitgroups())return 0;
 }
 if(!count&&!chosen)return 1;
 if(pauseKind&&!append(pauseKind==1?"# ygn-video\r\n":"# ygn-break\r\n"))return 0;
 return append(end);
}
// Only replace a complete, unmodified block at the end of the file.
static int parsehosts(){
 upgrade71=0;pauseKind=0;chosen=0;unsigned at=0;prefix=length;original[length]=0;
 for(unsigned i=0;i<length;i++){
 if(!original[i])return 0;
 if(match(original+i,begin)){
 if(prefix!=length)return 0;
 prefix=i;
 }else if(match(original+i,"# LernSchloss 3 ")&&prefix==length)return 0;
 if(prefix!=length&&match(original+i,"# ygn-video"))pauseKind=1;
 if(prefix!=length&&match(original+i,"# ygn-break"))pauseKind=2;
 if(prefix!=length&&match(original+i,"# preset ")){
 int g=original[i+9]-'A';
 if(g<0||g>=GROUPS)return 0;
 chosen|=1u<<g;
 }
 if(prefix!=length&&match(original+i,"# domain ")){
 i+=9;
 while(i<length&&original[i]!=13){
 if(at>=LIMIT-3)return 0;
 domains[at++]=(unsigned char)original[i++];
 }
 domains[at++]=13;domains[at++]=10;
 }
 }
 domains[at]=0;
 for(unsigned k=0;k<prefix;k++)out[k]=original[k];
 // Accept a previous version only after an exact byte comparison.
 for(int attempt=0;attempt<5;attempt++){
 if(attempt&&(!chosen||chosen>65535))break;
 legacy71=attempt!=0;legacyShop=attempt==2||attempt==4;oldBlock=attempt>=3;
 int same=buildhosts()&&used==length;
 legacy71=legacyShop=oldBlock=0;
 for(unsigned i=prefix;same&&i<length;i++)if(out[i]!=original[i])same=0;
 if(!same)continue;
 if(attempt){
 upgrade71=1;
 if(chosen&(1u<<14))chosen|=1u<<8;
 if((chosen&255)==255)chosen|=1u<<16;
 if(chosen&(1u<<11))chosen|=1u<<17;
 }
 return 1;
 }
 return 0;
}
static int loadhosts(){
 unsigned n=GetSystemDirectoryW(hosts,460);
 if(!n||n>=460)return 0;
 lstrcpyW(hosts+n,L"\\drivers\\etc\\hosts");
 lstrcpyW(backup,hosts);
 n=0;while(backup[n])n++;
 lstrcpyW(backup+n,L".LernSchloss.bak");
 I h=CreateFileW(hosts,0x80000000u,1,0,3,128,0);
 if(h==-1)return 0;
 unsigned hi=0,r=0;
 length=GetFileSize(h,&hi);
 int ok=!hi&&length<=CAP&&ReadFile(h,original,length,&r,0)&&r==length;
 CloseHandle(h);return ok&&parsehosts();
}
static char current[CAP];
static int writeall(I h,char *data,unsigned n){
 unsigned w=0;
 return (unsigned)SetFilePointer(h,0,0,0)==0&&WriteFile(h,data,n,&w,0)&&w==n&&SetEndOfFile(h)&&FlushFileBuffers(h);
}
static int commit(){
 I h=CreateFileW(hosts,0xc0000000u,1,0,3,128,0);
 if(h==-1)return 0;
 unsigned n=0,hi=0;int ok=0;
 if((unsigned)GetFileSize(h,&hi)!=length||hi||!ReadFile(h,current,length,&n,0)||n!=length)goto done;
 for(unsigned i=0;i<n;i++)if(current[i]!=original[i])goto done;
 I b=CreateFileW(backup,0x40000000u,0,0,1,128,0);
 if(b==-1){if((unsigned)GetLastError()!=80)goto done;}
 else{int saved=writeall(b,original,length);CloseHandle(b);if(!saved)goto done;}
 ok=writeall(h,out,used);
 if(!ok&&!writeall(h,original,length))ok=-1;
 done: CloseHandle(h);return ok;
}
// Short-lived local mapping. Only a random identifier goes on the command line.
static unsigned strictSites;
typedef struct {unsigned mask,bytes,action,temporary,strict;unsigned char sid[68]; W lines[LIMIT+1]; char prior[CAP];} Change;
static Change request;
static W param[100]=L"/apply Local\\Ygn-";
static W exe[1024];
static int okweb;
static I apply,reset,focus;
static int acceptChange(){
 if(request.temporary>2||request.mask>ALL_GROUPS||request.bytes!=length||request.lines[LIMIT])return 0;
 for(unsigned i=0;i<length;i++)if(request.prior[i]!=original[i])return 0;
 pauseKind=request.temporary;chosen=request.mask;
 for(int i=0;i<=LIMIT;i++)domains[i]=request.lines[i];
 return buildhosts();
}
static int userSID(unsigned char *sid){
 I token=0;unsigned size=0;
 struct {unsigned char *ptr;unsigned flags;unsigned char space[128];} u;
 if(!OpenProcessToken(-1,8,&token))return 0;
 int ok=GetTokenInformation(token,1,&u,sizeof u,&size);CloseHandle(token);
 if(!ok)return 0;
 unsigned n=GetLengthSid(u.ptr);
 if(n<8||n>68)return 0;
 for(unsigned i=0;i<68;i++)sid[i]=i<n?u.ptr[i]:0;
 return 1;
}
static int ruleHelper(void);
static int helper(W *name){
 int k=0;
 while(param[7+k]){if(name[k]!=param[7+k])return 2;k++;}
 for(int j=0;j<32;j++,k++)if(!((name[k]>='a'&&name[k]<='f')||(name[k]>='0'&&name[k]<='9')))return 2;
 if(name[k])return 2;
 I file=OpenFileMappingW(4,0,name);if(!file)return 2;
 char *mem=MapViewOfFile(file,4,0,0,sizeof request);if(!mem)return 2;
 for(unsigned i=0;i<sizeof request;i++)((char*)&request)[i]=mem[i];
 UnmapViewOfFile(mem);CloseHandle(file);
 if(request.action)return ruleHelper();
 if(!loadhosts()||!acceptChange())return 3;
 int result=commit();
 return result==1?0:result<0?5:4;
}
static unsigned elevate(unsigned action,W *sites){
 unsigned char random[16];
 if(BCryptGenRandom(0,random,16,2))return 2;
 int n=17;
 for(int j=0;j<16;j++){
 param[n++]="0123456789abcdef"[random[j]>>4];param[n++]="0123456789abcdef"[random[j]&15];
 }
 param[n]=0;
 I file=CreateFileMappingW(-1,0,4,0,sizeof request,param+7);
 if(!file)return 2;
 if(GetLastError()==183){CloseHandle(file);return 2;}
 Change *mem=MapViewOfFile(file,2,0,0,sizeof request);
 if(!mem){CloseHandle(file);return 2;}
 mem->strict=strictSites;mem->action=action;mem->temporary=pauseKind;
 if(action){
 if(!userSID(mem->sid)){UnmapViewOfFile(mem);CloseHandle(file);return 2;}
 for(int i=0;i<4095&&sites[i];i++)mem->lines[i]=sites[i];
 }else{
 mem->mask=chosen;mem->bytes=length;
 for(unsigned i=0;i<length;i++)mem->prior[i]=original[i];
 for(int i=0;i<LIMIT&&domains[i];i++)mem->lines[i]=domains[i];
 }
 UnmapViewOfFile(mem);
 struct Run {unsigned size,flags; I parent;W *verb,*app,*args,*dir;int show;I instance,items,cls,key;unsigned hot;I icon,process;} run={0};
 run.size=sizeof run;run.flags=0x140;run.parent=win;run.verb=L"runas";run.app=exe;run.args=param;run.show=1;
 unsigned code=1;
 if(ShellExecuteExW(&run)&&run.process){
 code=2;
 if(WaitForSingleObject(run.process,15000)==0)GetExitCodeProcess(run.process,&code);
 CloseHandle(run.process);
 }
 CloseHandle(file);return code;
}
static int canWriteHosts(){
 I h=CreateFileW(hosts,0xc0000000u,1,0,3,128,0);
 if(h==-1)return 0;
 CloseHandle(h);return 1;
}
static int writeNow(int allowPrompt){
 if(!okweb||!buildhosts())return 0;
 int ok=canWriteHosts()?commit()==1:allowPrompt&&elevate(0,0)==0;
 okweb=loadhosts();
 if(ok&&okweb){DnsFlushResolverCache();return 1;}
 return 0;
}
static int editingDomains,custom;
static int saveweb(int clear){
 if(!okweb)return 0;
 if(clear){
 if(MessageBoxW(win,L"Alle dauerhaften Website-Sperren und eigene Domains entfernen?",L"youGotNoChance",0x124)!=6)return 0;
 if(!deadline||GetTickCount64()>=deadline)return 0;
 chosen=0;domains[0]=0;
 }else if(custom)GetWindowTextW(editor,domains,LIMIT+1);
 if(!buildhosts()){note(tooMany?T("Maximal 200 eigene Domains. Die 2.675 integrierten zählen extra.","Limit of 200 custom domains. The 2,675 built-in ones are separate."):L"Bitte vollständige Domains eintragen, je eine pro Zeile ohne https://.");return 0;}
 if(!writeNow(1)){note(L"Änderung nicht gespeichert. Windows-Bestätigung und Berechtigungen prüfen.");return 0;}
 editingDomains=0;
 syncboxes();note(L"Gespeichert. Offene Tabs bei Bedarf mit Strg + F5 neu laden.");return 1;
}
