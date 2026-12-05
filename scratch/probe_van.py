import re, os, json
V=r'D:\1\SM64 decomp\sm64-vanilla-clean'
rom=open(os.path.join(V,'baserom.us.z64'),'rb').read()
print('rom',len(rom))
# collect stock collision arrays from levels/*/areas/*/collision.inc.c
pat_off=re.compile(r'//\s*0x([0-9A-Fa-f]{8})\s*-\s*0x([0-9A-Fa-f]{8})')
pat_nm=re.compile(r'const\s+Collision\s+(\w+)\s*\[\]')
hits=[]; files=0
for root,d,fs in os.walk(os.path.join(V,'levels')):
    for fn in fs:
        if fn!='collision.inc.c': continue
        files+=1
        txt=open(os.path.join(root,fn),encoding='utf-8',errors='replace').read()
        for m in pat_nm.finditer(txt):
            pre=txt[max(0,m.start()-200):m.start()]
            om=list(pat_off.finditer(pre))
            if not om: continue
            lo=int(om[-1].group(1),16); hi=int(om[-1].group(2),16)
            hits.append((lo,hi,m.group(1)))
print('files',files,'arrays',len(hits))
ok=0;bad=0
for lo,hi,nm in hits[:400]:
    if hi<=len(rom):
        if rom.count(bytes.fromhex('%08X'%lo))==1: ok+=1
        else: bad+=1
print('lo-marker unique',ok,'bad',bad,'of',min(400,len(hits)))
for lo,hi,nm in hits[:6]: print('%08X-%08X %s'%(lo,hi,nm))
