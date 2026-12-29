const fs=require('node:fs'),vm=require('node:vm'),assert=require('node:assert/strict');
let onError,onCommit;let sent=[],reply,receive,disconnect,init,badge,rules=[],timers=[],reloaded=[],broken=new Set([1,3,4]);
const tabs=['www.youtube.com','m.youtube.com','www.netacad.com','www.orf.at'].map((host,i)=>({id:i+1,status:'complete',url:'https://'+host+'/'}));
const on=fn=>({addListener:fn});
const chrome={runtime:{id:'local',onMessage:on(f=>reply=f),connectNative:id=>{
 assert.equal(id,'app.yougotnochance.study');return {onMessage:on(f=>receive=f),onDisconnect:on(f=>disconnect=f)}}},
 storage:{local:{get:async()=>({}),set:async()=>{}},session:{get:async()=>({}),set:()=>{}}},
 declarativeNetRequest:{getSessionRules:async()=>[],updateSessionRules:async({addRules,removeRuleIds})=>{assert.equal(removeRuleIds[0],73);rules=addRules}},
 webNavigation:{onErrorOccurred:on(f=>onError=f),onCommitted:on(f=>onCommit=f),getFrame:async({tabId})=>({errorOccurred:broken.has(tabId)})},
 tabs:{onRemoved:on(()=>{}),query:async()=>tabs,get:async id=>tabs[id-1],reload:async id=>reloaded.push(id),sendMessage:async(id,data)=>sent.push([id,data])},
 alarms:{get:async()=>null,onAlarm:on(()=>{}),create:()=>{}},
 action:{setBadgeText:x=>badge=x.text,setBadgeBackgroundColor:()=>{},setTitle:()=>{},onClicked:on(f=>init=f)}};
vm.runInNewContext(fs.readFileSync('../Browser/worker.js','utf8').replace("importScripts('lists.js');",fs.readFileSync('../Browser/lists.js','utf8')),{chrome,URL,setTimeout:f=>timers.push(f)});
const flush=()=>new Promise(resolve=>setImmediate(resolve));
async function runTimers(){for(const f of timers.splice(0))await f();await flush()}
(async()=>{
 await flush();
 const study={focus:true,deny:['youtube.com','orf.at'],allow:['netacad.com'],research:true,filters:['youtube.com']};
 const rest={focus:false,breakTime:true,allow:[],deny:[]};
 receive(study);await flush();assert.equal(sent.length,4);assert.equal(badge,'ON');
 assert.equal(rules[0].condition.requestDomains[0],'googlevideo.com');
 reply('rules',{id:'local'},r=>assert.equal(r,study));
 broken.delete(1);onError({frameId:0,tabId:1,url:tabs[0].url,error:'net::ERR_BLOCKED_BY_ADMINISTRATOR'});
 receive(rest);await flush();assert.equal(sent.length,8);assert.equal(badge,'FREE');assert.equal(rules.length,0);
 await runTimers();assert.deepEqual(reloaded,[1,4]);onCommit({frameId:0,tabId:1});
 await runTimers();assert.deepEqual(reloaded,[1,4,4]);
 receive(study);await flush();await runTimers();assert.equal(reloaded.length,3);assert.equal(rules.length,1);
 receive(rest);await flush();tabs[3]={...tabs[3],url:'https://study.example/'};await runTimers();assert.equal(reloaded.length,3);
 receive(study);receive(rest);receive(study);await flush();assert.equal(badge,'ON');assert.equal(rules.length,1);
 receive({...rest,off:true});await flush();assert.equal(badge,'OFF');assert.equal(rules.length,0);
 receive(study);await flush();assert.equal(badge,'ON');assert.equal(rules.length,1);
 disconnect();assert.equal(badge,'?');init();console.log('Simulated Pit Stop transitions, streaming rules, failed-tab recovery and cancellation passed');
})()
