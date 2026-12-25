import sys,pickle,struct,bisect
import bmsimg as M
F=M.F if hasattr(M,'F') else sorted(M.funcs)
def fo(a): return F[bisect.bisect_right(F,a)-1]
def dis(s,mx=400):
    i=bisect.bisect_right(F,s); e=F[i] if i<len(F) else M.E; k=0
    print(f'\n### {s:#x} callers',[hex(fo(c)) for c in sorted(M.calls.get(s,()))][:8])
    for a in sorted(q for q in M.ins if s<=q<e):
        x=M.ins[a]; c=''
        if a in M.lit:
            v=M.lit[a]; c=f' ; ={v:#x}'
            if 0x3a000000<v<0x4c000000: c+=f' f={struct.unpack("<f",struct.pack("<I",v))[0]:g}'
        print(f'{a:x} {x.mnemonic} {x.op_str}{c}'); k+=1
        if k>=mx: print('...'); break
if __name__=='__main__':
    for a in sys.argv[1:]:
        s,_,m=a.partition(':'); dis(int(s,16),int(m or 400))
