// Randomize events once per replay. Frame rate does not affect a sparkle's path.
static uint32_t seed;
static double noiseAt(uint32_t k){
 k+=seed;k^=k>>16;k*=0x7feb352dU;k^=k>>15;k*=0x846ca68bU;k^=k>>16;
 return (k&65535)/65536.;
}
static void twinkle(double t,int id,double x,double y,double duration,double size){
 double f=(t-.16*noiseAt(id))/duration;
 if(f<=0||f>=1)return;
 int colors[]={0xffdc83,0xfff4d9,0xffbcd3,0xd6edff};
 int r=lround(size*pow(sin(M_PI*pow(f,.72)),1.6));
 glint(round(x+6*noiseAt(id+1)-3),round(y-6*f),r,colors[(int)(4*noiseAt(id+2))]);
}
static void sky(double t){
 if(t<6.4)return;
 int slot=(int)((t-6.4)*5);
 for(int j=MAX(0,slot-5);j<=slot;j++){
  int id=800+13*j;
  double x,y;
  switch((int)(noiseAt(id+9)*4)){
   case 0:x=20+21*noiseAt(id);y=14+28*noiseAt(id+1);break;
   case 1:x=96+248*noiseAt(id);y=96+12*noiseAt(id+1);break;
   case 2:x=395+25*noiseAt(id);y=14+28*noiseAt(id+1);break;
   default:x=155+130*noiseAt(id);y=57+20*noiseAt(id+1);break;
  }
  twinkle(t-6.4-j*.2,id+3,x,y,.36+.49*noiseAt(id+6),3+4*noiseAt(id+7));
 }
}
// Soft fur tufts around a tilted exclamation mark.
static void surprised(double t){
 double u=t-4.46;if(u<=0||u>=.94+reactionHold)return;
 double scale=ease(u/.11)*(1-ease((u-.70-reactionHold)/.24))*(1+.16*sin(M_PI*unit((u-.11)/.17)));
 if(scale<.1)return;
 int x=364+round(3*sin(38*u)*exp(-5*u)),y=144-round(5*scale);
 for(int pass=0;pass<4;pass++)for(int j=0;j<19;j++){
  if(j>=13&&j<18)continue;
  int r=j==18?5:7-j/4;
  int cx=x+round((6-.54*j)*scale),cy=y+round((j*2-18)*scale);
  int c[]={0x853d39,0xf18459,0xffc66f,0xffedac};
  int radius=lround((r-pass)*scale);
  if(radius<=0)continue;
  disk(cx-pass/2,cy-pass/2,radius,c[pass]);
  if(j%3!=1&&j<13){
   int side=j%2?-1:1;
   int tip=cx+side*radius;
   pix(tip-1,cy-1,3,3,c[pass]);
   if(scale>.7){
    pix(tip+side-1,cy-2,3,2,c[pass]);
    pix(tip+2*side,cy-3,1,2,c[pass]);
   }
  }
 }
 if(scale>.7){
  pix(x+4,y-21,2,6,ivory);pix(x+3,y-16,2,3,ivory);
  pix(x-5,y+16,2,2,ivory);
 }
 if(u<.44)for(int j=0;j<3;j++)twinkle(u,300+j*7,384+j*5,119+j*12,.32,5);
}
enum { expression=0 };
static void giggle(double t){
 double u=t-laughStart;if(u<=0||u>=1.14+reactionHold)return;
 double z=ease(u/.19)*(1-ease((u-1.00-reactionHold)/.14))*(1+.09*sin(M_PI*unit((u-.19)/.21)));
 if(z<.08)return;
 int x=42,y=104-lround(2*sin(u*5));
 // Draw the tail and the rounded bubble on the same grid.
 for(int layer=0;layer<3;layer++){
  int c=layer==0?0x493348:layer==1?0xf4c5bb:0xfff8e9;
  for(int j=0;j<9-layer;j++){
   int w=round((12-j-layer)*z);
   pix(x+round((12+j+layer)*z),y+round((10+j)*z),MAX(1,w),2,c);
  }
  int h=round((15-layer)*z),w=round((34-layer)*z);
  for(int j=-h;j<=h;j++){
   int k=h-abs(j);
   int side=w-round((k==0?7:k<3?4:k<5?2:k<8?1:0)*z);
   pix(x-side,y+j-(layer==2),2*side+1,1,c);
  }
 }
 if(z<.65)return;
 // Larger, two-point strokes stay readable on a non-Retina display.
 int bounce=round(1.15*sin(19*u));
 const char *faces[][11]={
  {"..#.......................#..",
   ".#.........................#.",
   ".#.........................#.",
   "#...######.........######...#",
   "#........#..............#...#",
   "#........#..............#...#",
   "#..........#.....#..........#",
   "#...pp.pp...#####....pp.pp..#",
   ".#.........................#.",
   ".#.........................#.",
   "..#.......................#.."},
  {"..#.......................#..",
   ".#.........................#.",
   ".#...#.................#...#.",
   "#.....##.............##.....#",
   "#.......##.........##.......#",
   "#.....##.............##.....#",
   "#....#.....#.....#.....#....#",
   "#...........#####...........#",
   ".#..pp.pp...........pp.pp..#.",
   ".#.........................#.",
   "..#.......................#.."},
  {"..#.......................#..",
   ".#.........................#.",
   ".#....###...........###....#.",
   "#....#...#.........#...#....#",
   "#...#.....#.......#.....#...#",
   "#...........................#",
   "#...pp.pp..#..#..#..pp.pp...#",
   "#.........#..#.#..#.........#",
   ".#.........##...##.........#.",
   ".#.........................#.",
   "..#.......................#.."}
 };
 for(int j=0;j<11;j++)for(int i=0;i<29;i++){
  char k=faces[expression][j][i];if(k=='.')continue;
  int l=round((2*i-29)*z),r=round((2*i-27)*z);
  int a=round((j*2-11)*z),b=round((j*2-9)*z);
  pix(x+l,y+a+bounce,r-l,b-a,k=='p'?0xf2928a:0x502e43);
 }
}
