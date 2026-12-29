const assert=require('node:assert/strict'),vm=require('node:vm'),fs=require('node:fs');
const listeners={},body={inert:false,dataset:{}};
class Media{pause(){this.paused=true}}
const player=new Media();player.paused=false;
let visible=false;
const doc={body, documentElement:{append(el){visible=true;el.isConnected=true}},
 addEventListener(name,fn){listeners[name]=fn},
 querySelectorAll(){return [player]},
 createElement(){return {style:{},setAttribute(){},matches(){return true},attachShadow(){return {append(){}}},remove(){visible=false}}}};
const window={addEventListener(){}};window.top=window;
const location={hostname:'www.youtube.com'};
const env={window,document:doc,location,HTMLMediaElement:Media,chrome:{runtime:{onMessage:{addListener(cb){listeners.update=cb}},sendMessage(){return Promise.resolve()}}},setInterval(){},clearInterval(){}};
vm.runInNewContext(fs.readFileSync('../Browser/filter.js','utf8'),env);
function send(focus,allow=[],deny=[]){listeners.update({state:{focus,allow,deny}})}
send(true,['chatgpt.com']);assert(player.paused&&visible&&body.inert);
player.paused=false;listeners.play({target:player});assert(player.paused);
send(false);assert(!visible&&!body.inert);
send(true,['youtube.com']);assert(!visible);
location.hostname='evil-youtube.com';send(true,['youtube.com']);assert(visible);
location.hostname='shop.zalando.ch';send(false,[],['zalando.ch']);assert(visible);
location.hostname='www.kkplants.com';send(true,['google.at']);assert(visible);
location.hostname='moodle.spengergasse.at';send(true,['spengergasse.at']);assert(!visible);
location.hostname='news.google.at';send(true,['.google.at']);assert(visible);
send(false);assert(!visible&&!body.inert);
function research(host,pathname='/'){location.hostname=host;location.pathname=pathname;listeners.update({state:{focus:true,research:true,allow:['netacad.com'],deny:['manual.example'],filters:['instagram.com','youtube.com','zalando.ch','google.com/fbx']}});return visible}
for (const h of ['unknown-math.example','networks.example','webdev.example','visualgo.net','www.google.com','theory.example','netacad.com'])assert(!research(h),h);
for(const h of ['www.instagram.com','youtube.com','www.zalando.ch','manual.example'])assert(research(h),h);
console.log('Simulated DOM, research and media checks passed');
let scheduled=[];env.setTimeout=f=>{scheduled.push(f);return scheduled.length};env.clearTimeout=()=>{};
location.hostname='www.youtube.com';location.pathname='/watch';location.href='https://www.youtube.com/watch?v=test';
let reloads=0;location.reload=()=>reloads++;
doc.hasFocus=()=>false;doc.querySelector=x=>x==='video'?player:null;
function startBreak(){listeners.update({state:{focus:false,allow:[],deny:[],breakTime:true}})}
function run(){scheduled.splice(0).forEach(f=>f())}
player.paused=false;player.currentTime=83;
research('www.youtube.com','/watch');assert(player.paused&&body.inert);
startBreak();run();assert(!visible&&!body.inert&&reloads===0&&player.currentTime===83);
research('www.youtube.com','/watch');player.error=true;startBreak();run();assert.equal(reloads,1);
research('www.youtube.com','/watch');startBreak();research('www.youtube.com','/watch');run();assert.equal(reloads,1);
console.log('Working videos preserved, failed player retried and blocked again');
