// Domain filters used during a focus session only. The hosts format stays unchanged.
#define RULE_LIMIT 900
static W blocked[RULE_LIMIT][254];
static int nblock,videoStart,videoEnd;
static const char leisure[]=
 "netflix.com primevideo.com amazon.de/gp/video amazon.com/gp/video disneyplus.com max.com hbomax.com paramountplus.com "
 "joyn.at joyn.de rtlplus.com plus.rtl.de tv.apple.com hulu.com crunchyroll.com pluto.tv rakuten.tv sky.at sky.de wowtv.de "
 "dazn.com zattoo.com waipu.tv auf1.tv tvthek.orf.at ardmediathek.de zdf.de dailymotion.com "
 "kick.com rumble.com 9gag.com imgur.com ifunny.co buzzfeed.com boredpanda.com pinterest.com pinterest.at pinterest.de "
 "threads.net threads.com bsky.app tumblr.com discord.com discord.gg discordapp.com "
 "messenger.com bereal.com truthsocial.com mastodon.social tinder.com bumble.com onlyfans.com fansly.com "
 "steampowered.com steamcommunity.com steamgames.com epicgames.com fortnite.com riotgames.com playvalorant.com "
 "leagueoflegends.com minecraft.net minecraftservices.com roblox.com gog.com battle.net blizzard.com ubisoft.com ea.com "
 "rockstargames.com xbox.com/play play.geforcenow.com luna.amazon.com playstation.com store.playstation.com twitch.com "
 "chess.com lichess.org poki.com crazygames.com spiele.de spielaffe.de y8.com friv.com miniclips.com miniclip.com itch.io "
 "coolmathgames.com geoguessr.com slither.io agar.io keygames.com kizi.com gamesgames.com gameforge.com "
 "ign.com gamestar.de gamespot.com pcgamer.com kotaku.com fandom.com wowhead.com op.gg tracker.gg "
 "tipico.at bet365.com bwin.com win2day.at stake.com bet-at-home.com unibet.com "
 "google.com/fbx google.com/logos google.com/doodles doodles.google news.google.at news.google.de news.google.ch";
static int appendFilters(const char *s){
 while(*s){
 if(nblock>=RULE_LIMIT)return 0;
 int j=0;while(*s&&*s!=' '){if(j>=253)return 0;blocked[nblock][j++]=(unsigned char)*s++;}
 blocked[nblock][j]=0;
 int unique=j>0;for(int i=0;i<nblock;i++)if(!lstrcmpiW(blocked[i],blocked[nblock])){unique=0;break;}
 if(unique)nblock++;
 while(*s==' ')s++;
 }
 return 1;
}
static int prepareFilters(){
 nblock=0;
 for(int g=0;g<GROUPS;g++){
 if(g==2)videoStart=nblock;
 if(!appendFilters(sites[g]))return 0;
 if(g==2)videoEnd=nblock;
 }
 return (!strictSites||appendFilters("http://* https://*"))&&appendFilters(shopExtra)&&appendFilters(leisure)&&appendFilters(directoryHosts)&&nblock>0;
}
