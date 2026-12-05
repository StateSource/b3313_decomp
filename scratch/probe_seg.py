import json, os, sys
sys.path.insert(0, r'D:\b3313_102_decomp')
from tools.rom import Rom

r = Rom()
lv = json.load(open(r'D:\b3313_102_decomp\out\levels\09_C1\levels.json', encoding='utf-8'))
print('course', lv['course'], lv['code'], lv['name'], 'slot', lv['slot'])
for aid, a in sorted(lv['areas'].items(), key=lambda kv: int(kv[0])):
    print('area', aid, 'scriptOff', hex(a['scriptOffset']), 'seg19', [hex(x) for x in a['seg19']],
          'coll', hex(a['collision']), 'collEnd', hex(a.get('collisionEnd') or 0),
          'geo', hex(a['geo']), 'blob', [hex(x) for x in a['blob']])
