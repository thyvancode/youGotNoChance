const vm=require('node:vm'),fs=require('node:fs'),assert=require('node:assert/strict');
let rules=[],saved={},ok=true,read=0;
const chrome={storage:{local:{get:async()=>saved,set:async x=>Object.assign(saved,x)}},
 declarativeNetRequest:{getSessionRules:async()=>rules,updateSessionRules:async({addRules,removeRuleIds})=>{
  rules=rules.filter(r=>!removeRuleIds.includes(r.id)).concat(addRules);
 }}};
const env={chrome,AbortSignal,state:{focus:true},status(){},fetch:async(url)=>{
 read++;return {ok,headers:{get:()=>null},text:async()=>Array.from({length:3001},(_,i)=>'d'+i+'.example').join('\n')+'\nwww.d1.example\ngoogle.com\nnetacad.com\n'};}};
vm.createContext(env);
vm.runInContext(fs.readFileSync('../Browser/lists.js','utf8'),env);
(async()=>{
 await env.updateFeeds();assert.equal(rules.length,6);assert.equal(saved.porn.rows.length,3001);
 await env.updateFeeds();assert.equal(read,2);
 ok=false;await env.updateFeeds(true);assert.equal(rules.length,6);
 assert.throws(()=>env.parseFeed('<html>'));
 for(const [state,n] of [[{adult:true},3],[{gambling:true},3],[{focus:true,breakTime:true},0],[{focus:true},6],[{off:true},0],[{},0]]){
 env.state=state;await env.refreshRules();assert.equal(rules.length,n)}
 console.log('Simulated feed validation, cache, failure recovery and mode switching passed');
})()
