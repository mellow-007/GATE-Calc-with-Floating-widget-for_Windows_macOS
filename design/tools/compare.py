"""Usage: python tools/compare.py shot.png   (needs Pillow)
Compares with reference/main.png and writes, in the current folder:
  negative.png  white where identical; differences show dark (amplified 4x)
  diff.png      the same on black
  overlay.png   both images blended"""
import pathlib, sys
from PIL import Image, ImageChops
ref = Image.open(pathlib.Path(__file__).resolve().parent.parent / 'reference/main.png').convert('RGB')
shot = Image.open(sys.argv[1]).convert('RGB')
if shot.size != ref.size:
    sys.exit(f'size differs: {shot.size} vs {ref.size}')
diff = ImageChops.difference(ref, shot)
boosted = diff.point(lambda v: min(255, v * 4))
Image.blend(ref, shot, 0.5).save('overlay.png')
boosted.save('diff.png')
ImageChops.invert(boosted).save('negative.png')
r, g, b = diff.split()
worst = ImageChops.lighter(ImageChops.lighter(r, g), b)  # largest channel difference per pixel
changed = sum(worst.histogram()[41:])
print(f'{100 * changed / (ref.width * ref.height):.1f}% of pixels differ noticeably')
