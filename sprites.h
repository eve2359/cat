#import <Cocoa/Cocoa.h>
#include <stdint.h>
enum {W=224,H=240};
typedef struct {uint8_t r,g,b,a;} Pixel;
static Pixel atlas[2288][1536], stage[H][W];
static void loadSprites(NSString *path){
 NSBitmapImageRep *rep=(NSBitmapImageRep *)[NSBitmapImageRep imageRepWithContentsOfFile:path];
 assert(rep.pixelsWide==1536 && rep.pixelsHigh==2288);
 CGColorSpaceRef space=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
 CGContextRef c=CGBitmapContextCreate(atlas,1536,2288,8,1536*4,space,kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
 CGContextDrawImage(c,CGRectMake(0,0,1536,2288),rep.CGImage);CGContextRelease(c);CGColorSpaceRelease(space);
}
static void put(int x,int y,Pixel p){if(x<0||x>=W||y<0||y>=H||!p.a)return;
 Pixel bg=stage[y][x];int a=255-p.a;
 stage[y][x]=(Pixel){MIN(255,p.r+bg.r*a/255),MIN(255,p.g+bg.g*a/255),MIN(255,p.b+bg.b*a/255),p.a+bg.a*a/255};}
static void part(int row,int col,int l,int t,int r,int b,int dx,int dy){
 for(int y=t;y<b;y++)for(int x=l;x<r;x++)put(16+x+dx,22+y+dy,atlas[row*208+y][col*192+x]);
}
// Integer grid for paws, haunches and articulated tail.
static void oval(int x,int y,int w,int h,int rgb){
 Pixel color={rgb>>16,rgb>>8,rgb,255};
 for(int a=-w;a<=w;a+=3)for(int b=-h;b<=h;b+=3)
 if(a*a*h*h+b*b*w*w<=w*w*h*h)for(int i=0;i<3;i++)for(int j=0;j<3;j++)put(x+a+i+16,y+b+j+22,color);
}
enum { ink=0x19151e,fur=0x473e50,darkCoat=0x322938,cream=0xfbece8,pink=0xd5bec6 };
static void paw(int x,int y){
 oval(x,y,15,12,ink);oval(x,y,12,9,pink);oval(x,y-3,9,6,cream);
 oval(x+3,y+3,1,3,0xb39aa6);
}
static void tail(int curl,int drop){
 int x[]={62,41,27,21,22,30,43,54},y[]={180,175,164,149,135,126,121,122};
 for(int pass=0;pass<2;pass++)for(int i=0;i<8;i++){
  int tx=x[i]+(i>3?(i-3)*curl:0),ty=y[i]+(i>1?drop*(i-1)/6:0);
  int r=pass?12:15;
  oval(tx,ty,r,r,pass?(i>=6?cream:i==5?pink:fur):ink);
 }
}
#include "gaze.h"
#include "lookat.h"
#include "brake.h"
#include "repose.h"
#include "gestures.h"
static int chestLift;
static void breatheChest(void){
  if(chestLift){
   int h=lround(.5*chestLift),rib=lround(.75*chestLift);
   for(int y=0;y<191;y++)for(int x=0;x<W;x++){
    int dy=y<138&&(x>89||y<128)?h:0;
    if(y>=138&&x>89)dy=y<147?h:lround(rib*fmin(1.,(191-y)/19.));
    if(dy)stage[y][x]=stage[y+dy][x];
   }
  }
}
static void pose(int k,BOOL left){
 memset(stage,0,sizeof(stage));
 int ribLift=0;
 if(k>=SleepStart&&k<GazeStart){int id=k-SleepStart;resting(15,id/5,id%5);return;}
 if(k>=WashStart&&k<SleepStart){grooming(k-WashStart);return;}
 if(k>=WaveStart&&k<WashStart){greeting(k-WaveStart);return;}
 if(k>=138&&k<=145){pushUp(k);return;}
 if(k>=91&&k<138){gesture(k);return;} if(k>=53&&k<=57){
  int h=k-53;
  for(int y=0;y<208;y++)for(int x=0;x<192;x++){
   double factor=y<117?.5:(x<75?0:(y<124?.5:.75*fmin(1.,fmax(0.,(169-y)/18.))));
   int src=y+lround(factor*h);
   put(x+16,y+22,atlas[src][x]);
  }
  return;
 }
 if(k>=58&&k<=62){ribLift=k-58;k=15;}
 if(k>=25&&k<=32){part(left?2:1,k-25,0,0,192,208,0,0);return;}
 if(k>=39&&k<53){skid(k-39);return;}
 if(k>=63&&k<86){
  int r=k<67?3:k<72?4:k<80?5:8;
  int col=k-(r==3?63:r==4?67:r==5?72:80);
  part(r,col,0,0,192,208,0,0);return;
 }
 if(k>=86&&k<91){
  int cell[]={0,3,2,2,3}, lift[]={-5,-7,4,3,8};
  part(4,cell[k-86],0,0,192,208,0,lift[k-86]);return;
 }
 if(k>=GazeStart){
  lookAt(k-GazeStart);
  breatheChest();
  return;
 }
 if(k==7||k>=33){part(0,k==7?0:k-33,0,0,192,208,0,0);return;}
 if(k<4){int c[]={2,3,1,0};part(1,c[k],0,0,192,208,0,0);return;}
 if(k<=6){
  int h=(7-k)*3;
  part(0,0,0,117,74,208,-h,0);part(0,0,74,143,192,208,-h,0);
  part(0,0,42,0,192,116,h,h/2);
  part(0,0,75,116,160,155,h,h/2);
  return;
 }
 if(k>=22){pushUp(k);return;}
 if(k==8){part(0,1,0,0,192,208,0,0);return;}
 if(k==9){part(0,2,0,0,192,208,0,0);return;}
 resting(k,ribLift,0);
}
static NSBitmapImageRep *stageBitmap(BOOL mirror){
 NSBitmapImageRep *b=[[NSBitmapImageRep alloc]initWithBitmapDataPlanes:NULL pixelsWide:W pixelsHigh:H bitsPerSample:8 samplesPerPixel:4 hasAlpha:YES isPlanar:NO colorSpaceName:NSDeviceRGBColorSpace bytesPerRow:4*W bitsPerPixel:32];
 Pixel *dest=(Pixel *)b.bitmapData;
 for(int y=0;y<H;y++)for(int x=0;x<W;x++)dest[y*W+x]=stage[y][mirror?W-1-x:x];
 return b;
}

static NSBitmapImageRep *sprite(int k,BOOL left){
 pose(k,left);
 return stageBitmap(left&&!(k>=25&&k<=32));
}
#include "daily.h"

static const double settleTime=4.65;
typedef struct {double depth,tuck,sweep;} Fold;
static Fold sleepFold(double t){
 double down=smoothStep((t-.62)/2.29);
 double tuck=smoothStep((t-2.86)/.73)*(1-smoothStep((t-3.62)/.91));
 double sweep=smoothStep((t-2.72)/.88)*(1-smoothStep((t-3.60)/1.04));
 return (Fold){6*down,10*tuck,3.7*sweep};
}
static NSBitmapImageRep *settleFrame(double t,BOOL left){
 if(t<.62)return sprite(t<.25?7:t<.43?8:9,left);
 memset(stage,0,sizeof stage);
 Fold pose=sleepFold(t);
 restPose(pose.depth,pose.tuck,pose.sweep,0,0);
 return stageBitmap(left);
}

static NSBitmapImageRep *lookingFrame(Focus f,BOOL left){
 memset(stage,0,sizeof stage);
 aimHead(f);breatheChest();
 return stageBitmap(left);
}
#include "wake.h"
