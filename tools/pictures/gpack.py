import numpy as np,cv2
from PIL import Image
from bleed import bleed
o=np.zeros((5120,1024,3),np.uint8);av=[]
for i,n in enumerate(['tg','td','tf','ts','tr']):
    a=np.fromfile(n+'.raw',np.uint8).reshape(1024,1024,4)[...,:3].astype(np.float32)/255;l=a**2.2
    big=np.tile(l,(3,3,1));b=cv2.GaussianBlur(cv2.resize(big,(768,768),interpolation=cv2.INTER_AREA),(0,0),22)[256:512,256:512];b=cv2.resize(b,(1024,1024));m=l.mean((0,1));k=.62;l=l/(b/m*k+1-k);m=l.mean((0,1));av.append([round(float(x),4) for x in m]);o[i*1024:i*1024+1024]=(l.clip(0,1)**(1/2.2)*255+.5).astype(np.uint8)
Image.fromarray(o).save('../g3/out/ground1.webp',quality=80,method=6);print(av)
g=np.zeros((1024,512,4),np.uint8)
for k in range(4):
    b=bleed(Image.frombytes('RGBA',(512,256),open('gs%d.raw'%k,'rb').read()));g[k*256:k*256+256]=b
g[...,3]=40+(g[...,3].astype(int)*215//255);Image.fromarray(g).save('../g3/out/grass1.webp',quality=86,method=6,exact=True)
import os;print(os.path.getsize('../g3/out/ground1.webp'),os.path.getsize('../g3/out/grass1.webp'))
o=np.zeros((512*9,512,3),np.uint8);av=[]
for i,(n,z,k) in enumerate([('mf',512,.8),('ml',512,.8),('mc',512,.8),('mw',1024,.45),('mn',512,.8),('mg',512,.7),('mi',512,.35),('mb',512,.6),('mp',512,.6)]):
    a=np.fromfile(n+'.raw',np.uint8).reshape(z,z,4)[...,:3].astype(np.float32)/255;l=a**2.2
    if z!=512:l=cv2.resize(l,(512,512),interpolation=cv2.INTER_AREA)
    b=cv2.GaussianBlur(np.tile(l,(3,3,1)),(0,0),46)[512:1024,512:1024];m=l.mean((0,1));l=l/(b/m*k+1-k);l=l*min(1,.96/np.percentile(l,99.7));m=l.mean((0,1));av.append([round(float(x),4) for x in m]);o[i*512:i*512+512]=(l.clip(0,1)**(1/2.2)*255+.5).astype(np.uint8)
Image.fromarray(o).save('../g3/out/mat1.webp',quality=84,method=6);print('MAT',av,os.path.getsize('../g3/out/mat1.webp'));import json;json.dump(av,open('mat.json','w'))
