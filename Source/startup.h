// Use the original password control and authentication path. Keep focus
// recovery independent of the start screen.
static void placeStart(I h,int x,int y,int w,int height){
 SetWindowPos(h,0,x,y,w,height,0x54);
}
static void enterStart(){
 if(startView||studying||cycle||deadline||init||poweredOff)return;
 startView=1;
 for(int i=0;i<childCount;i++){
 I h=children[i].handle;
 children[i].visible=(GetWindowLongW(h,-16)&0x10000000)!=0;
 if(children[i].visible)ShowWindow(h,0);
 }
 SetWindowTextW(headline,T("Einstellungen öffnen","Open settings"));
 SetWindowTextW(subhead,T("Mit deinem Passwort kannst du die Sperren fünf Minuten lang bearbeiten.","Enter your password to edit your settings for five minutes."));
 SetWindowTextW(unlock,T("Bearbeitung öffnen","Unlock editing"));
 SetWindowTextW(pw,L"");
 SetWindowTextW(status,T("Du kannst auch mit gesperrten Einstellungen lernen.","You can also study with your settings locked."));
 placeStart(brand,376,138,311,31);
 placeStart(headline,328,197,360,32);
 placeStart(subhead,328,235,360,51);
 placeStart(label,328,296,360,21);
 placeStart(pw,328,319,360,36);
 placeStart(unlock,328,377,360,43);
 placeStart(skipLogin,328,434,360,39);
 placeStart(status,328,491,360,64);
 InvalidateRect(win,0,1);SetFocus(pw);
}
static void leaveStart(){
 startView=0;
 for(int i=0;i<childCount;i++){
 I h=children[i].handle;
 SetWindowPos(h,0,children[i].x,children[i].y,children[i].w,children[i].h,0x14|(children[i].visible?0x40:0x80));
 }
 InvalidateRect(win,0,1);
}
