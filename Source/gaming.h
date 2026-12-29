// Local, read-only handles. No deletion, patching, service control or forced exit.
#define MAXG 100
#define MAXPATH 512
static W gameNames[][64]={
 L"steam.exe",L"steamwebhelper.exe",L"EpicGamesLauncher.exe",L"EpicWebHelper.exe",L"EpicGamesLauncher-Win64-Shipping.exe",
 L"RiotClientServices.exe",L"RiotClientUx.exe",L"RiotClientUxRender.exe",L"LeagueClient.exe",L"LeagueClientUx.exe",L"League of Legends.exe",
 L"VALORANT.exe",L"VALORANT-Win64-Shipping.exe",L"FortniteLauncher.exe",L"FortniteClient-Win64-Shipping.exe",L"FortniteClient-Win64-Shipping_EAC_EOS.exe",
 L"MinecraftLauncher.exe",L"Minecraft.exe",L"Minecraft.Windows.exe",L"MinecraftLauncherBeta.exe",L"PrismLauncher.exe",L"MultiMC.exe",L"TLauncher.exe",L"Badlion Client.exe",L"Lunar Client.exe",L"Modrinth App.exe",L"ATLauncher.exe",L"CurseForge.exe",
 L"Battle.net.exe",L"Battle.net Launcher.exe",L"UbisoftConnect.exe",L"upc.exe",L"Uplay.exe",L"UbisoftGameLauncher.exe",
 L"EADesktop.exe",L"EALauncher.exe",L"Origin.exe",L"GalaxyClient.exe",L"GOG Galaxy.exe",L"RockstarGamesLauncher.exe",L"LauncherPatcher.exe",L"PlayGTAV.exe",L"GTA5.exe",L"GTA5_Enhanced.exe",L"RDR2.exe",
 L"XboxPcApp.exe",L"XboxApp.exe",L"GamingApp.exe",L"RobloxPlayerBeta.exe",L"RobloxPlayerLauncher.exe",L"RobloxPlayerInstaller.exe",L"Bloxstrap.exe",L"Playnite.DesktopApp.exe",L"Playnite.FullscreenApp.exe",L"Heroic.exe",L"itch.exe",L"GeForceNOW.exe",L"Overwolf.exe",L"FACEIT.exe",L"GameforgeClient.exe",L"WargamingGameCenter.exe",L"wgc.exe",L"HoYoPlay.exe",L"ZenlessZoneZero.exe",L"GenshinImpact.exe",L"StarRail.exe",L"cs2.exe",L"dota2.exe",L"RocketLeague.exe",L"r5apex.exe",L"Overwatch.exe",L"Wow.exe",L"Terraria.exe",L"FiveM.exe"
};
static W common[][142]={
 L"Steam\\steam.exe",L"Epic Games\\Launcher\\Portal\\Binaries\\Win64\\EpicGamesLauncher.exe",L"Epic Games\\Launcher\\Portal\\Binaries\\Win32\\EpicGamesLauncher.exe",
 L"Epic Games\\Fortnite\\FortniteGame\\Binaries\\Win64\\FortniteLauncher.exe",L"Epic Games\\Fortnite\\FortniteGame\\Binaries\\Win64\\FortniteClient-Win64-Shipping.exe",
 L"Riot Games\\Riot Client\\RiotClientServices.exe",L"Riot Games\\League of Legends\\LeagueClient.exe",L"Riot Games\\League of Legends\\Game\\League of Legends.exe",
 L"Riot Games\\VALORANT\\live\\VALORANT.exe",L"Riot Games\\VALORANT\\live\\ShooterGame\\Binaries\\Win64\\VALORANT-Win64-Shipping.exe",
 L"Minecraft Launcher\\MinecraftLauncher.exe",L"Minecraft\\MinecraftLauncher.exe",L"PrismLauncher\\prismlauncher.exe",
 L"Battle.net\\Battle.net Launcher.exe",L"Battle.net\\Battle.net.exe",L"Ubisoft\\Ubisoft Game Launcher\\UbisoftConnect.exe",L"Ubisoft\\Ubisoft Game Launcher\\upc.exe",
 L"Electronic Arts\\EA Desktop\\EA Desktop\\EADesktop.exe",L"Electronic Arts\\EA Desktop\\EA Desktop\\EALauncher.exe",L"Origin\\Origin.exe",
 L"GOG Galaxy\\GalaxyClient.exe",L"Rockstar Games\\Launcher\\Launcher.exe",L"Playnite\\Playnite.DesktopApp.exe",L"Heroic\\Heroic.exe",
 L"Steam\\steamapps\\common\\Counter-Strike Global Offensive\\game\\bin\\win64\\cs2.exe",L"Steam\\steamapps\\common\\dota 2 beta\\game\\bin\\win64\\dota2.exe",
 L"Steam\\steamapps\\common\\Terraria\\Terraria.exe",L"Steam\\steamapps\\common\\Grand Theft Auto V\\GTA5.exe",
 L"CurseForge\\CurseForge.exe",L"Modrinth App\\Modrinth App.exe",L"itch\\itch.exe",L"Lunar Client\\Lunar Client.exe"
};
static W seen[MAXG][MAXPATH],candidate[MAXPATH],rootdir[MAXPATH],info[4096],caption[256];
static I locks[MAXG],gameButton;
static int totalGames,held;
static int countW(W*s){int n=0;while(s[n])n++;return n;}
static int lowerc(int c){return c>='A'&&c<='Z'?c+32:c;}
static int includes(W*s,W*piece){
 for(;*s;s++){int j=0;while(piece[j]&&lowerc(s[j])==lowerc(piece[j]))j++;if(!piece[j])return 1;}return 0;
}
static int gameFile(W*p){
 W*f=base(p);
 for(unsigned i=0;i<sizeof gameNames/sizeof gameNames[0];i++)if(eq(f,gameNames[i]))return 1;
 return eq(f,L"Launcher.exe")&&(includes(p,L"\\Rockstar Games\\")||includes(p,L"\\HoYoPlay\\"));
}
static int gameFolder(W*p){
 return includes(p,L"\\steamapps\\common\\")||includes(p,L"\\Riot Games\\")||includes(p,L"\\Epic Games\\Fortnite\\")||includes(p,L"\\.minecraft\\")||includes(p,L"\\Roblox\\Versions\\")||includes(p,L"\\XboxGames\\")||includes(p,L"\\GOG Games\\");
}
static int learning(W*f){
 return eq(f,L"bluej.exe")||eq(f,L"bluej64.exe")||eq(f,L"dbeaver.exe")||eq(f,L"dbeaver-ce.exe")||eq(f,L"dbeaver-ee.exe")||eq(f,L"dbeaver64.exe");
}
static int focusAllowed(W*p,W*title){
 W*f=base(p);
 if(learning(f))return 1;
 int java=eq(f,L"javaw.exe")||eq(f,L"java.exe");
 if(gameFile(p)||gameFolder(p))return 0;
 if(java){
 if(includes(title,L"Minecraft")||includes(title,L"Prism Launcher")||includes(title,L"Lunar Client"))return 0;
 return includes(p,L"\\BlueJ\\")||includes(p,L"\\DBeaver\\")||includes(p,L"\\DBeaver Community\\")||includes(title,L"BlueJ")||includes(title,L"DBeaver");
 }
 if(eq(f,L"ApplicationFrameHost.exe")&&(includes(title,L"Minecraft")||includes(title,L"Xbox")||includes(title,L"Roblox")))return 0;
 return permitted(f);
}
static int localExe(W*p){
 if(!p[0]||p[1]!=':'||p[2]!=92||countW(p)>=MAXPATH)return 0;
 W drive[]={p[0],':',92,0};
 if(GetDriveTypeW(drive)!=3)return 0;
 if(includes(p,L"\\Windows\\")||includes(p,L"\\WindowsApps\\")||includes(p,L"\\..\\")||includes(p+2,L":"))return 0;
 return gameFile(p);
}
static void rememberGame(W*p){
 if(totalGames>=MAXG||!localExe(p))return;
 for(int i=0;i<totalGames;i++)if(eq(seen[i],p))return;
 unsigned attrs=GetFileAttributesW(p);
 if(attrs==0xffffffffu||(attrs&0x410))return;
 lstrcpyW(seen[totalGames],p);locks[totalGames++]=0;
}
static void openGames(){
 for(int i=0;i<totalGames;i++)if(!locks[i]){
 I h=CreateFileW(seen[i],0x80000000u,0,0,3,0x00200000u,0);
 if(h!=-1&&h){locks[i]=h;held++;}
 }
}
static void releaseGames(){
 for(int i=0;i<totalGames;i++){if(locks[i])CloseHandle(locks[i]);locks[i]=0;}
 totalGames=held=0;
}
static void scanRoot(W*root){
 int n=countW(root);if(n<3||n>360)return;
 lstrcpyW(candidate,root);if(candidate[n-1]!=92)candidate[n++]=92;
 for(unsigned i=0;i<sizeof common/sizeof common[0];i++){
 lstrcpyW(candidate+n,common[i]);rememberGame(candidate);
 }
}
static void gameScan(){
 releaseGames();
 W drive[]=L"C:\\";
 unsigned drives=GetLogicalDrives();
 for(int d=2;d<26;d++)if(drives&(1u<<d)){
 drive[0]='A'+d;if(GetDriveTypeW(drive)!=3)continue;
 scanRoot(drive);lstrcpyW(rootdir,drive);
 lstrcpyW(rootdir+3,L"Program Files");scanRoot(rootdir);
 lstrcpyW(rootdir+3,L"Program Files (x86)");scanRoot(rootdir);
 lstrcpyW(rootdir+3,L"Games");scanRoot(rootdir);
 }
 unsigned n=GetEnvironmentVariableW(L"LOCALAPPDATA",rootdir,450);
 if(n&&n<450){scanRoot(rootdir);lstrcpyW(rootdir+n,L"\\Programs");scanRoot(rootdir);}
 I k;
 if(!RegOpenKeyExW(CU,L"Software\\Valve\\Steam",0,1,&k)){
 unsigned sz=sizeof rootdir,t=0;
 if(!RegQueryValueExW(k,L"SteamExe",0,&t,rootdir,&sz)&&t==1&&sz>=4&&sz<=sizeof rootdir){
 rootdir[511]=0;for(int i=0;rootdir[i];i++)if(rootdir[i]=='/')rootdir[i]=92;
 rememberGame(rootdir);}
 RegCloseKey(k);
 }
 // App Paths covers registered launchers installed outside standard folders.
 for(unsigned j=0;j<sizeof gameNames/sizeof gameNames[0];j++){
 lstrcpyW(candidate,L"Software\\Microsoft\\Windows\\CurrentVersion\\App Paths\\");
 lstrcpyW(candidate+countW(candidate),gameNames[j]);
 for(int user=0;user<2;user++)if(!RegOpenKeyExW(user?CU:LM,candidate,0,1,&k)){
 unsigned sz=sizeof rootdir,t=0;
 if(!RegQueryValueExW(k,0,0,&t,rootdir,&sz)&&t==1&&sz>=4&&sz<=sizeof rootdir){
 rootdir[511]=0;if(eq(base(rootdir),gameNames[j]))rememberGame(rootdir);}
 RegCloseKey(k);
 }
 }
 for(unsigned j=0;j<db.count;j++)rememberGame(db.paths[j]);
 openGames();
}
static void gameReport(){
 lstrcpyW(info,tr(L"Startsperre im Fokusmodus\r\n\r\n"));
 if(!totalGames)lstrcpyW(info+countW(info),tr(L"Keine unterstützte EXE gefunden. Füge den Launcher vor dem Fokus über „App hinzufügen“ hinzu.\r\n"));
 for(int i=0;i<totalGames&&countW(info)<3450;i++){
 W*end=info+countW(info);
 lstrcpyW(end,tr(locks[i]?L"Gesperrt   ·   ":L"Nur Fenster   ·   "));
 lstrcpyW(info+countW(info),tr(seen[i]));lstrcpyW(info+countW(info),tr(L"\r\n"));
 }
 lstrcpyW(info+countW(info),tr(L"\r\nNur erfasste Dateien mit „Gesperrt“ sind exklusiv geöffnet. Bereits laufende Spiele vorher beenden."));
 MessageBoxW(win,info,L"youGotNoChance   /   Gaming-Schutz",64);
}
static I lastWindow,lastAttempt,lastRefresh;
static void checkGame(I fg,W*p){
 int named=gameFile(p);
 if(named){
 rememberGame(p);
 if(GetTickCount64()-lastRefresh>1500){openGames();lastRefresh=GetTickCount64();}
 }
 if(named&&(lastWindow!=fg||GetTickCount64()-lastAttempt>15000)){
 lastWindow=fg;lastAttempt=GetTickCount64();
 PostMessageW(fg,16,0,0);
 }
}
