"""Makes src/ui/app.ico from src/ui/icon.png (square, transparent background). Needs Pillow."""
import pathlib
from PIL import Image
root = pathlib.Path(__file__).resolve().parent.parent
source = Image.open(root / 'src/ui/icon.png').convert('RGBA')
sizes = [16, 20, 24, 32, 40, 48, 64, 128, 256]
images = [source.resize((s, s), Image.LANCZOS) for s in sizes]
images[-1].save(root / 'src/ui/app.ico', sizes=[(s, s) for s in sizes], append_images=images[:-1])
sheet = Image.new('RGBA', (460, 276), (255, 255, 255, 255))
sheet.alpha_composite(images[-1], (10, 10))
for row, s in enumerate((64, 48, 32, 16)):
    sheet.alpha_composite(source.resize((s, s), Image.LANCZOS), (290, 10 + row * 68))
sheet.save(root / 'plan/icon_preview.png')
