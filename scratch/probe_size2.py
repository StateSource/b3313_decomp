import json, sys, struct
sys.path.insert(0, r'D:\b3313_102_decomp')
from tools.rom import Rom
r = Rom()
idx=json.load(open(r'D:\b3313_102_decomp\out\index.json',encoding='utf-8'))
def ok(p):
    f=struct.unpack_from('>6h3bB', r.data[p:p+16])
    if f[9]!=0xFF or f[3]!=0: return False
    n2=f[6]*f[6]+f[7]*f[7]+f[8]*f[8]
    return 15000<=n2<=16600
seen={}
for c in idx['courses']:
    for a in c['areas']:
        p=a['collision']
        if p not in seen: seen[p]=(c['dir'],a['area'],a.get('collisionEnd'))
clean=[]; part=[]; none=[]
for p,(d,aid,end) in sorted(seen.items()):
    if not end: end=p+0x8000
    w=end-p; n=0; q=p
    while q+16<=end and ok(q): n+=1; q+=16
    if n>0 and n*16==w: clean.append((d,aid,p,n,w))
    elif n>=4: part.append((d,aid,p,n,w))
    else: none.append((d,aid,p,n,w))
print('clean',len(clean),'recs',sum(x[3] for x in clean),'bytes',sum(x[4] for x in clean))
print('part>=4',len(part),'recs',sum(x[3] for x in part))
print('none',len(none))
for x in clean[:12]: print('C',x)
for x in sorted(part,key=lambda x:-x[3])[:12]: print('P',x)
