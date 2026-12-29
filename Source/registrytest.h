unsigned GetCurrentProcessId(void){return 1;}
int FlushFileBuffers(I h){return 1;}
int MoveFileExW(W*a,W*b,unsigned f){return 1;}
int DeleteFileW(W*a){if(a==rhythmFile)fakeFlag=0;return 1;}
int BCryptGenRandom(I h,void*p,unsigned n,unsigned flags){for(unsigned i=0;i<n;i++)((unsigned char*)p)[i]=42;return 0;}
typedef struct {int exists;unsigned id,count; W s[RULE_LIMIT][254];} Root;
static Root R[6];int refusal=-1;
int RegOpenKeyExW(I root,W*path,unsigned x,unsigned y,I*out){
 int i=0;while(i<6&&path!=roots[i])i++;if(i==6)return 2;
 if(root==LM||!R[i].exists)return 2;
 *out=i;return 0;
}
int RegCreateKeyExW(I root,W*path,unsigned a,W*b,unsigned flag,unsigned d,void*e,I*out,unsigned*created){
 int i=0;while(i<6&&path!=roots[i])i++;if(i==6)return 2;
 if(root!=CU||i==refusal||flag!=1)return 5;
 *out=i;*created=R[i].exists?2:1;R[i].exists=1;return 0;
}
int RegCloseKey(I k){return 0;}
int RegSetValueExW(I k,W*name,unsigned z,unsigned type,void*data,unsigned size){
 if(type==4)R[k].id=*(unsigned*)data;
 else{unsigned n=0;while(*name)n=n*10+*name++-'0';if(!n||n>RULE_LIMIT)return 5;
 if(n>R[k].count)R[k].count=n;
 W*d=R[k].s[n-1];for(unsigned j=0;j<size/2;j++)d[j]=((W*)data)[j];}
 return 0;
}
int RegQueryValueExW(I k,W*name,void*z,unsigned*type,void*data,unsigned*size){
 if(name==marker){*type=4;*size=4;*(unsigned*)data=R[k].id;return R[k].id?0:2;}
 int n=0;while(*name)n=n*10+*name++-'0';
 if(n<1||n>R[k].count)return 2;
 W*row=R[k].s[n-1];*size=bytes(row);*type=1;
 for(unsigned i=0;i<*size/2;i++)((W*)data)[i]=row[i];return 0;
}
int RegQueryInfoKeyW(I k,W*a,unsigned*b,void*c,unsigned*sub,unsigned*d,unsigned*e,unsigned*values,unsigned*f,unsigned*g,unsigned*h,void*j){
 *sub=0;*values=R[k].count+1;return 0;
}
int RegDeleteKeyW(I root,W*path){
 int i=0;while(i<6&&path!=roots[i])i++;if(i==6)return 2;
 R[i].exists=0;R[i].id=R[i].count=0;return 0;
}

int RefreshPolicy(int x){return 1;}
int DnsFlushResolverCache(){return 1;}
I CreateFileMappingW(I,void*,unsigned,unsigned,unsigned,W*){return 0;}
void *MapViewOfFile(I,unsigned,unsigned,unsigned,I){return 0;}
int UnmapViewOfFile(void*){return 0;}
unsigned WaitForSingleObject(I,unsigned){return 0;}
int GetExitCodeProcess(I,unsigned*){return 0;}
int ShellExecuteExW(void*){return 0;}
int OpenProcessToken(I,unsigned,I*){return 0;}
int GetTokenInformation(I,unsigned,void*,unsigned,unsigned*){return 0;}
unsigned GetLengthSid(void*){return 0;}
