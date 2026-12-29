// Fixed data sources, never executable content. Updates stay in this profile.
const sources=['porn','gambling'],DAY=86400000;
let feeds=[],feedBusy=false,feedRevision=0,applied='',report='';
const never=['google.com','google.at','google.de','youtube.com','youtu.be','googlevideo.com','microsoft.com','live.com','github.com','github.io','blocklistproject.github.io','spengergasse.at','netacad.com','cisco.com','w3schools.com','mozilla.org','chatgpt.com','openai.com','geogebra.org','desmos.com','moodle.org','localhost','co.uk','com.au','co.at','com.br'];
function parseFeed(body,old=0){
 if(!body||body.length>40000000)throw Error('size');
 const rows=new Set();let invalid=0;
 for(let line of body.split('\n')){
  let d=line.trim().toLowerCase();
  if(!d||d[0]==='#'||d[0]==='!')continue;
  d=d.replace(/^(0\.0\.0\.0|127\.0\.0\.1)\s+/,'').replace(/^www\./,'');
  if(d.length>253||!/^([a-z0-9](?:[a-z0-9-]{0,61}[a-z0-9])?\.)+[a-z]{2,63}$/.test(d)){invalid++;continue}
  if(never.some(n=>n===d||n.endsWith('.'+d)||d.endsWith('.'+n)))continue;
  rows.add(d);
 }
 if(rows.size<100||rows.size>1200000||invalid>rows.size*.05||rows.size<old*.5)throw Error('invalid list');
 return Array.from(rows);
}
async function installFeeds(){
 const s=state;
 const mask=s.breakTime||s.off?0:s.focus?3:(s.adult?1:0)|(s.gambling?2:0);
 const key=mask+':'+feedRevision;
 if(key===applied&&!feedFault)return;
 const dnr=chrome.declarativeNetRequest;
 const existing=await dnr.getSessionRules();
 const removeRuleIds=existing.map(r=>r.id).filter(id=>id>=5000&&id<8000);
 const addRules=[];
 let count=0;
 for(let j=0;j<2;j++){
  const list=feeds[j]?.rows||[];
  if(!(mask&(1<<j)))continue;
  count+=list.length;
  for(let i=0;i<list.length;i+=1500)addRules.push({id:5000+addRules.length,priority:1,action:{type:'block'},condition:{requestDomains:list.slice(i,i+1500),resourceTypes:['main_frame','sub_frame']}});
 }
 if(s!==state)return;
 if(removeRuleIds.length||addRules.length)await dnr.updateSessionRules({removeRuleIds,addRules});
 applied=key;report=' · '+count.toLocaleString()+(s.de?' Zusatzregeln':' extra rules');
}
let feedQueue=Promise.resolve(),feedFault=false;
function refreshRules(){
 feedQueue=feedQueue.then(installFeeds).then(()=>{feedFault=false;status()}).catch(()=>{feedFault=true;report=' · List error';status()});
 return feedQueue;
}
let feedSummary='';
async function updateFeeds(force=false){
 if(feedBusy)return;
 feedBusy=true;
 try{
  if(!feeds.length){
   const saved=await chrome.storage.local.get(sources);
   feeds=sources.map(n=>saved[n]||null);feedRevision++;await refreshRules();
  }
  let errors=0;
  for(let i=0;i<sources.length;i++){
   const name=sources[i];
   if(!force&&feeds[i]&&Date.now()-feeds[i].date<DAY-600000)continue;
   try{
    const url='https://blocklistproject.github.io/Lists/alt-version/'+name+'-nl.txt';
    const res=await fetch(url,{cache:'no-cache',credentials:'omit',redirect:'error',referrerPolicy:'no-referrer',signal:AbortSignal.timeout(60000)});
    if(!res.ok||Number(res.headers.get('content-length'))>40000000)throw Error('HTTP');
    const rows=parseFeed(await res.text(),feeds[i]?.rows.length);
    const fresh={date:Date.now(),rows};
    await chrome.storage.local.set({[name]:fresh});
    feeds[i]=fresh;feedRevision++;
   }catch{errors++}
  }
  feedSummary=errors?' · Update unavailable':feeds.every(Boolean)?' · '+new Date(Math.min(...feeds.map(f=>f.date))).toLocaleDateString():'';
  await refreshRules();status();
 }catch{feedFault=true;status()}finally{feedBusy=false}
}
