import sys
from PIL import Image
from show import S
o=[]
for n in sys.argv[1].split(','):
  sz=(256,256) if n[0]=='p' else S.get(n,S.get(n[0]));i=Image.frombytes('RGBA',sz,open(n+'.raw','rb').read());b=Image.new('RGB',sz,(150,168,186));b.paste(i,(0,0),i);o.append(b)
im=Image.new('RGB',(sum(i.width for i in o),max(i.height for i in o)));x=0
for i in o:im.paste(i,(x,0));x+=i.width
im.save('/tmp/sh.jpg',quality=88);print(im.size)
