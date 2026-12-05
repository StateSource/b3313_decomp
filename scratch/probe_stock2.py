import json, os, sys
sys.path.insert(0, r'D:\b3313_102_decomp')
from tools.rom import Rom
r = Rom()

FORCE = {0x0004,0x000A,0x0028,0x0029,0x0033,0x003C,0x0045}
def parse(p, end, maxext=0x60):
    start=p; ntri=nvert=0; types={}
    while p+4<=end:
        t=r.u16(p); p+=2
        if t==0x42: return True,p-start,ntri,nvert,types
        if t==0x41: continue
        if t>maxext: return False,0,0,0,types
        n=r.u16(p); p+=2
        if n==0 or n>0x4000: return False,0,0,0,types
        if t==0x40: nvert+=n; step=3*n
        elif t==0x44: step=6*n
        elif t==0x43:
            # special objects: header 4 words then records; bail out (accept)
            return True,p-start,ntri,nvert,types
        else:
            ntri+=n; step=(3+(1 if t in FORCE else 0))*n
        p+=step
        if p>end: return False,0,0,0,types
    return False,0,0,0,types

idx=json.load(open(r'D:\b3313_102_decomp\out\index.json',encoding='utf-8'))
seen={}
for c in idx['courses']:
    for a in c['areas']:
        p=a['collision']
        if p not in seen: seen[p]=(c['dir'],a['area'],a.get('collisionEnd'))
best=[]
for p,(d,aid,end) in sorted(seen.items()):
    if not end: end=p+0x8000
    bb=None
    for off in range(0,64,2):
        ok,used,nt,nv,ty=parse(p+off,end)
        if ok and (bb is None or used>bb[1]):
            bb=(off,used,nt,nv,ty)
    best.append((d,aid,hex(p),end-p,bb))
hits=[x for x in best if x[4]]
print('windows',len(best),'with any stock-parse',len(hits))
for x in hits[:30]: print(x)
