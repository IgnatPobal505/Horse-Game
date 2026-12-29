/* a bison: smooth shapes melted together, then made into a mesh (surface nets) */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct{float x,y,z;}v3;
static float cl(float a,float l,float h){return a<l?l:a>h?h:a;} static float lp(float a,float b,float t){return a+(b-a)*t;} static float ss(float a,float b,float x){x=cl((x-a)/(b-a),0,1);return x*x*(3-2*x);}
static float hs(int X,int Y,int Z){unsigned n=(unsigned)X*374761393u+(unsigned)Y*668265263u+(unsigned)Z*2147483647u;n=(n^(n>>13))*1274126177u;return ((n^(n>>16))&0xffffff)/16777215.f;}
static float n3(float x,float y,float z){int X=floorf(x),Y=floorf(y),Z=floorf(z);x-=X;y-=Y;z-=Z;x=x*x*(3-2*x);y=y*y*(3-2*y);z=z*z*(3-2*z);float r=0;for(int i=0;i<8;i++)r+=hs(X+(i&1),Y+((i>>1)&1),Z+(i>>2))*((i&1)?x:1-x)*((i&2)?y:1-y)*((i&4)?z:1-z);return r;}
static float sm(float a,float b,float k){float h=cl(.5f+.5f*(b-a)/k,0,1);return lp(b,a,h)-k*h*(1-h);}
static float el(float x,float y,float z,float cx,float cy,float cz,float a,float b,float c,float rz){x-=cx;y-=cy;z-=cz;float s=sinf(rz),k=cosf(rz),X=x*k+y*s,Y=-x*s+y*k;float p=sqrtf(X*X/(a*a)+Y*Y/(b*b)+z*z/(c*c)),q=sqrtf(X*X/(a*a*a*a)+Y*Y/(b*b*b*b)+z*z/(c*c*c*c));return q<1e-6f?-fminf(a,fminf(b,c)):p*(p-1)/q;}
static float cap(float x,float y,float z,v3 a,v3 b,float r,float r2){float bx=b.x-a.x,by=b.y-a.y,bz=b.z-a.z,px=x-a.x,py=y-a.y,pz=z-a.z,h=cl((px*bx+py*by+pz*bz)/(bx*bx+by*by+bz*bz),0,1);px-=bx*h;py-=by*h;pz-=bz*h;return sqrtf(px*px+py*py+pz*pz)-lp(r,r2,h);}
/* x forward, y up, z side; metres */
static int part=0;
static float body(float x,float y,float z){float az=fabsf(z);
 float d=el(x,y,z,-.55f,1.02f,0,.72f,.42f,.33f,-.05f);             /* rump and belly */
 d=sm(d,el(x,y,z,.22f,1.16f,0,.62f,.58f,.37f,.10f),.22f);         /* chest */
 d=sm(d,el(x,y,z,.24f,1.55f,0,.52f,.36f,.21f,-.25f),.22f);        /* hump */
 d=sm(d,el(x,y,z,.72f,1.10f,0,.36f,.42f,.27f,-.5f),.18f);         /* neck and mane */
 d=sm(d,el(x,y,z,1.06f,.86f,0,.27f,.27f,.205f,-.85f),.13f);       /* head */
 d=sm(d,el(x,y,z,1.24f,.64f,0,.15f,.17f,.125f,-.9f),.08f);        /* muzzle */
 d=sm(d,el(x,y,z,1.02f,.52f,0,.10f,.20f,.075f,.15f),.09f);        /* beard */
 d=sm(d,el(x,y,z,1.02f,1.10f,0,.17f,.13f,.17f,0),.10f);           /* wool on the head */
 float l1=cap(x,y,az,(v3){.36f,.95f,.20f},(v3){.38f,.48f,.19f},.155f,.085f);l1=sm(l1,cap(x,y,az,(v3){.38f,.48f,.19f},(v3){.35f,.09f,.18f},.066f,.048f),.05f);l1=sm(l1,el(x,y,az,.37f,.055f,.18f,.085f,.06f,.062f,0),.03f);
 float l2=cap(x,y,az,(v3){-.86f,1.00f,.17f},(v3){-.80f,.62f,.19f},.23f,.12f);l2=sm(l2,cap(x,y,az,(v3){-.80f,.62f,.19f},(v3){-.95f,.40f,.19f},.095f,.062f),.06f);l2=sm(l2,cap(x,y,az,(v3){-.95f,.40f,.19f},(v3){-.90f,.09f,.18f},.060f,.045f),.05f);l2=sm(l2,el(x,y,az,-.88f,.055f,.18f,.085f,.06f,.062f,0),.03f);
 d=sm(d,l1,.10f);d=sm(d,l2,.12f);
 d=sm(d,cap(x,y,z,(v3){-1.22f,1.10f,0},(v3){-1.33f,.70f,0},.035f,.022f),.05f);d=sm(d,el(x,y,z,-1.34f,.58f,0,.04f,.12f,.04f,0),.04f); /* tail */
 float wool=ss(-.25f,.35f,x)*ss(.35f,.70f,y);d-=wool*(.055f*n3(x*7,y*5,z*7)+.030f*n3(x*17,y*12,z*17)-.03f)+.010f*n3(x*13,y*13,z*13);
 return d;}
