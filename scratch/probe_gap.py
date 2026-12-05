import json
idx=json.load(open(r'D:\b3313_102_decomp\out\index.json',encoding='utf-8'))
own={}
for c in idx['courses']:
    for a in c['areas']:
        p=a['collision']
        own.setdefault(p,[]).append((c['dir'],a['area']))
pts=sorted(own)
prev=None
for p in pts:
    if prev is not None and p-prev > 0x60000:
        print('GAP 0x%06X  %06X -> %06X   %s | %s' % (p-prev, prev, p, own[prev], own[p]))
    prev=p
