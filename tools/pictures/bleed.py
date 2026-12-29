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
