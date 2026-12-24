#import "sprites.h"
static int breathLevel(double elapsed,double period){
 double phase=fmod(MAX(0,elapsed)/period,1.);
 double f=phase<.4?phase/.4:MAX(0.,(.94-phase)/.54);
 return (int)lround(2-2*cos(f*M_PI));
}
#import "party.h"
int main(){@autoreleasepool{loadSprites(@"EvE.png");loadKit(@"Golden.png");
for(int i=0;i<275;i++){@autoreleasepool{double t=i/25.; pointerPos=NSMakePoint(30+(t-7)*112,103-78*sqrt(MAX(0.,1-pow((30+(t-7)*112-220)/181,2)))); NSBitmapImageRep *r=scene(t); if(t>7&&t<10.4){for(int k=0;k<12;k++){int w=MIN(k,11-k/2);pix(pointerPos.x,pointerPos.y+k,w+2,1,ink);if(w>1)pix(pointerPos.x+1,pointerPos.y+k,w,1,0xffffff);}memcpy(r.bitmapData,partyPixels,sizeof partyPixels);}fwrite(r.bitmapData,1,PW*PH*4,stdout);}}}return 0;}
