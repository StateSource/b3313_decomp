import json
lv=json.load(open(r'D:\b3313_102_decomp\out\levels\09_C1\levels.json',encoding='utf-8'))
a=lv['areas']['1']
for k,v in a.items():
    if k in ('objects','warps','instawarps','paintingWarps','macros'):
        print(k, len(v), v[:2])
    else: print(k, v)
