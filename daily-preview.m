#import "sprites.h"
static int breath(double t){
 double phase=fmod(MAX(0,t)/4,1.);
 return lround(2-2*cos(M_PI*(phase<.4?phase/.4:MAX(0.,(.94-phase)/.54))));
}
static NSBitmapImageRep *sleepAt(double t){
 if(t<settleTime)return settleFrame(t,NO);
 t-=settleTime;
 return sprite(SleepStart+5*breath(t)+breath(t-.28),NO);
}
int main(int argc,char **argv){@autoreleasepool{
 loadSprites(@"EvE.png");
 int id=atoi(argv[1]);double duration[]={rubTime,swishTime,peekTime,8.65,4.3,landTime,wakeTime};
 for(int i=0;i<(duration[id]+1.2)*30;i++){@autoreleasepool{
  double t=i/30.-.42;NSBitmapImageRep *b=nil;
  if(t<0)b=id==6?sprite(15,0):id==5?dailyFrame(Carry,0,0,0):sprite(7,0);
  else if(t>=duration[id])b=id==6?lookingFrame((Focus){0},NO):sprite(id==3?15:7,0);
  else switch(id){
   case 0:b=dailyFrame(Rub,t,1,0);break;
   case 1:b=dailyFrame(Swish,t,1,0);break;
   case 2:b=dailyFrame(Peek,t,0,0);break;
   case 3:b=sleepAt(t);break;
   case 4:b=dailyFrame(Carry,t,.77*sin(t*2.9),0);break;
   case 6:b=wakeFrame(t,0,(Fold){6},0,0);break;
   case 5:b=dailyFrame(Land,t,0,0);break;
  }
  fwrite(b.bitmapData,1,W*H*4,stdout);
 }}
}}
