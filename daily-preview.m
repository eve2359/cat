#import "sprites.h"
typedef struct {int frame,ms;} Step;
#include "times.h"
static NSBitmapImageRep *sleepAt(double t){
 const Step *s=nap;
 while(s->frame>=0 && t*1000>=s->ms){t-=s->ms*.001;s++;}
 return sprite(s->frame<0?15:s->frame,NO);
}
int main(int argc,char **argv){@autoreleasepool{
 loadSprites(@"EvE.png");
 int id=atoi(argv[1]);double duration[]={rubTime,swishTime,peekTime,6.3,4.3,landTime};
 for(int i=0;i<(duration[id]+1.2)*30;i++){@autoreleasepool{
  double t=i/30.-.42;NSBitmapImageRep *b=nil;
  if(t<0)b=id==5?dailyFrame(Carry,0,0,0):sprite(7,0);
  else if(t>=duration[id])b=sprite(id==3?15:7,0);
  else switch(id){
   case 0:b=dailyFrame(Rub,t,1,0);break;
   case 1:b=dailyFrame(Swish,t,1,0);break;
   case 2:b=dailyFrame(Peek,t,0,0);break;
   case 3:b=sleepAt(t/1.36);break;
   case 4:b=dailyFrame(Carry,t,.77*sin(t*2.9),0);break;
   case 5:b=dailyFrame(Land,t,0,0);break;
  }
  fwrite(b.bitmapData,1,W*H*4,stdout);
 }}
}}
