/* far land for green country and red desert, all around the rider */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#define F static inline
F float cl(float a,float l,float h){return a<l?l:a>h?h:a;} F float lp(float a,float b,float t){return a+(b-a)*t;} F float ss(float a,float b,float x){x=cl((x-a)/(b-a),0,1);return x*x*(3-2*x);}
F float hs(int X,int Y,int Z){unsigned n=(unsigned)X*374761393u+(unsigned)Y*668265263u+(unsigned)Z*2147483647u;n=(n^(n>>13))*1274126177u;return ((n^(n>>16))&0xffffff)/16777215.f;}
F float n2(float x,float y,int s){int X=floorf(x),Y=floorf(y);x-=X;y-=Y;x=x*x*x*(x*(x*6-15)+10);y=y*y*y*(y*(y*6-15)+10);return lp(lp(hs(X,Y,s),hs(X+1,Y,s),x),lp(hs(X,Y+1,s),hs(X+1,Y+1,s),x),y);}
static int KD=0,SN=0;
F float fb(float x,float y,int o,int s){float a=.5f,h=0;for(int i=0;i<o;i++){h+=a*n2(x,y,s+i);float X=x*.8f+y*.6f;y=(y*.8f-x*.6f)*2.05f;x=X*2.05f;a*=.5f;}return h;}
F float ter(float x,float y,int oc){float r=hypotf(x,y);if(!KD){/* broad mountains with long ridges, not needles */float wx=x+1.5f*n2(x*.32f,y*.32f,91)+.35f*n2(x*1.1f,y*1.1f,93),wy=y+1.5f*n2(x*.32f+9,y*.32f,92)+.35f*n2(x*1.1f+4,y*1.1f,94),a=.5f,f=.165f,h=0,w=1;float big=fb(x*.115f+7,y*.115f,3,130);for(int i=0;i<oc;i++){float n=1-fabsf(2*n2(wx*f+i*17.3f,wy*f-i*9.1f,i+20)-1);n=n*n*(i<2?1:.85f);h+=a*n*w;w=cl(n*1.1f+.22f,0,1);float X=wx*.8f+wy*.6f;wy=wy*.8f-wx*.6f;wx=X;a*=.50f;f*=2.03f;}h=h*(.55f+1.5f*ss(.18f,.84f,big))*(SN?5.6f:4.7f);h=h<6.2f?h:6.2f+(h-6.2f)*.5f;float hi=.55f*fb(x*.55f,y*.55f,oc>5?5:oc,60);return hi*ss(2.6f,6,r)+h*ss(5.5f,15,r)+(SN?.25f*ss(4,9,r):0);}
 /* mesas: flat tops, steps, slopes of fallen stone */
 float q=fb(x*.17f+3,y*.17f,3,30)+.10f*fb(x*.9f,y*.9f,oc>4?4:oc,35),m=ss(.500f,.512f,q)*.52f+ss(.545f,.556f,q)*.34f+ss(.60f,.610f,q)*.30f,t=ss(.415f,.505f,q)*.42f+ss(.52f,.55f,q)*.10f,hh=1.1f+1.9f*n2(x*.11f,y*.11f,41);float g=.10f*fb(x*1.7f,y*1.7f,oc>4?4:oc,44);return ((m+t)*hh+g)*ss(4.2f,9,r);}
