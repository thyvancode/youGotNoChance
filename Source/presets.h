// Stable identifiers A-J. Manual entries are independent of these groups.
#define GROUPS 18
#define ALL_GROUPS ((1u<<GROUPS)-1u)
#define SOCIAL 255u
static unsigned chosen;
static I boxes[GROUPS],allSocial;
static W names[GROUPS][30]={L"Instagram",L"TikTok",L"YouTube",L"Twitch",L"Facebook",L"X / Twitter",L"Reddit",L"Snapchat",L"Pornografie (18+)",L"News",L"Shopping",L"Streaming",L"Gaming",L"Glücksspiel",L"Sport",L"Dating",L"Social Media",L"Unterhaltung"};
static const char sites[GROUPS][1536]={
 "instagram.com m.instagram.com i.instagram.com api.instagram.com instagr.am",
 "tiktok.com m.tiktok.com vm.tiktok.com vt.tiktok.com lite.tiktok.com tiktokv.com",
 "youtube.com m.youtube.com youtu.be music.youtube.com gaming.youtube.com studio.youtube.com kids.youtube.com youtubekids.com youtube-nocookie.com youtubei.googleapis.com",
 "twitch.tv m.twitch.tv clips.twitch.tv player.twitch.tv embed.twitch.tv dashboard.twitch.tv gql.twitch.tv",
 "facebook.com m.facebook.com mbasic.facebook.com web.facebook.com fb.com fb.watch",
 "x.com mobile.x.com twitter.com mobile.twitter.com tweetdeck.twitter.com",
 "reddit.com old.reddit.com new.reddit.com sh.reddit.com np.reddit.com redd.it i.redd.it v.redd.it",
 "snapchat.com web.snapchat.com story.snapchat.com",
 "pornhub.com de.pornhub.com fr.pornhub.com es.pornhub.com it.pornhub.com pornhub.org pornhubpremium.com "
 "xvideos.com de.xvideos.com xvideos.red xnxx.com de.xnxx.com xhamster.com de.xhamster.com xhamsterlive.com "
 "redtube.com de.redtube.com youporn.com de.youporn.com tube8.com spankbang.com de.spankbang.com "
 "youporn.de youjizz.com tnaflix.com porntrex.com hqporner.com eporner.com pornone.com porn.com porno.com "
 "pornmd.com thumbzilla.com motherless.com beeg.com fuq.com sex.com porndig.com porntube.com "
 "brazzers.com realitykings.com bangbros.com naughtyamerica.com digitalplayground.com fakehub.com teamskeet.com "
 "chaturbate.com de.chaturbate.com stripchat.com de.stripchat.com livejasmin.com cam4.com camsoda.com "
 "bongacams.com myfreecams.com flirt4free.com xcams.com amateur.tv mydirtyhobby.com visit-x.net "
 "erome.com redgifs.com hentaihaven.org nhentai.net hanime.tv rule34.xxx rule34.paheal.net gelbooru.com "
 "pornhub.net xvideos.es xnxx.tv javmost.com javhd.com pornhat.com porngo.com pornpics.com sexvid.xxx "
 "bravotube.net noodlemagazine.com thisvid.com spankwire.com hotmovs.com sunporno.com",
 "orf.at news.orf.at wien.orf.at noe.orf.at ooe.orf.at burgenland.orf.at steiermark.orf.at kaernten.orf.at salzburg.orf.at tirol.orf.at vorarlberg.orf.at sport.orf.at on.orf.at rss.orf.at derstandard.at derstandard.de diepresse.com kurier.at krone.at m.krone.at heute.at oe24.at kleinezeitung.at nachrichten.at sn.at tt.com vn.at meinbezirk.at noen.at bvz.at salzburg24.at vienna.at vol.at puls24.at profil.at news.at exxpress.at unsertirol24.com wienerzeitung.at tagesschau.de zdfheute.de spiegel.de zeit.de sueddeutsche.de faz.net welt.de bild.de n-tv.de ntv.de focus.de tagesspiegel.de stern.de fr.de rnd.de handelsblatt.com dw.com nzz.ch blick.ch 20min.ch tagesanzeiger.ch watson.ch cnn.com edition.cnn.com us.cnn.com international.cnn.com cnnespanol.cnn.com cnn.it bbc.com bbc.co.uk reuters.com apnews.com theguardian.com nytimes.com washingtonpost.com wsj.com bloomberg.com foxnews.com nbcnews.com cbsnews.com abcnews.go.com cnbc.com politico.com politico.eu euronews.com de.euronews.com aljazeera.com news.sky.com news.google.com news.yahoo.com",
 "amazon.de amazon.at amazon.com ebay.at ebay.de ebay.com willhaben.at etsy.com zalando.at zalando.de aboutyou.at aboutyou.de temu.com shein.com aliexpress.com mediamarkt.at mediamarkt.de saturn.de otto.de universal.at geizhals.at geizhals.de idealo.at idealo.de vinted.at vinted.de nike.com adidas.at hm.com zara.com asos.com mydealz.de preisjaeger.at shopee.com",
 "netflix.com primevideo.com disneyplus.com max.com hbomax.com paramountplus.com joyn.at joyn.de rtlplus.com plus.rtl.de tv.apple.com hulu.com crunchyroll.com pluto.tv rakuten.tv sky.at sky.de wowtv.de dazn.com zattoo.com waipu.tv ardmediathek.de zdf.de dailymotion.com kick.com rumble.com",
 "steampowered.com store.steampowered.com steamcommunity.com steamgames.com epicgames.com store.epicgames.com fortnite.com riotgames.com playvalorant.com leagueoflegends.com minecraft.net minecraftservices.com roblox.com gog.com battle.net blizzard.com ubisoft.com ea.com rockstargames.com play.geforcenow.com luna.amazon.com playstation.com store.playstation.com chess.com lichess.org poki.com crazygames.com spiele.de spielaffe.de y8.com friv.com miniclip.com itch.io coolmathgames.com geoguessr.com slither.io agar.io keygames.com kizi.com gamesgames.com gameforge.com ign.com gamestar.de gamespot.com pcgamer.com op.gg tracker.gg",
 "tipico.at tipico.de bet365.com bwin.com bwin.at win2day.at stake.com bet-at-home.com unibet.com pokerstars.com pokerstars.at interwetten.com admiral.at admiralbet.at tipp3.at betano.at betway.com betfair.com betclic.com",
 "kkplants.com grower.ch grower.de grower.at zamnesia.com royalqueenseeds.com royalqueenseeds.de sensiseeds.com leafly.com leafly.de weedmaps.com hanfjournal.de cannabis.info growdiaries.com growmart.de hanf-magazin.com",
 "tinder.com bumble.com hinge.co badoo.com okcupid.com lovoo.com parship.de parship.at grindr.com finya.de happn.com"

};
#include "catalog.h"
static int legacy71,upgrade71;
static unsigned pauseKind; // 1 = YouTube, 2 = full break
static int emitname(const char*d,int addwww){
 int mute=pauseKind==2;
 if(pauseKind==1){
 const char *r=legacy71?sites[2]:catalog[2];
 while(*r){int j=0;while(r[j]&&r[j]!=' '&&r[j]==d[j])j++;
 if(!d[j]&&(!r[j]||r[j]==' '))mute=1;
 while(*r&&*r!=' ')r++;
 if(*r)r++;
 }
 }
 for(int j=0;j<=addwww;j++)for(int k=0;k<2;k++)
 if((mute&&!append("# "))||!append(k?"::1 ":"127.0.0.1 ")||(j&&!append("www."))||!append(d)||!append("\r\n"))return 0;
 return 1;
}
#include "directory.h"
static int oldBlock,legacyShop;
static const char shopExtra[]="zalando.ch zalando.com zalando.fr zalando.it zalando.es zalando.nl zalando.be zalando.pl zalando.cz zalando.co.uk zalando.ie zalando.se zalando.dk zalando.no zalando.fi zalando-lounge.at zalando-lounge.de zalando-lounge.ch lounge.zalando.at lounge.zalando.de lounge.zalando.ch m.zalando.at m.zalando.de m.zalando.ch";
static int emitgroups(void){
 for(int g=0;g<GROUPS;g++)if(chosen&(1u<<g)){
 char id[4]={'A'+g,13,10,0};
 if(!append("# preset ")||!append(id))return 0;
 for(int part=0;part<1+legacy71*((g==8&&!oldBlock)+(g==10&&!legacyShop));part++){
 const char *s=!legacy71?catalog[g]:part?(g==10?shopExtra:directoryHosts):sites[g];
 while(*s){
 char d[254];int n=0;
 while(*s&&*s!=' '){if(n>=253)return 0;d[n++]=*s++;}
 d[n]=0;
 int dots=0;for(int z=0;z<n;z++)dots+=d[z]=='.';
 if(!domain(d)||!emitname(d,g!=9||dots==1||match(d,"bbc.co.uk")))return 0;
 if(*s)s++;
 }
 }
 }
 return 1;
}
static void syncboxes(void){
 for(int i=0;i<GROUPS;i++)if(boxes[i])InvalidateRect(boxes[i],0,0);
 if(allSocial)InvalidateRect(allSocial,0,0);
}
static void toggle(int id){
 if(id==71||id==72)chosen^=1u<<(id-55);
 else if(id==41)chosen=(1u<<GROUPS)-1;
 else if(id==49||id==56)chosen^=1u<<(id==49?14:15);
 else if(id>=42&&id<=45)chosen^=1u<<(id-32);
 else if(id==40)chosen^=1u<<9;
 else if(id==39)chosen=(chosen&SOCIAL)==SOCIAL?chosen&~SOCIAL:chosen|SOCIAL;
 else if(id>=30&&id<39)chosen^=1u<<(id-30);
 syncboxes();
}
