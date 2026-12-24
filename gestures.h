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
static void pushUp(int k){
 int phase=k==22?3:k==23?5:k==24?7:k-138;
 int lift[]={-2,-5,-3,0,3,6,9,12};
 int amount=lift[phase];
 seatedHead(phase<3?1:-(phase-3),0,2);
 static Pixel base[H][W];memcpy(base,stage,sizeof(stage));
 memset(stage,0,sizeof(stage));
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int u=x-16,v=y-22;
  double w=fmax(fmin(1.,fmax(0.,(119.-v)/26)),fmin(1.,fmax(0.,(u-62.)/20)));
  if(v>155)w*=fmax(0.,(187.-v)/32.);
  int src=y+lround(amount*w);
  if(src>=0&&src<H)stage[y][x]=base[src][x];
 }
 // Forward weight straightens both wrists; the toes splay as the cat presses down.
 int load=phase<=1?phase:MIN(4,(phase+1)/2);
 for(int j=0;j<2;j++){
  int groundX=j?124+load:101-load;
  int elbowX=(j?128:94)+(j?-1:1)*(phase-3);
  for(int pass=0;pass<2;pass++)for(int t=0;t<14;t++){
   int py=168-amount+(20+amount)*t/13;
   int px=elbowX+(groundX-elbowX)*t/13;
   int r=pass?6:9;
   oval(px,py,r,r,pass?(t<3?pink:cream):ink);
  }
  int w=8+load;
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
