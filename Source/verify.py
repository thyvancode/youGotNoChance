from pathlib import Path
import base64,hashlib,json,struct,xml.etree.ElementTree as ET
def inspect(path,admin=False):
 data=Path(path).read_bytes()
 def rd(fmt,o):return struct.unpack_from('<'+fmt,data,o)
 pe,=rd('I',60)
 assert data[pe:pe+4]==b'PE\0\0' and rd('H',pe+4)[0]==0x8664
 opt=pe+24
 checksum,=rd('I',opt+64)
 words=data[:opt+64]+bytes(4)+data[opt+68:]
 ck=sum(i[0] for i in struct.iter_unpack('<H',words))
 while ck>>16:ck=(ck&0xffff)+(ck>>16)
 assert ck+len(data)==checksum
 ep,=rd('I',opt+16)
 rva,size=rd('II',opt+128)
 section=opt+rd('H',pe+20)[0]
 start=None;entry=False
 for i in range(rd('H',pe+6)[0]):
  off=section+i*40
  name,vs,r,rs,rp=rd('8sIIII',off)
  assert rp+rs<=len(data)
  if r<=ep<r+min(vs,rs) and rd('I',off+36)[0]&0x20000000:entry=True
  if rva==r:start=rp
 assert entry and start
 def tree(offset):
  d={}
  for i in range(rd('H',start+offset+14)[0]):
   key,index=rd('II',start+offset+16+8*i)
   if index>>31:d[key]=tree(index&0x7fffffff)
   else:
    p,n=rd('II',start+index)
    assert 0<=p-rva<=size-n
    d[key]=data[start+p-rva:start+p-rva+n]
  return d
 resources=tree(0)
 root=ET.fromstring(resources[24][1][0])
 assert root.find('.//{*}requestedExecutionLevel').attrib['level']==('requireAdministrator' if admin else 'asInvoker')
 assert len(resources[3])==10
 for i,n in enumerate([16,20,24,32,40,48,64,96,128,256]):
  assert resources[3][i+1][0]==Path(f'app-icons/{n}.png').read_bytes()
  if n in [16,32,48,128]:assert Path(f'../Browser/focus{n}.png').read_bytes()==resources[3][i+1][0]
 print(path,'valid x64 PE checksum, entry, resources, manifest')
 return resources
inspect('../yougotnochance.exe',True)
inspect('../StudyLink.exe')
payload=inspect('../../yougotnochance-8.2-Setup.exe')[10]
for i,f in enumerate(['yougotnochance.exe','StudyLink.exe','host.json','Browser/manifest.json','Browser/filter.js','Browser/worker.js','Guide.txt','Browser/lists.js','Browser/focus16.png','Browser/focus32.png','Browser/focus48.png','Browser/focus128.png']):
 assert payload[101+i][0]==Path('../'+f).read_bytes(),f
mf=json.loads(Path('../Browser/manifest.json').read_text())
ident=hashlib.sha256(base64.b64decode(mf['key'])).hexdigest()[:32].translate(str.maketrans('0123456789abcdef','abcdefghijklmnop'))
assert json.loads(Path('../host.json').read_text())['allowed_origins']==['chrome-extension://'+ident+'/']
print('All 12 embedded files equal originals. Browser extension ID matches the native manifest.')
