import numpy as np,cv2,json
from PIL import Image
from show import S
def raw(n):
  sz=(256,256) if n[0]=='p' else S.get(n,S.get(n[0]));return Image.frombytes('RGBA',sz,open(n+'.raw','rb').read())
def bleed(a):
  a=np.array(a).astype(np.float32);c=a[...,:3];w=(a[...,3:]>40).astype(np.float32);out=c*w;m=w.copy();cc,ww=out.copy(),w.copy()
  for k in(3,7,15,31):
    b=cv2.blur(cc,(k,k));q=cv2.blur(ww,(k,k));q=q[...,None] if q.ndim==2 else q;f=(m<.5)&(q>1e-3);r=np.where(q>1e-3,b/np.maximum(q,1e-3),0);out=np.where(f,r,out);m=np.where(f,1,m)
  mean=(c*w).sum((0,1))/w.sum();out=np.where(m<.5,mean,out);return np.dstack([out,a[...,3]]).clip(0,255).astype(np.uint8)
K=.85;G=6;at=json.load(open('./r/atlas5.json'))['p'];pin=Image.open('./backup/pines_old.webp')
rows=[['p0','p1','p2','p3','p4','f0','f1','f2','d2'],['g0','g1','g2','d0','d1'],['s0','s1','s2','d3','d4']];W=2700;H=1980;o=np.zeros((H,W,4),np.uint8);R={};y=G
for r in rows:
  x=G;hm=0
  for n in r:
    if n[0]=='p':q=at[n];i=pin.crop((q[0],q[1],q[0]+q[2],q[1]+q[3]))
    else:i=raw(n)
    k=K*(760/739 if n[0]=='p' else 1);i=i.resize((round(i.width*k),round(i.height*k)),Image.LANCZOS);b=bleed(i);h,w=b.shape[:2];o[y:y+h,x:x+w]=b;R[n]=[x,y,w,h];x+=w+G;hm=max(hm,h);assert x<=W,(n,x)
  y+=hm+G
print(y);o=o[:y];mean=o[o[...,3]>0][:,:3].mean(0);z=o[...,3]==0;
m_=o[...,3]==0;o[m_&(o[...,:3].sum(-1)==0),:3]=(70,85,45);o[...,3]=40+(o[...,3].astype(int)*215//255);Image.fromarray(o).save('../g3/out/trees3.webp',quality=82,method=6,exact=True);json.dump({'W':W,'H':y,'r':R},open('trees.json','w'))
pl=['pg0','pg1','pg2','pg3','pd0','pd1','pd2','pd3','pf0','pf1','pf2','pf3','ps0','ps1','ps3','pf0'];P=np.zeros((1280,1024,4),np.uint8);old=Image.open('./backup/plants_old.webp').convert('RGBA')
for i in range(4):P[:256,i*256:i*256+256]=bleed(old.crop((i*256,0,i*256+256,256)))
for i,n in enumerate(pl):P[256+i//4*256:512+i//4*256,i%4*256:i%4*256+256]=bleed(raw(n))
P[...,3]=40+(P[...,3].astype(int)*215//255);Image.fromarray(P).save('../g3/out/plants3.webp',quality=88,method=6,exact=True)
import os;print(os.path.getsize('../g3/out/trees3.webp'),os.path.getsize('../g3/out/plants3.webp'),R)
