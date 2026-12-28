"""Makes every skin pixel opaque, so no light line shows along the window edge at 125%/150% scaling."""
import io, re, sys, pathlib
from PIL import Image
def solid(m):
    im = Image.open(io.BytesIO(bytes(map(int, m[2].split(','))))).convert('RGBA')
    bg = Image.new('RGBA', im.size, (170, 170, 170, 255))
    if m[1].endswith(('MAIN', 'HELP', 'MINI', 'HOVER', 'PRESS')) and not m[1].endswith('HELPHOVER'):
        scale = [1, 1.25, 1.5, 1.75, 2][int(m[1].split('_')[1])]
        bg.paste((153, 153, 153, 255), (0, im.height - round(7 * scale), im.width, im.height))
    bg.alpha_composite(im)
    buf = io.BytesIO(); bg.save(buf, 'PNG', optimize=True)
    return f'{m[1]}[] = {{' + ','.join(map(str, buf.getvalue())) + '}'
for name in sys.argv[1:]:
    p = pathlib.Path(name)
    p.write_text(re.sub(r'(SKIN_\d_\w+)\[\] = \{([^}]*)\}', solid, p.read_text()))
