enum { PW=880,PH=520, plum=0x45253f,rose=0xfa5476,wine=0xad3158,melon=0xffa09c,ivory=0xfff5d7,butter=0xffd250,amber=0xe78a37,mint=0x58dfcb,sea=0x278fa0,lav=0xbb96ff };
static Pixel partyPixels[PH][PW],kit[250][250];
static void loadKit(NSString *path){
 NSBitmapImageRep *b=(id)[NSBitmapImageRep imageRepWithContentsOfFile:path];
 CGColorSpaceRef s=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
 CGContextRef ctx=CGBitmapContextCreate(kit,250,250,8,1000,s,kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
 CGContextSetInterpolationQuality(ctx,kCGInterpolationNone);
 CGContextDrawImage(ctx,CGRectMake(0,0,250,250),b.CGImage);CGContextRelease(ctx);CGColorSpaceRelease(s);
}
static double unit(double a){return fmax(0,fmin(a,1));}
static double ease(double a){a=unit(a);return a*a*(3-2*a);}
static void pix(int x,int y,int w,int h,int c){
 Pixel p={c>>16,c>>8,c,255};
 for(int j=MAX(0,y*2);j<MIN(PH,(y+h)*2);j++)for(int i=MAX(0,x*2);i<MIN(PW,(x+w)*2);i++)partyPixels[j][i]=p;
}
static void disk(int x,int y,int r,int c){
 for(int j=-r;j<=r;j+=2){int w=round(sqrt(r*r-j*j));pix(x-w,y+j,2*w+2,2,c);}
}
static void glint(int x,int y,int r,int c){
 if(r<2)return;
 pix(x-1,y-r,2,2*r,c);pix(x-r,y-1,2*r,2,c);pix(x-2,y-2,4,4,ivory);
 if(r>6)pix(x-1,y-2,2,4,0xffffff);
}
static const double reactionHold=.52;
static const double laughStart=6.04;
static const double followDelay=.52+(6.04-4.57);
#include "reactions.h"
#include "accents.h"
#include "wish.h"
static void launcher(int sign,double t){
 double a=t-(sign>0?.04:.13);
 if(a<=0)return;
 double grow=ease(a/.25)+.14*sin(M_PI*unit((a-.25)/.21));
 double u=t-4.42;
 int base=sign>0?54:380;
 int recoil=u>0?round(6*exp(-12*u)*sin(22*u)):0;
 if(a<.54)for(int i=-1;i<=1;i+=2){
  glint(base+i*(9+19*ease(a/.5)),201-32*ease(a/.54),(4+3*noiseAt(23+sign+i*4))*sin(M_PI*pow(a/.54,.7+noiseAt(14+sign+4*i))),i>0?butter:melon);
 }
 for(int y=0;y<19;y++){
  int w=3+y/3;
  for(int x=-w;x<=w;x++){
   int c=abs(x)==w||!y||y==18?plum:y==17?butter:y==16?amber:y==15?plum:
   ((y+x/2+12)%7<3?(x<0?ivory:butter):(x<0?rose:wine));
   pix(base+sign*lround(grow*((y-recoil)*1.18+x*1.7))-1,203-lround(grow*((y-recoil)*2.1-x*1.25)),3,3,c);
  }
 }
 disk(base,206,7,plum);disk(base,205,5,amber);disk(base,204,3,butter);
 pix(base-11,209,23,4,plum);pix(base-8,209,17,2,wine);
 if(u>=0&&u<.16)glint(base+sign*24,160,14*(1-u/.16),butter);
}
static void buzzer(double t){
 double a=t-.32;if(a<=0)return;
 int y=214-round(7*ease(a/.2)+3*sin(M_PI*unit((a-.2)/.22)));
 int d=round(3*(ease((t-4.32)/.10)-ease((t-4.68)/.15)));
 if(a<.57)for(int i=-1;i<=1;i+=2)
  glint(154+i*(6+12*ease(a/.56)),215-20*ease(a/.56),(3+3*noiseAt(33+i))*sin(M_PI*pow(a/.57,.68+noiseAt(28+i))),butter);
 int h=MIN(7,221-y);
 pix(143,221-h,22,h,plum);pix(145,222-h,18,h-3,0x857495);
 pix(146,222-h,7,1,0xd2c7dc);pix(157,222-h,4,2,d==3?mint:butter);
 pix(145,y+d+2,18,6-d,plum);pix(148,y+d,12,4,plum);
 pix(147,y+d+3,14,4-d,wine);pix(149,y+d+2,10,3,rose);pix(150,y+d+2,4,1,ivory);
 if(t>3.35&&t<3.94){pix(153,195,2,6,butter);pix(144,198,3,3,butter);pix(163,198,3,3,butter);}
}
static void drawEve(double t){
 memset(stage,0,sizeof stage);
 tailPhase=breathLevel(t,3);
 {
  double beat=t-followDelay;
  double up=ease((beat-5.84)/.36)*(1-ease((beat-7.72)/.45));
  double caught=ease((beat-5.57)/.15)*(1-ease((beat-6.03)/.27));
  headY=lround(-7*up+3*ease((t-3.65)/.18)*(1-ease((t-4.68)/.28)));
  headX=lround(4*up-5*caught);headLeft=NO;
  blinkFrame=((t>4.43&&t<4.55)||(beat>5.61&&beat<5.76))?2:0;
  lookAt(caught>.35?14:20);
  headX=headY=blinkFrame=0;
  if(t>=3.76&&t<5.23){
   static Reach a[]={{105,185,95,163,0},{116,171,97,162,0},{133,157,100,164,0},{150,137,110,160,0},{159,130,116,157,0},{166,129,120,154,0},{169,136,122,156,0},{170,155,123,163,0},{170,177,126,172,0}};
   double n=t<4.20?5*ease((t-3.76)/.44):t<4.42?5+3*ease((t-4.2)/.22):t<4.68?8:8*(1-ease((t-4.68)/.55));
   int j=MIN(7,(int)n);double f=n-j;Reach p=a[j],q=a[j+1];
   foreleg((Reach){round(p.x+(q.x-p.x)*f),round(p.y+(q.y-p.y)*f),round(p.ex+(q.ex-p.ex)*f),round(p.ey+(q.ey-p.ey)*f),0},1);
  }
 }
 int breath=breathLevel(t,3);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  Pixel p=stage[y][x];if(p.a<90)continue;
  int xx=94+lround(x*1.125),yy=194+lround(y*1.125)-lround(breath*unit((220-y)/80.));
  for(int j=0;j<2;j++)for(int i=0;i<2;i++)partyPixels[yy+j][xx+i]=p;
 }
}
// Contact poses in source pixels. Each weight transfer ends on a planted paw.
typedef struct { double time,shoulder,hip,chin,load,lead,nearFoot,farFoot,nearLift,farLift; } Landing;
static Landing contact(double w){
 static const Landing keys[]={
  {-.20,-3,-4,-3,0,0,0,0,0,0},
  {0,0,0,0,0,0,0,0,0,0},
  {.075,19,12,14,-2,0,-3,2,0,0},
  {.15,28,18,28,-4,-3,-5,3,0,0},
  {.24,16,12,21,-7,-5,-5,3,0,0},
  {.32,10,7,10,-8,-9,-10,3,6,0},
  {.42,18,10,17,-13,-16,-14,3,0,0},
  {.50,19,11,22,-12,-15,-14,3,0,0},
  {.65,8,5,10,2,1,-14,7,0,5},
  {.76,13,7,12,8,11,-13,10,0,0},
  {.83,14,7,15,7,10,-11,10,0,0},
  {1.00,5,3,7,1,2,-3,5,2,0},
  {1.13,2,1,2,0,0,0,1,0,0},
  {1.22,0,0,0,0,0,0,0,0,0}};
 for(int i=1;i<sizeof keys/sizeof *keys;i++)if(w<=keys[i].time){
  Landing k=keys[i-1],n=keys[i];double f=ease((w-k.time)/(n.time-k.time));
  #define POSE(field) k.field+=(n.field-k.field)*f
  POSE(shoulder);POSE(hip);POSE(chin);POSE(load);POSE(lead);
  POSE(nearFoot);POSE(farFoot);POSE(nearLift);POSE(farLift);
  #undef POSE
  return k;
 }
 return (Landing){0};
}
static double flinch(double t){double u=t-4.46;return u>0&&u<.28?9*sin(M_PI*u/.28):0;}
static void drawGolden(double t){
 double w=t-.56,u=t-4.46;
 double fall=w<0?255*(1-pow(t/.56,2)):0;
 Landing k=contact(w);
 double twitch=u>=0&&u<.55?sin(22*u)*exp(-4*u):0;
 double jump=flinch(t);
 double left=glance(t),up=admire(t);
 int breath=breathLevel(t,3.6);
 for(int y=0;y<=442;y++)for(int x=484;x<796;x++){
  double xx=x-515,yy=y-228+fall+jump;
  if(yy<0||yy>218||xx<0||xx>=249)continue;
  if(w<1.22){
   double foot=ease((yy-166)/28)*ease((133-xx)/27);
   double hip=ease((xx-102)/80);
   double head=ease((136+k.shoulder-yy)/32)*(1-hip);
   double shoulder=(1-hip)*k.shoulder+hip*k.hip;
   double sink=shoulder*unit((208-yy)/(208-146-shoulder));
   double dx=(1-head)*k.load*(1-.7*hip)+head*k.lead;
   double dy=sink+(k.chin-sink)*head;
   double base=dx*(1-foot)+k.hip*.22*hip*unit((211-yy)/36);
   double l=82+base+k.nearFoot*foot,r=82+base+k.farFoot*foot;
   double near=xx<=l?1:xx>=r?0:(r-xx)/(r-l);
   double lift=(near*k.nearLift+(1-near)*k.farLift)*foot;
   if(xx>l&&xx<r&&foot>0){
    if(yy-dy>=194+5*fabs(2*near-1))continue;
    xx=82;
   }else xx-=base+foot*(near*k.nearFoot+(1-near)*k.farFoot);
   yy+=lift-dy;
  }
  yy+=breath*unit((207-yy)/86);
  if(yy<0||yy>216||xx<0||xx>=249)continue;
  if(yy<54 && (xx<62 || xx>119)){
   double wt=unit((54-yy)/18);
   xx+=(xx<95?1:-1)*twitch*16*wt;
   yy-=wt*(twitch*14+MAX(0.,twitch)*7);
  }
  int ix=lround(xx),iy=lround(yy);if(ix<0||ix>=250||iy<0||iy>=250)continue;
  Pixel p=kit[iy][ix];
  if(p.a<100)continue;
  if(left>0||up>0)p=goldenEye(p,ix,iy,left,up);
  if(u>0&&u<.46+reactionHold&&iy>=74&&iy<=94&&(abs(ix-64)<12||abs(ix-105)<12)){
   int ex=ix<85?64:105,r=(ix-ex)*(ix-ex)+(iy-84)*(iy-84);
   double open=1-ease((u-.20-reactionHold)/.26);
   if(abs(iy-84)>9*open){partyPixels[y][x]=p;continue;}
   if(r<=91)p=r>65?(Pixel){58,36,28,255}:r>26?(Pixel){149,177,113,255}:(Pixel){43,33,28,255};
   if(abs(ix-ex+3)<2&&abs(iy-81)<2)p=(Pixel){255,248,218,255};
  }
  partyPixels[y][x]=p;
 }
}
#include "styles.h"
static void gateau(double t){
 double a=t-1.82;if(a<0)return;
 double h=a<.38?1.13*(1-pow(1-a/.38,3)):1+.13*cos((a-.38)*15)*exp(-5*(a-.38));
 int y=218-lround(h*(cakeStyle==2?49:42));
 if(h>.04&&cakeStyle==1)cocoa(y,h);
 else if(h>.04&&cakeStyle==2)night(y,h);
 else if(h>.04){
  pix(181,215,78,6,plum);pix(184,215,72,3,0xffdfbc);
  pix(184,y,72,216-y,plum);pix(187,y+3,66,212-y,0xf49c71);
  pix(189,y+3,57,211-y,0xffd091);
  pix(187,y+round(18*h),66,round(12*h),wine);
  pix(187,y+round(21*h),66,round(8*h),0xfff4da);
  for(int i=0;i<6;i++)disk(193+i*11,y+round(21*h),2,rose);
  for(int i=0;i<7;i++){
   int r=(i%2?6:4);
   disk(190+i*10,y+round((i%2?11:8)*h),round(r*h),wine);
   disk(190+i*10,y+round((i%2?9:6)*h),round(r*h),0xfff0dd);
  }
  pix(184,y-1,72,round(10*h),0xfff0dd);pix(184,y-2,72,3,plum);
  pix(187,y+1,66,3,0xffc0c5);
  for(int i=0;i<5;i++){
   int k=192+14*i;
   disk(k,y-2,round(6*h),plum);disk(k,y-2,round(4*h),i%2?ivory:rose);
   if(i%2==0){pix(k-2,y-4,2,2,ivory);pix(k-1,y-9,4,4,sea);pix(k+2,y-10,4,2,mint);}
  }
  for(int i=0;i<5;i++)pix(194+i*12,y+round(36*h),4,2,i%2?wine:rose);
 }
 candles(t,y,pointerPos);
 for(int j=0;j<16;j++){
  double f=(a-.06-1.15*noiseAt(41+j))/(.35+.54*noiseAt(63+j));
  if(f<=0||f>=1)continue;
  glint(220+(j%2?1:-1)*(22+28*noiseAt(87+j)),196-54*noiseAt(110+j)-20*f,round((5+j%4)*sin(M_PI*f)),j%3?butter:ivory);
 }
}
static void partyHat(double t){
 if(t>3.02){
  double v=t-3.02;
  int x=305,y=136-round(.5*(flinch(t)+breathLevel(t,3.6)));
  int drop=v<.58?round(-165*(1-pow(v/.58,2))):round(-6*MAX(0.,sin((v-.58)*16))*exp(-8*(v-.58)));
  y+=drop;
  // Stagger the tufts on the rolled cuff and pom. Shadow sits on the fur.
  int tilt=round(flinch(t)*.32);
  if(drop>=-1)for(int i=-12;i<=11;i++)for(int j=0;j<3;j++){
   int py=2*(y+2+i/5)+j,px=2*(x+i);
   for(int k=0;k<2;k++){
    Pixel *p=&partyPixels[py][px+k];p->r*=.88;p->g*=.77;p->b*=.72;
   }
  }
  static const char *cone[]={
   "..........oo.....",
   ".........oaco....",
   "........oaarco...",
   ".......oaryrco...",
   "......oaryyyco...",
   ".....oaarrYrrco..",
   "....oaarrrrrrco..",
   "...oaayrraarrco..",
   "..oaryyyraaryco..",
   "..orrrYrrrrryco..",
   "..ooorrrrrrrrco..",
   ".....ooooorrcco..",
   "..........ooooo.."};
  for(int j=0;j<13;j++)for(int i=0;i<17;i++){
   char k=cone[j][i];if(k=='.')continue;
   int c=k=='o'?0x733f32:k=='a'?0xffa392:k=='r'?0xe96d65:k=='c'?0xb54948:k=='y'?0xffdf89:0xfff1ce;
   pix(x-16+i*2+round(tilt*(12-j)/12.),y-24+j*2,2,2,c);
  }
  for(int pass=0;pass<3;pass++)for(int i=0;i<7;i++){
   int h[]={-3,-3,-2,0,0,1,2};
   int r=4+(i%3==1);
   disk(x-12+4*i,y+h[i]-1-pass/2,r-pass,pass==0?0x854836:pass==1?0xe8b384:0xffedcc);
  }
  for(int i=0;i<7;i++)pix(x-13+i*4,y-7+i+(i%2),3,2,0xfff7df);
  double lag=sway(t,3.60,5.8)+sway(t,4.46,-7.2)+sway(t,4.74,4.2);
  int cx=x+6+tilt+lround(lag),cy=y-26+lround(.42*fabs(lag));
  const char *puff[]={
   "...ss.ss....",
   "..shhshhs...",
   ".shhhhhhhss.",
   "shhwwhhhhhhs",
   "shwwwhhhyys.",
   ".shhhhhhhhys",
   "shhhhhhyyyys",
   ".syyhhyyyys.",
   ".syyyyybbbs.",
   "..sbbbybbs..",
   "....ss.ss..."};
  for(int j=0;j<11;j++)for(int i=0;i<12;i++){
   char k=puff[j][i];if(k=='.')continue;
   pix(cx-9+(i*3)/2,cy-8+(j*3)/2,2,2,k=='s'?0x9e5436:k=='b'?0xdc8647:k=='y'?0xffbf60:k=='h'?0xffdf91:ivory);
  }
 }
 for(int j=0;j<5;j++)twinkle(t-3.56-.078*j,200+5*j,305+(j%2?1:-1)*(19+12*noiseAt(151+j)),98+33*noiseAt(171+j),.42,3+4*noiseAt(190+j));
}
static void celebrate(double t){
 int cols[]={rose,butter,mint,lav,ivory,0xff8346,0x82c6ff};
 for(int i=0;i<62;i++){
  int side=i%2?1:-1;
  double a=t-4.42-(i%11)*.014;if(a<0||a>2.65)continue;
  double v=173+(i*73%112),g=225+(i*17%60);
  double speed=145+(i*193%338);
  double x=(side>0?77:357)+side*(speed*.81*(1-exp(-1.18*a)))+9*sin(8*a+i)*unit(a*2);
  double y=164-v*a+.5*g*a*a;
  int col=cols[i%7];
  if(y>224||y<3)continue;
  if(i<6){
   for(int j=0;j<15;j++){
    int xx=x+4*sin(j*.52+i+a*6)-side*j*1.85*unit(1.2-a),yy=y+j*1.55;
    if(yy<221&&a>j*.006)pix(xx,yy,3,3,j%8<2?ivory:col);
   }
  }else if(i%9==0)glint(x,y,4,col);
  else pix(x,y,2+fabs(4*cos(i+8*a)),2+fabs(5*sin(i+8*a)),col);
 }
}
static NSBitmapImageRep *scene(double t){
 memset(partyPixels,0,sizeof partyPixels);
 launcher(1,t);launcher(-1,t);gateau(t);buzzer(t);drawEve(t);celebrate(t);drawGolden(t);partyHat(t);wisps(t-followDelay);wish(t-followDelay);sky(t-followDelay);surprised(t);giggle(t);
 NSBitmapImageRep *r=[[NSBitmapImageRep alloc]initWithBitmapDataPlanes:NULL pixelsWide:PW pixelsHigh:PH bitsPerSample:8 samplesPerPixel:4 hasAlpha:YES isPlanar:NO colorSpaceName:NSDeviceRGBColorSpace bytesPerRow:PW*4 bitsPerPixel:32];
 memcpy(r.bitmapData,partyPixels,sizeof partyPixels);r.size=NSMakeSize(PW/2,PH/2);return r;
}
