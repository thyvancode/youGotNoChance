#ifndef YGN_BRAND
#define YGN_BRAND
extern int DrawIconEx(I,int,int,I,int,int,unsigned,I,unsigned);
static I shield48;
static void shield(I dc,int x,int y,int size){
 if(!shield48)shield48=LoadImageW(GetModuleHandleW(0),101,1,48,48,0x8000);
 if(shield48)DrawIconEx(dc,x,y,shield48,size,size,0,0,3);
}
// Native Windows 11 title bar in both themes. Colors in COLORREF order.
static void frame(I h){
 unsigned useDark=1,round=2,fg=0xfaf8f6,border=0x342c28,cap=0x241e1b;
 DwmSetWindowAttribute(h,20,&useDark,4);DwmSetWindowAttribute(h,33,&round,4);
 DwmSetWindowAttribute(h,34,&border,4);DwmSetWindowAttribute(h,35,&cap,4);DwmSetWindowAttribute(h,36,&fg,4);
}
#endif