F float g8(float x){x=cl(x,0,8);x=(x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f);return powf(cl(x,0,1),1/2.2f)*255;}
int main(int ac,char**av){KD=ac>1&&av[1][0]=='d';SN=ac>1&&av[1][0]=='s';int W=SN?6144:4096,H=SN?660:440;const float HO=SN?21:14;float P=W/6.2831853f;unsigned char*o=calloc(W*H,4);
 #pragma omp parallel for schedule(dynamic,16)
 for(int c=0;c<W;c++){static __thread float ht[3][3*700];for(int q=0;q<3;q++){float az=(c+(q+.5f)/3)/P,sx=cosf(az),sy=sinf(az);int row=0,N=H*3;for(int k=0;k<N;k++)ht[q][k]=-1;float t=2.8f,pt=t,pe=-1e9f;while(t<34&&row<N){float z=ter(sx*t,sy*t,10),e=(z-.25f)/t;while(row<N){float er=tanf((row/3.f+.17f-HO)/P);if(er>e)break;float a=pt,b=t;for(int i=0;i<6;i++){float m=(a+b)*.5f;if(ter(sx*m,sy*m,10)-.25f>er*m)b=m;else a=m;}ht[q][row]=b;row++;}pe=e;pt=t;t+=.0045f*t;}}
 for(int y=0;y<H;y++){float A=0,R=0,G=0,B=0;for(int s=0;s<9;s++){float az=(c+(s%3+.5f)/3)/P,sx=cosf(az),sy=sinf(az),t=ht[s%3][(H-1-y)*3+2-s/3];
  if(t<0)continue;float x=sx*t,yy=sy*t,ep=.0035f*t,hh=ter(x,yy,10),nx=hh-ter(x+ep,yy,10),ny=hh-ter(x,yy+ep,10),nz=ep,l=1/sqrtf(nx*nx+ny*ny+nz*nz);nx*=l;ny*=l;nz*=l;
  float la=az-1.05f,le=.55f,lx=cosf(la)*cosf(le),ly=sinf(la)*cosf(le),lz=sinf(le),d=cl(nx*lx+ny*ly+nz*lz,0,1),sh=1;if(d>0){float q=.05f;for(int i=0;i<20&&q<5;i++){float g=hh+lz*q-ter(x+lx*q,yy+ly*q,6)+.03f;sh=fminf(sh,cl(.5f+g*14/(q+.2f),0,1));if(sh<=0)break;q*=1.26f;}}
  float ao=cl(.55f+(hh-(ter(x+.35f,yy,4)+ter(x-.35f,yy,4)+ter(x,yy+.35f,4)+ter(x,yy-.35f,4))*.25f)*.55f,.40f,1),k1=n2(x*9,yy*9,7)*.6f+n2(x*27,yy*27,8)*.4f,ar,ag,ab;
  if(KD){float st=n2(hh*13+k1*.7f,x*.4f,12),s2=n2(hh*34+k1,x*.7f,13),fl=ss(.72f,.93f,nz);ar=lp(.42f,.62f,st)*(.72f+.45f*s2);ag=lp(.17f,.33f,st)*(.72f+.45f*s2);ab=lp(.085f,.19f,st)*(.72f+.45f*s2);float gr=ss(.52f,.72f,n2(x*2.2f,yy*2.2f,19)*.6f+k1*.4f);ar=lp(ar,lp(.56f,.30f,gr*.6f),fl);ag=lp(ag,lp(.36f,.27f,gr*.6f),fl);ab=lp(ab,lp(.21f,.14f,gr*.6f),fl);}
  else if(SN){float st=n2(hh*16+k1*1.5f,x*.7f,12),rk=.07f+.09f*st,sn=ss(.60f,.76f,nz+(k1-.5f)*.36f+.035f*hh),wd=ss(1.5f,.9f,hh+(k1-.5f)*.5f)*ss(.50f,.70f,fb(x*.8f,yy*.8f,3,70)+.18f*(k1-.5f));ar=rk*1.02f;ag=rk;ab=rk*1.02f;ar=lp(ar,.80f,sn);ag=lp(ag,.86f,sn);ab=lp(ab,.95f,sn);ar=lp(ar,.055f,wd*.8f);ag=lp(ag,.085f,wd*.8f);ab=lp(ab,.075f,wd*.8f);}
  else{float tl=2.05f+.5f*(n2(x*.6f,yy*.6f,21)-.5f)+.3f*(k1-.5f),wood=ss(tl+.25f,tl-.25f,hh)*ss(.35f,.62f,nz+(k1-.5f)*.3f),sn=ss(3.6f,4.4f,hh+(k1-.5f)*.5f+nz*.3f)*ss(.45f,.62f,nz+(k1-.5f)*.3f),md=ss(.45f,.62f,fb(x*.45f,yy*.45f,3,70)+.10f*(k1-.5f))*ss(1.3f,.7f,hh),st=n2(hh*16+k1*1.5f,x*.7f,12);ar=.15f+.10f*st;ag=.135f+.09f*st;ab=.12f+.08f*st;float tt=.55f+.9f*n2(x*42,yy*42,24)*n2(x*17,yy*17,25)*2;ar=lp(ar,lp(.034f*tt,.20f,md),wood);ag=lp(ag,lp(.062f*tt,.24f,md),wood);ab=lp(ab,lp(.026f*tt,.075f,md),wood);ar=lp(ar,.82f,sn);ag=lp(ag,.86f,sn);ab=lp(ab,.93f,sn);}
  float ds=d*sh,cr=ar*(ds*2.15f+ao*(.28f+.10f*nz)),cg=ag*(ds*1.97f+ao*(.34f+.13f*nz)),cb=ab*(ds*1.66f+ao*(.50f+.18f*nz));float hz=1-expf(-powf(t/(KD?30:23),1.3f));hz=cl(hz*.88f,0,.88f);cr=lp(cr,KD?.66f:.50f,hz);cg=lp(cg,KD?.62f:.64f,hz);cb=lp(cb,KD?.66f:.84f,hz);R+=g8(cr*.8f);G+=g8(cg*.8f);B+=g8(cb*.8f);A+=1;}
  if(A>0){unsigned char*q=o+(y*W+c)*4;q[0]=R/A;q[1]=G/A;q[2]=B/A;q[3]=A/9*255;}}}
 FILE*f=fopen(KD?"mt2.raw":SN?"mt0.raw":"mt1.raw","wb");fwrite(o,4,W*H,f);fclose(f);return 0;}
