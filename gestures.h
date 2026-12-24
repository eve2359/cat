static void seatedHead(int pitch,int shift,int blink){
 headX=shift;headY=pitch;headLeft=NO;blinkFrame=blink;
 lookAt(20);
 headX=headY=blinkFrame=0;
}
#include "foreleg.h"
#include "wave.h"
static void gesture(int k){
 if(k<101){
  greeting(k-91);
 }else if(k<116){
  // Feet are fixed during compression and lift together during flight.
  int n=k-101;
  int depth[]={3,9,15,7,0,0,0,0,0,0,0,0,0,0,0};
  int height[]={0,0,0,0,6,15,25,33,37,39,37,33,25,15,6};
  if(n<5||n>=13){
   int h=depth[n];
   for(int y=0;y<208;y++){
    int off=y<=132?h:MAX(0,(190-y)*h/58);
    int src=y-off;
    if(src>=0)part(0,0,0,src,192,src+1,0,off-height[n]);
   }
  }else{
   int c=n==5||n==12?3:2;
   int ground=c==3?184:162;
   part(4,c,0,0,192,208,c==3?-2:0,197-ground-height[n]);
  }
 }else if(k<126){
  int n=k-116;
  int tilt[]={0,1,1,0,-2,-4,-6,-5,-3,-1};
  int shift[]={0,-1,-2,-2,-1,0,2,2,1,0};
  seatedHead(tilt[n],shift[n],(n>=3&&n<=7)?2:0);
 }else{
  grooming(k-126);
 }
}
// Shoulder, collar and head rise together; the planted toes stay at y=197.
static void stretch(double phase,double press){
 static const int lift[]={-2,-5,-3,0,3,6,9,12};
 int i=MIN(6,(int)phase);
 double amount=press*(lift[i]+(phase-i)*(lift[i+1]-lift[i]));
 headLeft=NO;headX=0;blinkFrame=2;
 double pitch=press*MIN(1.,3-phase);
 tiltedFace(20,0,pitch,pitch/2);
 blinkFrame=0;
 static Pixel base[H][W];memcpy(base,stage,sizeof(stage));
 memset(stage,0,sizeof(stage));
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int u=x-16,v=y-22;
  double w=fmax(fmin(1.,fmax(0.,(119.-v)/26)),fmin(1.,fmax(0.,(u-62.)/20)));
  if(v>155)w*=fmax(0.,(187.-v)/32.);
  int src=y+lround(amount*w);
  // The hind paw stays planted beneath the moving near wrist.
  if(u<96&&v>=184){
   stage[y][x]=base[y][x];
   continue;
  }
  // Cover only the seated forelegs before the torso rises.
  // The moving arms below replace them at full width throughout the reach.
  int row=src-22;
  if(row>=163&&row<204&&u>=90&&u<146){
   int edge=195-MAX(0,(91-u)/6)-MAX(0,(u-128)/2);
   int top=u<92?181:u<96?175:u<108?165:u<117?169:u<124?165:172;
   if(row>=top){
    int c=row>=edge-4||u>138?ink:u<92||u>128?darkCoat:fur;
    if(row<edge && base[src][x].a)stage[y][x]=(Pixel){c>>16,c>>8,c,255};
    continue;
   }
  }
  if(src>=0&&src<H)stage[y][x]=base[src][x];
 }
 // Forward weight straightens both wrists; the toes splay as the cat presses down.
 int load=lround(phase<=1?phase:(phase+1)/2);
 for(int j=0;j<2;j++){
  int groundX=j?124+load:103-load;
  groundX=lround(groundX*press+(j?123:103)*(1-press));
  int elbowX=(j?128:94)+(j?-1:1)*lround(phase-3);
  elbowX=lround(elbowX*press+(j?121:100)*(1-press));
  for(int pass=0;pass<2;pass++)for(int t=0;t<14;t++){
   int py=lround(188-(20+amount)*(13-t)/13);
   int px=groundX+lround((elbowX-groundX)*(13-t)/13);
   int r=pass?6:9;
   oval(px,py,r,r,pass?(t<3?pink:cream):ink);
  }
  int w=8+lround(load*press);
  for(int dy=0;dy<=12;dy+=2){
   int span=w-(dy==0?5:dy==2||dy==12?2:0);
   for(int dx=-span;dx<=span;dx++){
    int c=abs(dx)>=span-1||dy==12?ink:dy==0||dy>=10?pink:cream;
    if(dy==0&&abs(dx)<6)c=cream; if(load>1&&dy>=6&&dy<=10&&(dx==-3||dx==4))c=0xad9098;
    for(int d=0;d<2;d++)put(16+groundX+dx,22+185+dy+d,(Pixel){c>>16,c>>8,c,255});
   }
  }
 }
}
static void pushUp(int k){stretch(k==22?3:k==23?5:k==24?7:k-138,1);}
