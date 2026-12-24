#import "sprites.h"
enum {CW=560,CH=428};
static Pixel canvas[CH][CW];
int main(){@autoreleasepool{
 loadSprites(@"EvE.png");Focus f={.yaw=1,.eyeX=1};
 for(int i=0;i<480;i++){@autoreleasepool{
  double t=i/60.,x=485-416*smoothStep((t-.55)/.18)+420*smoothStep((t-2.05)/.21)-195*smoothStep((t-3.35)/.96)-200*smoothStep((t-5.42)/.91)+391*smoothStep((t-6.45)/1.35);
  double y=162+203*smoothStep((t-3.06)/1.16)-309*smoothStep((t-5.52)/1.27)+104*smoothStep((t-7.12)/.73);
  followPointer(&f,(x-294)*.5625,(y-170)*.5625,1./60.);
  if(i%2)continue;
  lookingFrame(f,NO);
  memset(canvas,0,sizeof canvas);
  for(int r=0;r<H;r++)memcpy(&canvas[r+64][168],stage[r],sizeof stage[r]);
  for(int j=0;j<24;j++)for(int k=0;k<=MIN(j,23-j/2);k++)
   canvas[(int)y+j][(int)x+k]=k==0||k==MIN(j,23-j/2)||j==23?(Pixel){18,14,28,255}:(Pixel){255,253,247,255};
  fwrite(canvas,1,sizeof canvas,stdout);
 }}
}}
