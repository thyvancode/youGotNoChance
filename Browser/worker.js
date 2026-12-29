// Local only. Tab URLs never go to StudyLink or into persistent storage.
let link, state={focus:false,allow:[]}, connected=false, revision=0, queue=Promise.resolve();
let networkError=false;
const youtube=['youtube.com','youtu.be','youtube-nocookie.com','youtubekids.com'];
const belongs=(h,d)=>h===d||h.endsWith('.'+d);
function blocked(s,h){
 const hit=d=>d.startsWith('.')?h===d.slice(1):belongs(h,d);
 return s.deny?.some(hit)||!!(s.focus&&!s.allow.some(hit)&&
   (!s.research||!Array.isArray(s.filters)||s.filters.some(hit)));
}
importScripts('lists.js');
function status(){
 const badge=!connected?'?':(networkError||feedFault)?'!':state.off?'OFF':state.breakTime?'FREE':state.focus?'ON':'';
 chrome.action.setBadgeText({text:badge});
 chrome.action.setBadgeBackgroundColor({color:!connected||networkError?'#ab551d':state.breakTime?'#117354':'#3249c3'});
 chrome.action.setTitle({title:(!connected?'Desktop link unavailable':networkError?'Video rule update failed':
  state.off?'Turn off · Alles frei / All access':state.breakTime?'Pit Stop · Freizeit / Free time':state.focus?'Study filter active':'Connected')+report+feedSummary});
}
async function mediaRule(s){
 const addRules=[];
 if(blocked(s,'www.youtube.com')){
  addRules.push({id:73,priority:1,action:{type:'block'},condition:{
   initiatorDomains:youtube,requestDomains:['googlevideo.com'],
   resourceTypes:['media','xmlhttprequest','other'] }});
 }
 await chrome.declarativeNetRequest.updateSessionRules({removeRuleIds:[73],addRules});
}
// Only retry confirmed top-level error pages. Never reload a working document.
const failures=new Map();
const recoverable=['youtube.com','youtu.be','youtubekids.com','orf.at','ndr.de','twitch.tv'];
function eligible(url){
 try{const u=new URL(url);return ['http:','https:'].includes(u.protocol)&&recoverable.some(d=>belongs(u.hostname,d))}catch{return false}
}
chrome.webNavigation.onErrorOccurred.addListener(e=>{
 if(e.frameId===0&&eligible(e.url)&&/^net::ERR_(BLOCKED_BY_(ADMINISTRATOR|CLIENT)|NAME_NOT_RESOLVED|CONNECTION_(REFUSED|RESET|CLOSED)|ADDRESS_UNREACHABLE)$/.test(e.error))
  failures.set(e.tabId,e.url);
},{url:recoverable.map(hostSuffix=>({hostSuffix}))});
chrome.webNavigation.onCommitted.addListener(e=>{if(e.frameId===0)failures.delete(e.tabId)});
chrome.tabs.onRemoved.addListener(id=>failures.delete(id));
function recover(tab,before,rev,step=0){
 const delays=[750,2500,6000,13000,25000,45000];
 if(step>=delays.length||rev!==revision||!tab.url||tab.discarded)return;
 let url;try{url=new URL(tab.url)}catch{return}
 if(!eligible(tab.url)||!blocked(before,url.hostname)||blocked(state,url.hostname))return;
 setTimeout(async()=>{
  try{
   if(rev!==revision||!connected||!state.breakTime)return;
   const frame=await chrome.webNavigation.getFrame({tabId:tab.id,frameId:0});
   const current=await chrome.tabs.get(tab.id);
   if(rev!==revision||!state.breakTime||current.url!==tab.url||current.pendingUrl||current.discarded)return;
   if(current.status==='loading'){recover(tab,before,rev,step+1);return}
   if((!frame?.errorOccurred&&failures.get(tab.id)!==tab.url)||!connected||current.status!=='complete')return;
   await chrome.tabs.reload(tab.id,{bypassCache:true});
   recover(tab,before,rev,step+1);
  }catch{/* closed or inaccessible tab */}
 },delays[step]);
}
async function deliver(s,previous,rev){
 if(rev!==revision)return;
 const tabs=await chrome.tabs.query({});
 if(rev!==revision)return;
 for(const t of tabs){
  chrome.tabs.sendMessage(t.id,{state:s}).catch(()=>{});
  if(s.breakTime&&!previous.breakTime)recover(t,previous,rev);
 }
}
function connect(){
 if(link)return;
 let sent=false;
 link=chrome.runtime.connectNative('app.yougotnochance.study');
 link.onMessage.addListener(msg=>{
  if(!msg||typeof msg.focus!=='boolean'||!Array.isArray(msg.allow)||
    ![msg.allow,msg.deny??[],msg.filters??[]].every(a=>Array.isArray(a)&&a.every(x=>typeof x==='string')))return;
  connected=true;
  if(sent&&!feedFault&&!networkError&&JSON.stringify(msg)===JSON.stringify(state))return;
  sent=true;
  const previous=state,rev=++revision;
  state=msg;
  chrome.storage.session.set({state});
  if(!msg.breakTime)deliver(msg,previous,rev).catch(()=>{});
  queue=queue.then(async()=>{
   if(rev!==revision)return;
   try{await mediaRule(msg);await refreshRules();networkError=false}catch{networkError=true}
   if(rev!==revision)return;
   status();
   if(msg.breakTime)await deliver(msg,previous,rev);
  }).catch(()=>{networkError=true;status()});
 });
 link.onDisconnect.addListener(()=>{
  void chrome.runtime.lastError;
  link=null;connected=false;status();
  setTimeout(connect,2500);
  chrome.alarms.create('reconnect',{delayInMinutes:1});
 });
}
chrome.runtime.onMessage.addListener((req,sender,reply)=>{
 if(req==='rules'&&sender.id===chrome.runtime.id)reply(state);
});
chrome.alarms.onAlarm.addListener(a=>{connect();if(a.name==='daily-lists')updateFeeds()});
chrome.alarms.get('daily-lists').then(a=>{if(!a)chrome.alarms.create('daily-lists',{periodInMinutes:360})});
chrome.action.onClicked.addListener(connect);
chrome.storage.session.get('state').then(saved=>{if(saved.state&&!revision)state=saved.state;status();connect();updateFeeds()});
