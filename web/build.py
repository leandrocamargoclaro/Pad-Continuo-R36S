"""Build the public, self-contained HTML. The optional local bundle is never published."""
from pathlib import Path
import argparse,base64,json
app=Path(__file__).resolve().parent
parser=argparse.ArgumentParser()
parser.add_argument('--local-banks',type=Path)
parser.add_argument('--wasm',default=app/'synth.wasm',type=Path)
parser.add_argument('--out',type=Path)
args=parser.parse_args()
banks=None
if args.local_banks:
    if not args.out or args.out.resolve().is_relative_to(app.parent):
        parser.error('Use an output path outside this checkout for personal recordings.')
    banks=json.loads(args.local_banks.read_text())
    assert len(banks)==26 and all(isinstance(b,str) and len(b)>0 for b in banks)
    assert b'reserveNote' in args.wasm.read_bytes()
    params=[8,88,1,100,8,0,1,28,1,66,10,1,2,18,2,62,8,1,0,0,75,14,38,65,0,0,0,2,3,0,0,0,0,0,0,0,0,0,100,8,11,100,0,-1,20,100]
else:
    params=[0,65,1,64,15,0,1,48,1,72,12,0,2,28,2,62,8,0,42,24,75,14,38,65,0,0,0,0,3,1,0,0,0,0,0,0,0,0,83,14,11,82,0,-1,20,100]
params += [0,65,0,35,32]*3
assert len(params)==61
s=(app/'web.html').read_text(encoding='utf-8')
engine=s.split('const engine=`')[1].split('`;')[0]
s=s.replace('__DRIVER__',engine).replace('__PRESET__',json.dumps(params))
s=s.replace('__WASM__',base64.b64encode(args.wasm.read_bytes()).decode())
s=s.replace('__BANKS__',json.dumps(banks,separators=(',',':')))
for path in [args.out] if args.out else [app.parent/'index.html',app.parent/'PAD_Continuo_R36S.html']:
    path.write_text(s,encoding='utf-8')
