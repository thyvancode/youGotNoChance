"""Offline DOM test of the actual extension script with a mock rules channel."""
from playwright.sync_api import sync_playwright
from pathlib import Path
import shutil
with sync_playwright() as pw:
 b=pw.chromium.launch(executable_path=shutil.which("chromium"),args=['--disable-background-networking'])
 p=b.new_page()
 p.route('**/*',lambda route:route.fulfill(body='<body><canvas width="50" height="50"></canvas><video muted playsinline></video></body>',content_type='text/html'))
 p.goto('https://video.example/')
 p.evaluate('''() => {
 window.chrome.runtime={onMessage:{addListener:fn=>window.update=fn}, sendMessage:async()=>({focus:false,allow:[]})};
 const v=document.querySelector('video'), c=document.querySelector('canvas');
 setInterval(()=>c.getContext("2d").fillRect(0,0,50,50),25);
 v.srcObject=c.captureStream(25);return v.play();
 }''')
 p.add_script_tag(path=str(Path('../Browser/filter.js').resolve()))
 assert p.evaluate("!document.querySelector('video').paused")
 p.evaluate("update({state:{focus:true,allow:['study.example']}})")
 assert p.evaluate("document.querySelector('video').paused&&document.body.inert&&!!document.querySelector(':popover-open')")
 p.evaluate("document.querySelector('video').play().catch(()=>{})")
 p.wait_for_timeout(450)
 assert p.evaluate("document.querySelector('video').paused")
 p.evaluate("update({state:{focus:true,allow:['video.example']}})")
 assert p.evaluate("!document.body.inert&&!document.querySelector(':popover-open')")
 p.evaluate("update({state:{focus:true,allow:['.example']}})")
 assert p.evaluate("document.body.inert")
 p.evaluate("update({state:{focus:false,allow:[]}})")
 assert p.evaluate("!document.body.inert&&!document.querySelector(':popover-open')")
 b.close()
 print('Chromium test passed: playing media, pause, replay prevention, exact host, allow, break')
