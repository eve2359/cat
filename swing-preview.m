#import "sprites.h"
#include "swing.h"
enum {SW=660,SH=334};
static Pixel canvas[SH][SW];
static NSPoint pathAt(double t){
 double x=196+250*smoothStep((t-.35)/1.95);
 x-=295*smoothStep((t-2.92)/.27);
 x+=345*smoothStep((t-4.24)/.36)-320*smoothStep((t-4.60)/.39);
 double y=87+62*smoothStep((t-5.9)/.24)-62*smoothStep((t-6.62)/.25);
 return NSMakePoint(x,y);
}
int main(){@autoreleasepool{
 loadSprites(@"EvE.png");
 Swing s={.last=pathAt(0)};
 for(int k=0;k<480;k++){@autoreleasepool{
  double t=k/60.;NSPoint p=pathAt(t);
  advanceSwing(&s,p,1,1./60.);
  if(k%2)continue;
  swingFrame(t,s,NO);
  for(int y=0;y<SH;y++)for(int x=0;x<SW;x++)canvas[y][x]=(Pixel){41,38,56,255};
  int cx=round(p.x),cy=round(218-p.y);
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   Pixel src=stage[y][x];
   if(src.a>120)canvas[cy+y-73][cx+x-122]=src;
  }
  for(int j=0;j<21;j++)for(int i=0;i<=MIN(j,20-j/2);i++)
   canvas[cy+j][cx+i]=i==0||i==MIN(j,20-j/2)||j==20?(Pixel){18,14,28,255}:(Pixel){255,253,247,255};
  fwrite(canvas,1,sizeof canvas,stdout);
 }}
}}
