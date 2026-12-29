static I version,langBtn,themeBtn,hustleBtn,editBreak;
static I powerButton,navy,canvas,brand,section,small,bar,hero,heroHint,sideHint,fieldLabel,customButton,backButton,checkBrowser;
static void block(I dc,int x,int y,int w,int h,I brush){
 int r[]={x,y,x+w,y+h};FillRect(dc,r,brush);
}
#include "theme.h"
static I textat(W *s,int x,int y,int w,int h,I type){
 I c=ui(L"STATIC",s,0,x,y,w,h,0);SendMessageW(c,48,type,0);return c;
}
static I button(W*s,int x,int y,int w,int id){
 return ui(L"BUTTON",s,0x1000b,x,y,w,37,id);
}
static void page(){
 section=makefont(21,650);small=makefont(14,400);
 brand=textat(L"youGotNoChance",87,47,176,29,makefont(19,700));
 ShowWindow(brand,0);
 headline=textat(L"",761,156,214,31,section);
 subhead=textat(L"",761,190,210,46,font);
 label=textat(L"Passwort",761,239,210,21,small);
 pw=ui(L"EDIT",L"",0x100a0,761,261,209,30,5);
 repeat=textat(L"Passwort wiederholen",761,297,210,21,small);
 confirm=ui(L"EDIT",L"",0x100a0,761,320,209,30,6);
 timer=textat(L"",761,257,209,51,makefont(37,650));
 unlock=button(L"",761,360,209,1);
 sideHint=textat(L"E I N S T E L L U N G E N",761,437,209,20,makefont(13,600));
 version=textat(L"Windows 11   /   Focus 8.2",65,606,192,30,small);
 hero=textat(L"Dein Lernbereich",42,42,339,40,makefont(27,700));
 heroHint=textat(L"Freie Recherche mit Schutz vor Ablenkung",43,90,925,24,small);
 collect=1;
 heading=textat(L"Programme",460,163,239,32,section);
 textat(L"Zusätzlich gesperrte Apps",460,199,245,24,small);
 list=ui(L"LISTBOX",L"",0x210101,460,237,244,184,4);
 empty=ui(L"STATIC",L"Noch keine Einträge\r\n\r\nFüge hier einzelne Apps hinzu.\r\nDer Gaming-Schutz startet\r\nautomatisch mit dem Fokus.",1,462,315,240,112,0);
 selected=ui(L"STATIC",L"",0x4000,460,431,244,29,0);
 add=button(L"+  Hinzufügen",460,477,132,2);
 del=button(L"Entfernen",600,477,104,3);
 gameButton=button(L"Gaming-Schutz prüfen",460,526,244,55);
 web=ui(L"STATIC",L"Websites",0xC000,41,165,108,27,0);SendMessageW(web,48,makefont(19,650),0);
 focus=button(L"Alle sperren",152,157,120,41);
 static const int order[GROUPS]={16,9,10,11,12,14,13,15,8,17,0,1,2,3,4,5,6,7};
 for(int pos=0;pos<GROUPS;pos++){int i=order[pos];boxes[i]=ui(L"BUTTON",i==8?L"18+ Inhalte":names[i],0x1000b,41+184*(pos%2),201+31*(pos/2)+(pos>=10?7:0),176,28,i>=16?55+i:i==14?49:i==15?56:i>=10?32+i:i==9?40:30+i);}
 customButton=button(L"Eigene Sperren  ›",41,489,360,46);
 reset=button(L"Freigeben",279,157,122,22);
 bar=textat(L"",41,544,360,23,small);
 collect=0;
 checkBrowser=button(L"Browserregeln prüfen",41,489,202,47);
 editBreak=button(L"Bearbeiten",252,489,149,65);
 fieldLabel=textat(L"Eigene Sperren",41,163,350,32,section);
 webtip=textat(L"Eine Domain je Zeile, ohne https:// oder Pfad",41,204,360,24,small);
 editor=ui(L"EDIT",L"",0x2110c4,41,235,360,280,20);
 SendMessageW(editor,197,LIMIT,0);
 apply=button(L"Speichern",41,531,204,21);
 backButton=button(L"Abbrechen",254,531,147,48);
 status=textat(L"",302,606,687,48,small);
}
static void domainView(int open){
 custom=open;
 int divider[]={41,357,401,358};InvalidateRect(win,divider,1);
 int normal=!config&&!open;
 ShowWindow(web,normal);ShowWindow(focus,normal);ShowWindow(reset,normal);ShowWindow(bar,normal);
 for(int i=0;i<GROUPS;i++)ShowWindow(boxes[i],normal);
 ShowWindow(customButton,normal&&(!studying||breakEdit));
 ShowWindow(checkBrowser,normal&&studying&&!breakEdit);
 ShowWindow(editBreak,normal&&studying&&!breakEdit&&liveState==2);
 ShowWindow(fieldLabel,open);ShowWindow(webtip,open);ShowWindow(editor,open);
 ShowWindow(apply,open);ShowWindow(backButton,open);
 SetWindowTextW(editor,open?domains:L"");editingDomains=0;
 if(open){SetFocus(editor);note(L"Nur gespeicherte Domains werden gesperrt. Abbrechen verwirft deine Änderungen.");}
}
