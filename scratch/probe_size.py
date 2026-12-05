import json, os, sys, struct
sys.path.insert(0, r'D:\b3313_102_decomp')
from tools.rom import Rom
r = Rom()
idx=json.load(open(r'D:\b3313_102_decomp\out\index.json',encoding='utf-8'))
seen={}
for c in idx['courses']:
    for a in c['areas']:
        p=a['collision']
        if p not in seen: seen[p]=(c['dir'],a['area'],a.get('collisionEnd'))
def runlen(p,end):
    n=0
    while p+16<=end:
        f=struct.unpack_from('>6h3bB', r.data[p:p+16])
        if f[9]!=0xFF: break
        n2=f[5]*f[5]+f[6]*f[6]+f[7]*f[7]
        if not (15000<=n2<=16600): break
        n+=1; p+=16
    return n
tot=0; clean=0; cleanrec=0; part=0; partrec=0; none=0
for p,(d,aid,end) in sorted(seen.items()):
    if not end: end=p+0x8000
    w=end-p; n=runlen(p,end)
    if n*16==w and n>0: clean+=1; cleanrec+=n; tot+=w
    elif n>=8: part+=1; partrec+=n; tot+=n*16
    else: none+=1
print('clean',clean,'recs',cleanrec,'bytes',tot)
print('partial>=8',part,'recs',partrec)
print('none',none)
