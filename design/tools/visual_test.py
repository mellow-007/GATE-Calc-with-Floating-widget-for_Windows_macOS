"""Renders each window state with bin/SciCalc.exe --shot and compares it with a screenshot of the original.
Needs Pillow. Writes images to test_output/. Exit code 1 if any check fails."""
import pathlib, subprocess, sys
from PIL import Image, ImageChops

root = pathlib.Path(__file__).resolve().parent.parent
out = root / 'test_output'
# name, --shot mode, scale, reference image, highest allowed % of differing pixels (None = report only)
CASES = [
    ('main', 'main', '1', 'main.png', 0.2),
    ('hover', 'hover', '1', 'states/hover.png', 0.2),
    ('pressed', 'press', '1', 'states/press.png', 0.2),
    ('rad', 'rad', '1', 'states/rad.png', 0.2),
    ('main_150', 'main', '1.5', 'states/main_150.png', 0.2),
    ('widget', 'mini', '1', 'minimized.png', 0.2),
    ('help', 'help', '1', 'help_1.png', None),  # differs on purpose: the added switch moves the text down
]

def main():
    exe = root / 'bin/SciCalc.exe'
    if not exe.exists():
        sys.exit('bin/SciCalc.exe is missing. Run build.bat first.')
    out.mkdir(exist_ok=True)
    failed = 0
    for name, mode, scale, reference, limit in CASES:
        shot = out / f'{name}.png'
        shot.unlink(missing_ok=True)
        code = subprocess.run([str(exe), '--shot', str(shot), mode, scale], timeout=30).returncode
        if code or not shot.exists():
            print(f'FAIL  {name:9} no screenshot (exit code {code})')
            failed += 1
            continue
        a = Image.open(root / 'reference' / reference).convert('RGB')
        b = Image.open(shot).convert('RGB')
        if a.size != b.size:
            print(f'FAIL  {name:9} size {b.size}, expected {a.size}')
            failed += 1
            continue
        diff = ImageChops.difference(a, b)
        r, g, bl = diff.split()
        worst = ImageChops.lighter(ImageChops.lighter(r, g), bl)
        percent = 100 * sum(worst.histogram()[41:]) / (a.width * a.height)
        ImageChops.invert(diff.point(lambda v: min(255, v * 4))).save(out / f'{name}_negative.png')
        status = 'INFO' if limit is None else 'PASS' if percent <= limit else 'FAIL'
        failed += status == 'FAIL'
        print(f'{status}  {name:9} {percent:.2f}% differ')
    print('All visual checks passed.' if not failed else f'{failed} visual check(s) failed.')
    sys.exit(1 if failed else 0)

main()
