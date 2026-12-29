from PIL import Image
im=Image.new('RGB',(2048,1100),(150,175,205))
for k in(1,2):
  i=Image.frombytes('RGBA',(4096,440),open(f'./bio/mt{k}.raw','rb').read())
  for h in(0,1):
    c=i.crop((h*2048,0,h*2048+2048,440)).crop((0,170,2048,440));im.paste(c,(0,((k-1)*2+h)*275),c)
im.save('/tmp/mt.jpg',quality=88)
