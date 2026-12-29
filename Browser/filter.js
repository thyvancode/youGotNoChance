(()=>{
let state,blocked=false,cover,clock,previous;
let generation=0,repair=0;
function repairPlayer(){
 const host=location.hostname.toLowerCase();
 if(!topFrame||!(host==='youtube.com'||host==='www.youtube.com'||host==='m.youtube.com'))return;
 const href=location.href;
 if(!['/watch','/'].includes(location.pathname))return;
 repair=setTimeout(()=>{
  if(blocked||!state?.breakTime||location.href!==href||document.hasFocus()&&document.activeElement?.matches('input,textarea,[contenteditable]'))return;
  const video=document.querySelector('video');
  if(video&&!video.paused)return;
  // Do not reload a healthy paused player or a page containing draft text.
  if(document.querySelector('textarea,[contenteditable="true"]:not(:empty),[role="textbox"]:not(:empty)'))return;
  if(video?.error||document.querySelector('#movie_player.ytp-error, ytd-player-error-message-renderer, ytd-network-error-renderer'))location.reload();
 },1800);
}
const topFrame=window===window.top;
function pause(){
 if(!blocked)return;
 document.querySelectorAll('audio,video').forEach(el=>{if(!el.paused)el.pause()});
 if(document.pictureInPictureElement)document.exitPictureInPicture().catch(()=>{});
 if(document.fullscreenElement)document.exitFullscreen().catch(()=>{});
 if(!document.documentElement)return;
 if(!cover){
   cover=document.createElement('div');
   cover.setAttribute('popover','manual');
   cover.style.cssText='all:initial!important;position:fixed!important;inset:0!important;width:100vw!important;height:100vh!important;z-index:2147483647!important;display:grid!important;place-items:center!important;background:#f6f8fc!important;color:#1a2941!important;font:600 19px system-ui!important;text-align:center!important;';
   const shadow=cover.attachShadow({mode:'closed'});
   const message=document.createElement('div');
   message.textContent=state.de?'youGotNoChance  ·  Gesperrt':'youGotNoChance  ·  Blocked';
   shadow.append(message);
 }
 if(!cover.isConnected)document.documentElement.append(cover);
 if(cover.showPopover&&!cover.matches(':popover-open'))try{cover.showPopover()}catch{}
 if(topFrame&&document.body&&document.body!==previous){
   previous=document.body;
   if(!previous.inert){previous.inert=true;previous.dataset.ygnRestore='1'}
 }
}
function apply(next){
 const wasBlocked=blocked;
 state=next;
 const host=location.hostname.toLowerCase().replace(/\.$/,'');
 const matches=x=>x.startsWith('.')?host===x.slice(1):host===x||host.endsWith('.'+x);
 const hit=rule=>{
   const slash=rule.indexOf('/');
   return slash<0?matches(rule):matches(rule.slice(0,slash))&&location.pathname.startsWith(rule.slice(slash));
 };
 const forbidden=state.research===true&&Array.isArray(state.filters)?state.filters.some(hit):true;
 blocked=(state.focus&&forbidden&&!state.allow.some(matches))||!!state.deny?.some(matches);
 clearInterval(clock);
 if(blocked){if(repair)clearTimeout(repair);pause();clock=setInterval(pause,350)}
 else{
   if(cover)cover.remove();cover=null;
   if(previous?.dataset.ygnRestore){previous.inert=false;delete previous.dataset.ygnRestore}
   previous=null;
   if(wasBlocked&&next.breakTime)repairPlayer();
 }
}
for(const event of ['play','playing'])document.addEventListener(event,e=>{if(blocked&&e.target instanceof HTMLMediaElement)e.target.pause()},true);
chrome.runtime.onMessage.addListener(msg=>{if(msg.state){generation++;apply(msg.state)}});
function sync(){
 const id=++generation;
 try{chrome.runtime.sendMessage('rules').then(s=>{if(s&&id===generation)apply(s)}).catch(()=>{})}catch{}
}
window.addEventListener('pageshow',sync);
document.addEventListener('visibilitychange',()=>{if(!document.hidden)sync()});
sync();
})();