static float horn(float x,float y,float z){float az=fabsf(z);float d=cap(x,y,az,(v3){.99f,1.06f,.15f},(v3){.98f,1.10f,.28f},.045f,.038f);d=fminf(d,cap(x,y,az,(v3){.98f,1.10f,.28f},(v3){1.0f,1.21f,.335f},.038f,.026f));return fminf(d,cap(x,y,az,(v3){1.0f,1.21f,.335f},(v3){1.01f,1.31f,.31f},.026f,.006f));}
static float eye(float x,float y,float z){return el(x,y,fabsf(z),1.175f,.86f,.172f,.026f,.026f,.020f,0);}
static float F(float x,float y,float z){return fminf(body(x,y,z),fminf(horn(x,y,z),eye(x,y,z)));}
int main(int ac,char**av){float st=ac>1?atof(av[1]):.045f;float x0=-1.6f,x1=1.6f,y0=-.06f,y1=2.05f,z0=-.62f,z1=.62f;int X=(x1-x0)/st,Y=(y1-y0)/st,Z=(z1-z0)/st;float*g=malloc(sizeof(float)*X*Y*Z);
#define G(i,j,k) g[((k)*Y+(j))*X+(i)]
 for(int k=0;k<Z;k++)for(int j=0;j<Y;j++)for(int i=0;i<X;i++)G(i,j,k)=F(x0+i*st,y0+j*st,z0+k*st);
 int*id=malloc(sizeof(int)*X*Y*Z);memset(id,-1,sizeof(int)*X*Y*Z);v3*P=malloc(sizeof(v3)*400000);int n=0;
 for(int k=0;k<Z-1;k++)for(int j=0;j<Y-1;j++)for(int i=0;i<X-1;i++){float sx=0,sy=0,sz=0;int c=0;for(int a=0;a<8;a++)for(int b=0;b<3;b++){int e=a|(1<<b);if(e==a)continue;int i0=i+(a&1),j0=j+((a>>1)&1),k0=k+(a>>2),i1=i+(e&1),j1=j+((e>>1)&1),k1=k+(e>>2);float u=G(i0,j0,k0),v=G(i1,j1,k1);if((u<0)!=(v<0)){float t=u/(u-v);sx+=lp(i0,i1,t);sy+=lp(j0,j1,t);sz+=lp(k0,k1,t);c++;}}if(c){id[(k*Y+j)*X+i]=n;P[n++]=(v3){x0+sx/c*st,y0+sy/c*st,z0+sz/c*st};}}
 int*T=malloc(sizeof(int)*3000000);int m=0;
#define ID(i,j,k) id[((k)*Y+(j))*X+(i)]
 for(int k=1;k<Z-1;k++)for(int j=1;j<Y-1;j++)for(int i=1;i<X-1;i++){float u=G(i,j,k);for(int b=0;b<3;b++){float v=b==0?G(i+1,j,k):b==1?G(i,j+1,k):G(i,j,k+1);if((u<0)==(v<0))continue;int q[4];if(b==0){q[0]=ID(i,j-1,k-1);q[1]=ID(i,j,k-1);q[2]=ID(i,j,k);q[3]=ID(i,j-1,k);}else if(b==1){q[0]=ID(i-1,j,k-1);q[1]=ID(i-1,j,k);q[2]=ID(i,j,k);q[3]=ID(i,j,k-1);}else{q[0]=ID(i-1,j-1,k);q[1]=ID(i,j-1,k);q[2]=ID(i,j,k);q[3]=ID(i-1,j,k);}int f=u<0;int o[6]={0,1,2,0,2,3};for(int a=0;a<6;a+=3){T[m++]=q[o[a]];T[m++]=q[o[a+(f?1:2)]];T[m++]=q[o[a+(f?2:1)]];}}}
 FILE*f=fopen("bison.bin","wb");int h[2]={n,m};fwrite(h,4,2,f);for(int i=0;i<n;i++){v3 p=P[i];float e=.012f,nx=F(p.x+e,p.y,p.z)-F(p.x-e,p.y,p.z),ny=F(p.x,p.y+e,p.z)-F(p.x,p.y-e,p.z),nz=F(p.x,p.y,p.z+e)-F(p.x,p.y,p.z-e),l=1/sqrtf(nx*nx+ny*ny+nz*nz+1e-12f);
  float b=body(p.x,p.y,p.z),hn=horn(p.x,p.y,p.z),ey=eye(p.x,p.y,p.z);float fr=ss(-.30f,.30f,p.x),hd=ss(.62f,.95f,p.x),low=ss(.62f,.30f,p.y),wv=.75f+.5f*n3(p.x*9,p.y*7,p.z*9);float R=lp(lp(.30f,.44f,fr*(1-hd)*ss(.8f,1.5f,p.y)),.115f,fmaxf(hd,low*.85f)),Gc=lp(lp(.175f,.27f,fr*(1-hd)*ss(.8f,1.5f,p.y)),.070f,fmaxf(hd,low*.85f)),B=lp(lp(.105f,.145f,fr*(1-hd)*ss(.8f,1.5f,p.y)),.048f,fmaxf(hd,low*.85f));R*=wv;Gc*=wv;B*=wv;if(p.x>1.27f&&p.y<.66f){R=.05f;Gc=.04f;B=.04f;}if(p.y<.09f){R=.05f;Gc=.045f;B=.04f;}if(hn<b){float t=ss(1.02f,1.28f,p.y);R=lp(.10f,.36f,1-t);Gc=lp(.09f,.32f,1-t);B=lp(.08f,.25f,1-t);}if(ey<b){R=Gc=B=.012f;}
  float o[9]={p.x,p.y,p.z,nx*l,ny*l,nz*l,R,Gc,B};fwrite(o,4,9,f);}fwrite(T,4,m,f);fclose(f);printf("%d vertices %d triangles\n",n,m/3);return 0;}
