#define OPEN_WINDOW 0x8051
#define ACK_WINDOW 0x3151
static int visible(I h){
 int r[4];
 return (int)IsWindowVisible(h)&&!(int)IsIconic(h)&&GetWindowRect(h,r)&&
 r[2]>0&&r[3]>0&&r[0]<(int)GetSystemMetrics(0)&&r[1]<(int)GetSystemMetrics(1);
}
static I activate(I h){
 if(!win||win!=h||!pw)return 0;
 ShowWindow(h,9);
 int x=((int)GetSystemMetrics(0)-1032)/2,y=((int)GetSystemMetrics(1)-703)/2;
 SetWindowPos(h,0,x<0?0:x,y<0?0:y,1032,703,0x40);
 I target=GetLastActivePopup(h);
 if(!target||!(int)IsWindowVisible(target))target=h;
 if(target!=h)ShowWindow(target,9);
 SetForegroundWindow(target);
 if(target==h&&!busy)SetFocus(deadline?add:pw);
 return visible(h)?ACK_WINDOW:0;
}
static int reopen(){
 for(int i=0;i<40;i++){
 I h=FindWindowW(L"LernSchloss31",0);
 if(h){
 unsigned pid=0;
 GetWindowThreadProcessId(h,&pid);
 if(pid)AllowSetForegroundWindow(pid);
 I reply=0;
 if(!SendMessageTimeoutW(h,OPEN_WINDOW,0,0,0x22,2500,&reply))return -1;
 if(reply==ACK_WINDOW&&visible(h)){
 I popup=GetLastActivePopup(h);
 SetForegroundWindow(popup&&IsWindowVisible(popup)?popup:h);
 return 1;
 }
 }
 Sleep(50);
 }
 return 0;
}
