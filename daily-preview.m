#import "sprites.h"
int main(){@autoreleasepool{
 loadSprites(@"EvE.png");
 for(int i=0;i<288;i++){@autoreleasepool{
  double t=i/24.;
  NSBitmapImageRep *b=t<1.4?dailyFrame(Rub,t,1,0):t<2.6?dailyFrame(Swish,t-1.4,1,0):
   t<4.3?dailyFrame(Carry,t-2.6,sin(t*6),0):t<4.9?dailyFrame(Land,t-4.3,1,0):
   t<6.5?dailyFrame(Peek,t-4.9,1,0):t<8.3?dailyFrame(Yawn,t-6.5,1,0):
   sprite(MIN(15,7+(int)((t-8.3)*3.6)),0);
  fwrite(b.bitmapData,1,W*H*4,stdout);
 }}
}}
