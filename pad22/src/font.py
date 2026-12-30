from PIL import Image,ImageFont,ImageDraw
with open("font.h","w") as f:
 for size in (16,22,34):
  font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',size)
  f.write('static const unsigned char f%d[96][%d]={\n'%(size,1+size*(size+8)))
  for c in range(32,128):
   im=Image.new("L",(size,size+8));ImageDraw.Draw(im).text((0,0),chr(c),font=font,fill=255)
   f.write('{'+','.join(map(str,[round(font.getlength(chr(c))),*im.getdata()]))+'},\n')
  f.write('};\n')
