"""Gera as duas cópias do simulador a partir do WebAssembly compilado."""
import base64
import json
import re
from pathlib import Path

base = Path(__file__).resolve().parent
source = (base.parent / 'pad22/src/engine.h').read_text(encoding='utf-8')
template = (base / 'web.html').read_text(encoding='utf-8')
table = re.search(r'int ch.*?=(.*?);', source)[1]
chords = json.loads(table.replace('{', '[').replace('}', ']'))
audio = base64.b64encode((base / 'synth.wasm').read_bytes()).decode()
html = template.replace('CHORDS', json.dumps([row[1:] for row in chords]))
html = html.replace('BINARY', audio)
engine = html.split('const engine=`')[1].split('`;')[0]
html = html.replace('const bytes=', engine + '\nconst bytes=')
for name in ['index.html', 'PAD_Continuo_R36S.html']:
    (base.parent / name).write_bytes(html.encode('utf-8'))
