import struct,re,collections,pickle
from capstone import *
from capstone.arm import *
import os
P=os.environ.get('IMG') or os.path.join(os.path.dirname(os.path.abspath(__file__)),'../firmware/bms/KSS16+A_v191_id853.bin'); B=int(os.environ.get('BASE','0x8003000'),16)
b=open(P,'rb').read(); E=B+len(b)
u4=lambda a:struct.unpack_from('<I',b,a-B)[0]
md=Cs(CS_ARCH_ARM,CS_MODE_THUMB|CS_MODE_MCLASS); md.detail=True
# recursive descent
ins={}; funcs=set(); calls=collections.defaultdict(set); lit={}; data=set()
work=[]
n=0
vec=[]
for i in range(1,120):
    v=u4(B+4*i)
    if v and not(B<=v<E and v&1): break
    vec.append((i,v)); 
    if v: work.append(v&~1); funcs.add(v&~1)
def run():
    while work:
        a=work.pop()
        while B<=a<E and a not in ins:
            x=next(md.disasm(b[a-B:a-B+4],a),None)
            if x is None: break
            ins[a]=x; m=x.mnemonic; nx=a+x.size
            if m.startswith('ldr') and '[pc' in x.op_str:
                try:
                    t=((a+4)&~3)+x.operands[1].mem.disp
                    if B<=t<E-3: lit[a]=u4(t)
                except Exception: pass
            if m=='bl': t=x.operands[0].imm; funcs.add(t); calls[t].add(a); work.append(t)
            elif m in('b','b.w'): work.append(x.operands[0].imm); break
            elif m in('cbz','cbnz'): work.append(x.operands[1].imm)
            elif re.match(r'b(eq|ne|cs|cc|hs|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)',m): work.append(x.operands[0].imm)
            elif m in('tbb','tbh'):
                p=ins.get(max((q for q in ins if q<a),default=0)); sz=1 if m=='tbb' else 2; k=0; lim=10**9
                while k<256:
                    o=nx+k*sz
                    if o>=lim or o>=E-1: break
                    v=b[o-B] if sz==1 else struct.unpack_from('<H',b,o-B)[0]
                    t=nx+2*v
                    if v==0 or t<=o: break
                    lim=min(lim,t); work.append(t); k+=1
                break
            elif m=='bx' or (m.startswith('pop') and 'pc' in x.op_str) or (m.startswith('ldr') and x.op_str.startswith('pc')) or m=='udf': break
            a=nx
run()
# add literal function pointers & push prologues
for r in range(4):
    for v in list(lit.values())+[u4(a) for a in range(B,E-3,4)]:
        if v&1 and B<v<E and (v&~1) not in ins:
            x=next(md.disasm(b[v-1-B:v+3-B],v-1),None)
            if x and x.mnemonic.startswith('push'): work.append(v&~1); funcs.add(v&~1)
    run()
for v in list(lit.values()):
    if v&1 and B<v<E:
        funcs.add(v&~1); work.append(v&~1)
run()
cov=sum(x.size for x in ins.values())
if __name__=='__main__':
    print('code bytes',cov,'of',len(b),'funcs',len(funcs))
    h=collections.Counter(v for _,v in vec); d=h.most_common(1)[0][0]; print('vectors',len(vec),'default',hex(d)); print([(i-16,hex(v)) for i,v in vec if v and v!=d])
    F=sorted(funcs); import bisect
    fo=lambda a:F[bisect.bisect_right(F,a)-1]
    per=collections.defaultdict(set)
    for a,v in lit.items():
        if 0x40000000<=v<0x60000000 or v>=0xE0000000 and v<0xE0100000: per[v&~0x3ff].add(hex(fo(a)))
    for p in sorted(per): print(hex(p),len(per[p]),sorted(per[p])[:8])
    print('--strings')
    for m in re.finditer(rb'[\x20-\x7e]{4,}(?=\x00)',b):
        a=B+m.start(); refs=[hex(q) for q,v in lit.items() if v==a]
        adr=[hex(q) for q,x in ins.items() if x.mnemonic in('adr','adr.w') and ((q+4)&~3)+x.operands[1].imm==a]
        if refs or adr or re.search(rb'[A-Za-z]{4}|%|\*\*',m[0]): print(hex(a),m[0].decode(),'lit',refs[:4],'adr',adr[:4])
