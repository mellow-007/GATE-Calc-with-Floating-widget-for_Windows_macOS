"""Pixel diff: a mock-test screenshot against the 2027 skin that the exe draws.
usage: diff.py screenshot.png left top"""
import io,re,sys,pathlib
from PIL import Image, ImageChops
h=(pathlib.Path(__file__).parent.parent/'src/ui/skin_gen_2027.h').read_text()
skin=Image.open(io.BytesIO(bytes(map(int,re.search(r'SKIN_0_MAIN\[\] = \{([^}]*)\}',h)[1].split(','))))).convert('RGB')
x,y=int(sys.argv[2]),int(sys.argv[3])
ref=Image.open(sys.argv[1]).convert('RGB').crop((x,y,x+505,y+326))
assert skin.size==ref.size,(skin.size,ref.size)
d=ImageChops.difference(ref,skin).convert('L').point(lambda v:255 if v>60 else 0)
mark=ref.copy(); mark.paste((255,0,255),mask=d)
out=Image.new('RGB',(1535,326),'white')
for i,im in enumerate((ref,skin,mark)): out.paste(im,(i*515,0))
out.resize((3070,652),3).save('diff-2027.png')
print('size',skin.size,'differing %.2f%%'%(100*d.histogram()[255]/(505*326)))
