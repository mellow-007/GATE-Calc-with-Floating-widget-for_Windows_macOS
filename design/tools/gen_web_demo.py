"""Extracts web demo assets from the compiled sources.
Writes docs/demo/skins/*.png (2x skin images) and docs/demo/data.js (layouts + Help text).
Run from the repo root:  python design/tools/gen_web_demo.py
"""
import json, pathlib, re

root = pathlib.Path(__file__).resolve().parent.parent.parent
out = root / 'docs' / 'demo'
skins = out / 'skins'
skins.mkdir(parents=True, exist_ok=True)

# Real app icon (256 px from src/ui/app.ico) for the desktop, Start menu and taskbar.
from PIL import Image
ico = Image.open(root / 'src' / 'ui' / 'app.ico')
ico.size = (256, 256)
ico.load()
ico.convert('RGBA').save(out / 'icon.png')

PARTS = ['MAIN', 'HOVER', 'PRESS', 'RAD', 'HELP', 'HELPHOVER', 'MINI']
SCALE_INDEX = 4  # 2.00x


def extract_skins(header, prefix):
    text = (root / 'src/ui' / header).read_text(encoding='utf-8')
    for part in PARTS:
        m = re.search(rf'SKIN_{SCALE_INDEX}_{part}\[\] = \{{([0-9,]+)\}};', text)
        data = bytes(int(n) for n in m.group(1).split(','))
        (skins / f'{prefix}_{part.lower()}.png').write_bytes(data)
    rad = re.search(r'SKIN_RAD_X = ([0-9.]+), SKIN_RAD_Y = ([0-9.]+), SKIN_RAD_W = ([0-9.]+), SKIN_RAD_H = ([0-9.]+)',
                    text)
    return {'rad': [float(v) for v in rad.groups()]}


def parse_layout(header):
    text = (root / 'src/ui' / header).read_text(encoding='utf-8')
    num = lambda name: float(re.search(rf'{name} = ([0-9.]+)f', text).group(1))
    rc = lambda name: [float(v) for v in re.search(rf'{name} = \{{([0-9.]+)f,([0-9.]+)f,([0-9.]+)f,([0-9.]+)f\}}', text).groups()]
    radios = [list(map(float, m.groups())) for m in re.finditer(r'\{([0-9.]+)f,([0-9.]+)f,([0-9.]+)f,([0-9.]+)f\}', re.search(r'RADIOS\[\] = \{(.*?)\};', text).group(1))]
    boxes = []
    body = re.search(r'BOXES\[\] = \{(.*?)\n\};', text, re.S).group(1)
    for m in re.finditer(r'\{"([^"]+)", \{([0-9.]+)f,([0-9.]+)f,([0-9.]+)f,([0-9.]+)f\}', body):
        boxes.append({'id': m.group(1), 'r': [float(m.group(i)) for i in range(2, 6)]})
    return {
        'panelW': num('PANEL_W'), 'panelH': num('PANEL_H'),
        'help': rc('R_HELP'), 'min': rc('R_MIN'), 'close': rc('R_CLOSE'),
        'memory': rc('R_MEMORY'), 'header': rc('R_HEADER'), 'radios': radios, 'boxes': boxes,
    }


def parse_help(header):
    text = (root / 'src/ui' / header).read_text(encoding='utf-8')
    view_w = float(re.search(r'HELP_VIEW_W = ([0-9.]+)f', text).group(1))
    view_h = float(re.search(r'HELP_VIEW_H = ([0-9.]+)f', text).group(1))
    text_h = float(re.search(r'HELP_TEXT_H = ([0-9.]+)f', text).group(1))
    lines = []
    body = re.search(r'HELP_LINES\[\] = \{(.*?)\n\};', text, re.S).group(1)
    for m in re.finditer(r'\{L"((?:[^"\\]|\\.)*)", ([0-9.]+)f, ([0-9.]+)f, ([0-9.]+)f, ([0-9.]+)f, ([0-9.]+)f, (true|false), (true|false), 0x([0-9a-fA-F]+)\}', body):
        # The generated C++ escapes a quote as "" after \x.. ; undo it.
        s = m.group(1).replace('\\x2190"', '\u2190').replace('\\x221a"', '\u221a').replace('\\x221b"', '\u221b').replace('\\x03c0"', '\u03c0')
        lines.append({'text': s, 'x': float(m.group(2)), 'y': float(m.group(3)), 'w': float(m.group(4)), 'h': float(m.group(5)),
                      'size': float(m.group(6)), 'bold': m.group(7) == 'true', 'underline': m.group(8) == 'true', 'color': int(m.group(9), 16)})
    bullets = [[float(a), float(b)] for a, b in re.findall(r'\{([0-9.]+)f,([0-9.]+)f\}', re.search(r'HELP_BULLETS\[\] = \{(.*?)\};', text).group(1))]
    return {'viewW': view_w, 'viewH': view_h, 'textH': text_h, 'lines': lines, 'bullets': bullets}


data = {
    'classic': {**parse_layout('layout_gen.h'), **parse_help('help_gen.h'), **extract_skins('skin_gen.h', 'classic')},
    '2027': {**parse_layout('layout_gen_2027.h'), **parse_help('help_gen_2027.h'), **extract_skins('skin_gen_2027.h', 'new2027')},
}
(out / 'data.js').write_text('window.CALC_DATA = ' + json.dumps(data, separators=(',', ':')) + ';\n', encoding='utf-8')
print('wrote', out / 'data.js', 'and', len(list(skins.glob('*.png'))), 'skin images')
