static void language(){
 if(config||custom||switchingOff||changing){note(L"Save or cancel first. / Zuerst speichern oder abbrechen.");return;}
 I menu=CreatePopupMenu();int r[4];
 if(!menu||!GetWindowRect(langBtn,r))return;
 for(int i=0;i<20;i++)AppendMenuW(menu,(locale==i?8:0)|(i==10?0x40:0),i+1,localNames[i]);
 int id=TrackPopupMenu(menu,0x120,r[0],r[1],0,win,0);DestroyMenu(menu);
 if(id<1||id>20)return;
 locale=id-1;de=locale==1;
 int saved=disk(L"Language.dat",&locale,4,1);
 relabel();mode(deadline&&GetTickCount64()<deadline);
 if(!saved)note(T("Sprache nur vorübergehend geändert.","Language changed for this session only."));
}
static void switchTheme(){
 I old[]={white,green,pale,gray,navy,canvas,inset,accent,line,gold,activeFill,knob,solid};
 dark=!dark;initTheme();frame(win);
 SetWindowTextW(themeBtn,dark?T("Hell","Light"):T("Dunkel","Dark"));
 InvalidateRect(win,0,1);
 for(int i=0;i<childCount;i++)InvalidateRect(children[i].handle,0,1);
 for(int i=0;i<13;i++)DeleteObject(old[i]);
 if(!disk(L"Theme.dat",&dark,4,1))note(T("Design nur für diese Sitzung geändert.","Theme applied for this session only."));
}
