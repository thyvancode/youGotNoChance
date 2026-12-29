import subprocess as s, struct as b, sys
if len(sys.argv)==1:
 for target in ['app','bridge','setup']:s.run([sys.executable,'build.py',target],check=True)
 sys.exit(0)
target=sys.argv[1]
output={'app':'../yougotnochance.exe','bridge':'../StudyLink.exe','setup':'../../yougotnochance-8.2-Setup.exe'}[target]
def run(a):s.run(a.split(),check=True)
run('gcc -Os -mabi=ms -mno-red-zone -maccumulate-outgoing-args -fshort-wchar -fno-stack-protector -fno-asynchronous-unwind-tables -fno-ident -fno-jump-tables -ffreestanding -fpie -c '+target+'.c -o app.o')
f=open('app.o','rb').read()
def u(fmt,i):return b.unpack_from('<'+fmt,f,i)
def p(fmt,*a):return b.pack('<'+fmt,*a)
off,=u('Q',40)
n,nm=u('HH',60)
S=[u('IIQQQQIIQQ',off+64*i) for i in range(n)]
def data(i):return f[S[i][4]:][:S[i][5]]
def st(i,j):return data(i)[j:].split(b'\0')[0]
names=[st(nm,x[0]) for x in S]
ids=[i for i,x in enumerate(S) if x[2]&2 and x[5]]
si=names.index(b'.symtab')
syms=[];strings=b''
for j in range(0,S[si][5],24):
 a,t,_,sec,v,_=u('IBBHQQ',S[si][4]+j)
 name=st(S[si][6],a) or ('sym%d'%j).encode()
 syms.append(p('IIIhHBB',0,4+len(strings),v,ids.index(sec)+1 if sec in ids else -1 if sec else 0,0,2 if t>>4 else 3,0))
 strings+=name+b'\0'
head=b'';body=b'';base=20+40*len(ids)
for i in ids:
 x=S[i];buf=bytearray(data(i));rel=b''
 for r in S:
  if r[1]==4 and r[7]==i:
   for k in range(0,r[5],24):
    pos,info,add=u('QQq',r[4]+k)
    assert info&0xffffffff in [2,4]
    buf[pos:pos+4]=p('i',add+4)
    rel+=p('IIH',pos,info>>32,4)
 bs=x[1]==8
 if bs:buf=bytearray(x[5])
 flag=0xc0000080 if bs else 0x60000020 if x[2]&4 else 0xc0000040 if x[2]&1 else 0x40000040
 loc=base+len(body)
 head+=p('8sIIIIIIHHI',('s%d'%i).encode(),0,0,len(buf),0 if bs else loc,loc+len(buf) if rel else 0,0,len(rel)//10,0,flag|0x00600000)
 if not bs:body+=buf+rel
open('app.obj','wb').write(p('HHIIIHH',0x8664,len(ids),0,base+len(body),len(syms),0,0)+head+body+b''.join(syms)+p('I',len(strings)+4)+strings)
libs=[]
for line in open('imports'):
 dll,*func=line.split()
 open('stub.s','w').write(''.join('.globl '+a+'\n'+a+': ret\n' for a in func))
 run('as stub.s -o stub.o')
 run('objcopy -O pe-x86-64 stub.o stub.obj')
 open('stub.def','w').write('LIBRARY '+dll+'.dll\nEXPORTS\n'+'\n'.join(func))
 run('ld -mi386pep --dll -o '+dll+'.dll --out-implib '+dll+'.a stub.def stub.obj')
 libs.append(dll+'.a')
run('python3 icons.py '+target)
run('ld -mi386pep --subsystem '+('console' if target=='bridge' else 'windows')+' -e start -s -o '+output+' app.obj icons.obj '+' '.join(libs))
