"""Build the Explorer and window icons from the same SVG.
The .rsrc object uses AMD64 IMAGE_REL_AMD64_ADDR32NB relocations.
"""
from pathlib import Path
import subprocess,struct,sys
def pack(fmt,*args):return struct.pack('<'+fmt,*args)
sizes=[16,20,24,32,40,48,64,96,128,256]
icons=[]
for n in sizes:
 if not Path(f'app-icons/{n}.png').exists() or sys.argv[1]=='app':
  subprocess.run(['inkscape','logo.svg','-w',str(n),'-o','icon.png'],check=True,stderr=subprocess.PIPE)
  Path('app-icons').mkdir(exist_ok=True)
  Path(f'app-icons/{n}.png').write_bytes(Path('icon.png').read_bytes())
 icons.append(Path(f'app-icons/{n}.png').read_bytes())
for n in [16,32,48,128]:
 Path(f'../Browser/focus{n}.png').write_bytes(Path(f'app-icons/{n}.png').read_bytes())
Path('icon.png').unlink(missing_ok=True)
header=pack('HHH',0,1,len(icons))
items=[pack('BBBBHHI',n%256,n%256,0,0,1,32,len(img)) for n,img in zip(sizes,icons)]
group=header+b''.join(e+pack('H',i+1) for i,e in enumerate(items))
offset=6+16*len(icons)
ico=bytearray(header)
for e,img in zip(items,icons):
 ico.extend(e+pack('I',offset))
 offset+=len(img)
Path('yougotnochance.ico').write_bytes(ico+b''.join(icons))
data=bytearray()
fix=[]
def reserve(n):
 i=len(data);data.extend(bytes(n));return i
def directory(entries):
 base=reserve(16+len(entries)*8)
 struct.pack_into('<H',data,base+14,len(entries))
 for j,(name,child) in enumerate(entries.items()):
  if isinstance(child,dict):loc=directory(child)|0x80000000
  else:
   loc=reserve(16);fix.append(loc)
   struct.pack_into('<II',data,loc,len(data),len(child))
   data.extend(child);reserve(-len(data)%4)
  struct.pack_into('<II',data,base+16+j*8,name,loc)
 return base
level="requireAdministrator" if sys.argv[1]=="app" else "asInvoker"
manifest=f'<?xml version="1.0" encoding="UTF-8" standalone="yes"?><assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0"><assemblyIdentity type="win32" name="yougotnochance.{sys.argv[1]}" processorArchitecture="amd64" version="8.2.0.0"/><trustInfo xmlns="urn:schemas-microsoft-com:asm.v3"><security><requestedPrivileges><requestedExecutionLevel level="{level}" uiAccess="false"/></requestedPrivileges></security></trustInfo></assembly>'
entries={3:{i+1:{0:img} for i,img in enumerate(icons)},14:{101:{0:group}},24:{1:{0:manifest.encode()}}}
if sys.argv[1]=="setup":
 names=['yougotnochance.exe','StudyLink.exe','host.json','Browser/manifest.json','Browser/filter.js','Browser/worker.js','Guide.txt','Browser/lists.js','Browser/focus16.png','Browser/focus32.png','Browser/focus48.png','Browser/focus128.png']
 entries[10]={101+i:{0:Path('../'+n).read_bytes()} for i,n in enumerate(names)}
directory(dict(sorted(entries.items())))
rel=b''.join(pack('IIH',k,0,3) for k in fix)
sym=pack('8sIhHBB',b'.rsrc',0,1,0,3,0)
obj=pack('HHIIIHH',0x8664,1,0,60+len(data)+len(rel),1,0,0)
obj+=pack('8sIIIIIIHHI',b'.rsrc',0,0,len(data),60,60+len(data),0,len(fix),0,0x40300040)
Path('icons.obj').write_bytes(obj+data+rel+sym+pack('I',4))
