// Only local, validated domain rules. No browsing activity or credentials.
static char publicState[131072];
static int publicJson(){
 int on=studying&&(liveState!=2||resuming);
 const char *start=on?"{\"focus\":true,\"allow\":[":"{\"focus\":false,\"allow\":[";
 int n=0;
 while(*start)publicState[n++]=*start++;
 if(on)for(int j=0;j<nweb;j++){
 W*name=policyValue(0,j,liveState);
 if(j)publicState[n++]=',';
 publicState[n++]='"';
 while(*name){unsigned c=*name++;if(c>127||c<32||c=='"'||c==92)return 0;publicState[n++]=c;}
 publicState[n++]='"';
 }
 const char *sep="],\"deny\":[";
 while(*sep)publicState[n++]=*sep++;
 // Read only our own verified records. Suppress duplicate www rows.
 int any=0;
 if(!poweredOff&&okweb&&liveState!=2&&!pauseKind&&prefix<length)
 for(unsigned j=prefix;j<length;j++){
 if(j&&original[j-1]!=10)continue;
 if(!match(original+j,"127.0.0.1 "))continue;
 j+=10;
 if(match(original+j,"www."))continue;
 if(n>130600)return 0;
 if(any++)publicState[n++]=',';
 publicState[n++]='"';
 int len=0;
 while(j<length&&original[j]!=13){
 char c=original[j++];if(++len>253||!((c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='.'||c=='-'))return 0;
 publicState[n++]=c;
 }
 publicState[n++]='"';
 }
 if(on&&!strictSites){
 const char*sep2="],\"research\":true,\"filters\":[";
 while(*sep2)publicState[n++]=*sep2++;
 for(int i=0;i<nblock;i++){
 W*f=blockValue(i,resuming?0:liveState);
 if(i)publicState[n++]=',';
 if(n>=130600)return 0;
 publicState[n++]='"';
 while(*f){unsigned c=*f++;if(c<32||c>127||c==34||c==92)return 0;publicState[n++]=c;}
 publicState[n++]='"';
 }
 // Include inactive categories during focus as well, even with a video exception.
 for(int g=0;g<GROUPS;g++){
 if(liveState==1&&g==2)continue;
 if(!pauseKind&&okweb&&(chosen&(1u<<g)))continue;
 const char *d=catalog[g];
 while(*d){
 if(n>=130600)return 0;
 publicState[n++]=',';publicState[n++]='"';
 while(*d&&*d!=' ')publicState[n++]=*d++;
 publicState[n++]='"';if(*d)d++;
 }
 }
 }
 if(poweredOff||(cycle&&studying&&liveState==2&&!resuming)){
 const char *flag=poweredOff?"],\"off\":true,\"breakTime\":true,\"de\":":"],\"breakTime\":true,\"de\":";
 while(*flag)publicState[n++]=*flag++;
 const char *value=de?"true}":"false}";
 while(*value)publicState[n++]=*value++;
 publicState[n]=0;return n;
 }
 publicState[n++]=']';
 const char *q=(chosen&256u)?",\"adult\":true":"";
 while(*q)publicState[n++]=*q++;
 q=(chosen&8192u)?",\"gambling\":true":"";
 while(*q)publicState[n++]=*q++;
 const char *tail=de?",\"de\":true}":",\"de\":false}";
 while(*tail)publicState[n++]=*tail++;
 publicState[n]=0;return n;
}
static void publish(){
 int n=publicJson();
 if(!n||!replaceLocal(L"BrowserState.tmp",L"BrowserState.json",publicState,n))note(L"Live link failed. / Browser-Verbindung fehlgeschlagen.");
}
