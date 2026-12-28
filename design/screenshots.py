"""Redraws docs/*.png in the 2027 design: the exe's embedded skin plus text placed as src/ui/render.cpp does."""
import io, re
from PIL import Image, ImageDraw, ImageFont
K = 1.5
skins = open('src/ui/skin_gen_2027.h').read()
def skin(name, i=2):
    d = re.search(r'SKIN_%d_%s\[\] = \{([^}]*)\}' % (i, name), skins)[1]
    return Image.open(io.BytesIO(bytes(map(int, d.split(','))))).convert('RGBA')
def font(size, bold=False):
    return ImageFont.truetype('/usr/share/fonts/truetype/liberation/LiberationSans-%s.ttf' % ('Bold' if bold else 'Regular'), round(size * K))
def p(*v): return tuple(round(a * K) for a in v)

def calc(expr, value, rad=False, mem=False):
    im = skin('MAIN')
    if rad: im.alpha_composite(skin('RAD'), p(52, 129))
    d = ImageDraw.Draw(im)
    for y, t in ((51, expr), (88, value)):
        d.text(p(489, y + 16), t, font=font(11), fill='black', anchor='rm')
    if mem: d.text(p(22, 53), 'M', font=font(13), fill='black')
    return im

lines = [l for l in open('src/ui/help_gen_2027.h').read().split('\n') if l.startswith(' {L"')]
def wide(s): return re.sub(r'\\x([0-9a-f]{4})(?:"")?', lambda m: chr(int(m[1], 16)), s)
def helppage(scroll=0, top=False, opacity=None):
    full = skin('HELP'); page = full.copy(); d = ImageDraw.Draw(page)
    def box(x, y, w, h, c, r): d.rounded_rectangle(p(x, y, x + w, y + h), r * K, fill=c)
    def text(x, y, t, s=12, b=False, c='black'): d.text(p(x, y), t, font=font(s, b), fill=c)
    def toggle(y, on):
        box(389 + 42, y + 7, 36, 18, '#2ecc71' if on else '#999999', 9)
        box(431 + (20 if on else 2), y + 9, 14, 14, 'white', 7)
    sy, by = 61 - scroll, 99 - scroll
    box(21, sy, 457, 32, '#f1f1f1', 4); text(32, sy + 9, 'Always on top', b=True); toggle(sy, top)
    box(21, by, 457, 94, '#f1f1f1', 4); text(32, by + 9, 'Adjust opacity', b=True); toggle(by, opacity)
    for i, name in enumerate(('Calculator', 'Widget')):
        v = opacity[i] if opacity else 100
        mid = 131 + 30 * i + 14 - scroll; done = 200 * (v - 30) / 70
        ink, blue = ('black', '#4286f3') if opacity else ('#999999', '#aaaaaa')
        text(32, mid - 7, name, c=ink); text(391, mid - 7, f'{v}%', c=ink)
        box(181, mid - 2, 200, 4, '#cccccc', 2); box(181, mid - 2, done, 4, blue, 2); box(174 + done, mid - 7, 14, 14, blue, 7)
    ox, ty = 11, 51 - scroll + 132
    for l in lines:
        t, rest = l[4:].rsplit('", ', 1) if '", ' in l else (l[4:], '')
        nums = [float(v) for v in re.findall(r'([\d.]+)f', rest)]
        x, y, w, h, s = nums[:5]
        bold, under = [v == 'true' for v in re.findall(r'true|false', rest)]
        colour = '#' + rest.split('0x')[1][:6]
        X, Y = ox + 10 + (x - 10) * .92, ty + y * 1.12
        text(X, Y, wide(t), s * .92, bold, colour)
        if under: box(X, Y + h - 2, w * .92, 1, colour, 0)
    bullets = open('src/ui/help_gen_2027.h').read().split('HELP_BULLETS[] = {')[1]
    for x, y in re.findall(r'\{([\d.]+)f,([\d.]+)f\}', bullets):
        X, Y = ox + 10 + (float(x) - 10) * .92, ty + (float(y) - 7) * 1.12 + 7
        box(X - 2.5, Y - 2.5, 5, 5, 'black', 2.5)
    view = p(11, 51, 488, 314)
    out = full.copy(); out.paste(page.crop(view), view[:2])
    d = ImageDraw.Draw(out)
    total = 723 * 1.12 + 132; th = 263 * 263 / total
    box(490, 51, 8, 263, '#cccccc', 4); box(490, 51 + (263 - th) * scroll / (total - 263), 8, th, '#999999', 4)
    return out

shots = {
 'calculator': calc('', '0'), 'arithmetic': calc('(2+3)*4', '20'), 'trigonometry': calc('sind(30)', '0.5'),
 'inverse-trig': calc('asind(0.5)', '30'), 'hyperbolic': calc('sinhd(1)', '1.1752011936438014'),
 'logarithms': calc('log(1000)', '3'), 'powers': calc('2^10', '1024'), 'exponent': calc('2e+3', '2000'),
 'roots': calc('sqrt(144)', '12'), 'factorial': calc('fact(5)', '120'), 'modulus': calc('17mod5', '2'),
 'memory': calc('', '25', mem=True), 'radians': calc('sinr(1.5707963267948966)', '1', rad=True),
 'help': helppage(), 'always-on-top': helppage(top=True), 'opacity': helppage(opacity=(80, 60)),
 'help-do': helppage(240), 'help-limits': helppage(560)}
for n, im in shots.items(): im.save(f'docs/{n}.png', optimize=True)

# PDF illustration: cover the old calculator with the 2027 one at 1x
im = Image.open('docs/pdf-calculator.png').convert('RGBA')
pts = [(x, y) for x in range(im.width) for y in range(im.height) if im.getpixel((x, y))[:3] == (66, 134, 243)]
x, y = min(a for a, b in pts), min(b for a, b in pts)
ow = max(a for a, b in pts) - x
k = ow / 463
if k > 1.01 or k < .99:
    new = skin('MAIN', 4)  # 2x skin, scaled down to the old window's height so it fully covers it
    f = (round(329 * k) + 4) / 652
    new = new.resize((round(new.width * f), round(new.height * f)), Image.LANCZOS)
    at = (x + ow - new.width + 3, y - 4)
    ImageDraw.Draw(new).text((new.width * 489 / 505, new.height * 104 / 326), '0', font=ImageFont.truetype('/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf', round(11 * new.width / 505)), fill='black', anchor='rm')
    im.alpha_composite(new, at); im.convert('RGB').save('docs/pdf-calculator.png', optimize=True)
    print('pdf updated', k, at)
