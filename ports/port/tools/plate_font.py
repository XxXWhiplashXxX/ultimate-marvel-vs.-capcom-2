# Makes port/nl/plate_font.h from Liberation Sans Bold: python3 plate_font.py LiberationSans-Bold.ttf plate_font.h
import sys
from PIL import Image, ImageFont, ImageDraw
F=sys.argv[1]
SZ=36; W,H=512,256
f=ImageFont.truetype(F,SZ)
asc,desc=f.getmetrics()
atlas=Image.new('L',(W,H),0); d=ImageDraw.Draw(atlas)
x=y=1; rowh=asc+desc+2; mets=[]
for c in range(32,127):
    ch=chr(c)
    l,t,r,b=f.getbbox(ch)
    adv=f.getlength(ch)
    w=max(0,r-l); h=max(0,b-t)
    if w==0:
        mets.append((0,0,0,0,0,0,adv)); continue
    if x+w+2>W: x=1; y+=rowh
    d.text((x-l,y-t),ch,font=f,fill=255)
    mets.append((x,y,w,h,l,t,adv)); x+=w+3
assert y+rowh<=H, y
px=atlas.tobytes()
pk=bytes(((px[i]>>4)<<4)|(px[i+1]>>4) for i in range(0,len(px),2))
o=["/* plate_font.h  the assist names' letters on the select screen's plates, drawn from Liberation Sans Bold (SIL Open",
   "   Font License 1.1: port/ext/plate_font/OFL.txt) at %d pixels into a %d x %d alpha map, two texels a byte, high" % (SZ, W, H),
   "   nibble first. Made by a script from the font, not by hand. */",
   '#define PLATE_FONT_W %d'%W,'#define PLATE_FONT_H %d'%H,'#define PLATE_FONT_ASC %d'%asc,'#define PLATE_FONT_LINE %d'%(asc+desc),
   '/* each of 32 to 126: its place in the map, its size, its offset from the pen and the line\'s top, and its advance */',
   'static const struct { unsigned short x, y, w, h; short ox, oy; float adv; } plate_glyph[95] = {']
for m in mets: o.append('    { %d, %d, %d, %d, %d, %d, %.2ff },'%m)
o.append('};'); o.append('static const unsigned char plate_font[%d] = {'%len(pk))
for i in range(0,len(pk),24): o.append('    '+''.join('%d,'%b for b in pk[i:i+24]))
o.append('};')
open(sys.argv[2],'w').write('\n'.join(o)+'\n')
