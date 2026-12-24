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
static void put(int x,int y,Pixel p){if(x>=0&&x<W&&y>=0&&y<H&&p.a)stage[y][x]=p;}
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
static void pose(int k,BOOL left){
 memset(stage,0,sizeof(stage));
 if(k>=25&&k<=32){part(left?2:1,k-25,0,0,192,208,0,0);return;}
 if(k>=GazeStart){lookAt(k-GazeStart);return;}
 if(k==7||k>=33){part(0,k==7?0:k-33,0,0,192,208,0,0);return;}
 if(k<4){int c[]={2,3,1,0};part(1,c[k],0,0,192,208,0,0);return;}
 if(k<=6){
  int h=(7-k)*3;
  part(0,0,0,117,74,208,-h,0);part(0,0,74,143,192,208,-h,0);
  part(0,0,42,0,192,116,h,h/2);
  part(0,0,75,116,160,155,h,h/2);
  return;
 }
 if(k>=22){
  int n=k-21;
  part(0,0,0,117,76,208,0,0);part(0,0,76,151,192,208,0,0);
  for(int y=0;y<n*6;y++){
    part(0,0,84,150,138,151,0,-y);
    for(int x=90;x<=131;x++)put(16+x,22+150-y,(Pixel){251,236,232,255});
  }
  part(0,0,76,123,144,151,0,-n*6);
  part(6,3,42,0,180,120,0,-n*6);part(6,3,76,120,151,125,0,-n*6);
  return;
 }
 if(k==8){part(0,1,0,0,192,208,0,0);return;}
 if(k==9){part(0,2,0,0,192,208,0,0);return;}
 int n=k>=15?6:k-9;
 int curl=k==20?6:k==19?2:0;
 int drop=k==20?-13:k==19?-10:k==21?22:6*n;
 tail(curl,drop);
 int bx=74-n*2,by=161+n;
 oval(bx,by,42,36-n/3*3,ink);oval(bx,by,39,33-n/3*3,fur);
 oval(bx-3,by+9,30,18,darkCoat);
 oval(bx-4,182,18,12,ink);oval(bx-4,182,15,9,pink);oval(bx-1,180,12,6,cream);
 int hx=5*n-(k==20?17:k==19?6:0),hy=10*n+(k==20?2:0);
 oval(108+hx/2,155+3*n,33,21,ink);oval(108+hx/2,155+3*n,30,18,cream);
 
 part(0,2,90,122,132,148,hx-7*n,hy-2*n);
 paw(103+n*3,187);paw(128+n*5,187);
 part(0,2,48,0,171,116,hx,hy);
 part(0,2,71,116,171,122,hx,hy);
}
static NSBitmapImageRep *sprite(int k,BOOL left){
 pose(k,left);
 NSBitmapImageRep *b=[[NSBitmapImageRep alloc]initWithBitmapDataPlanes:NULL pixelsWide:W pixelsHigh:H bitsPerSample:8 samplesPerPixel:4 hasAlpha:YES isPlanar:NO colorSpaceName:NSDeviceRGBColorSpace bytesPerRow:4*W bitsPerPixel:32];
 Pixel *dest=(Pixel *)b.bitmapData;
 for(int y=0;y<H;y++)for(int x=0;x<W;x++)dest[y*W+x]=stage[y][left&&!(k>=25&&k<=32)?W-1-x:x];
 return b;
}
