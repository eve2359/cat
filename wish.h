// HAPPY BIRTHDAY, rounded letters on a 7 by 9 grid.
typedef struct {int x,y,u,v;} Stroke;
static const Stroke strokes[13][10]={
 {{0,0,0,8},{6,0,6,8},{0,4,6,4}}, // H
 {{0,8,0,3},{0,3,2,0},{2,0,4,0},{4,0,6,3},{6,3,6,8},{0,5,6,5}}, // A
 {{0,0,0,8},{0,0,5,0},{5,0,6,1},{6,1,6,3},{6,3,5,4},{5,4,0,4}}, // P
 {{0,0,0,8},{0,0,5,0},{5,0,6,1},{6,1,6,3},{6,3,5,4},{5,4,0,4}}, // P
 {{0,0,3,4},{6,0,3,4},{3,4,3,8}}, // Y
 {{0,0,0,8},{0,0,5,0},{5,0,6,1},{6,1,6,3},{6,3,5,4},{5,4,0,4},{5,4,6,5},{6,5,6,7},{6,7,5,8},{5,8,0,8}}, // B
 {{1,0,5,0},{3,0,3,8},{1,8,5,8}}, // I
 {{0,0,0,8},{0,0,5,0},{5,0,6,1},{6,1,6,3},{6,3,5,4},{5,4,0,4},{3,4,6,8}}, // R
 {{0,0,6,0},{3,0,3,8}}, // T
 {{0,0,0,8},{6,0,6,8},{0,4,6,4}}, // H
 {{0,0,0,8},{0,0,4,0},{4,0,6,2},{6,2,6,6},{6,6,4,8},{4,8,0,8}}, // D
 {{0,8,0,3},{0,3,2,0},{2,0,4,0},{4,0,6,3},{6,3,6,8},{0,5,6,5}}, // A
 {{0,0,3,4},{6,0,3,4},{3,4,3,8}}, // Y
};
typedef struct {double dx,dy;} Offset;
static Offset dots[13][9][7];
static NSPoint pointerPos;
static double wishTime;
static BOOL shifting;
static void resetWish(void){
 memset(dots,0,sizeof dots);wishTime=0;shifting=NO;
}
// Scalloped cloud silhouette at half-point resolution.
static void mist(int x,int y,int r,int c){
 Pixel p={c>>16,c>>8,c,255};
 for(int j=-r;j<=r;j++){
  int width=lround(sqrt(r*r-j*j));
  if(y+j<0||y+j>=PH)continue;
  for(int i=MAX(0,x-width);i<=MIN(PW-1,x+width);i++)partyPixels[y+j][i]=p;
 }
}
static const double angles[]={-1.32000,-1.02232,-0.78348,-0.57732,-0.38974,-0.12990,0.04094,0.21274,0.38975,0.57732,0.78348,1.02232,1.32000};
static void wish(double t){
 if(t<5.66)return;
 static BOOL mask[13][9][7],ready;
 if(!ready){
  for(int n=0;n<13;n++)for(int i=0;i<10;i++){
   Stroke s=strokes[n][i];int steps=MAX(abs(s.u-s.x),abs(s.v-s.y));
   for(int j=0;j<=steps&&steps;j++){
    double f=(double)j/steps;
    mask[n][lround(s.y+(s.v-s.y)*f)][lround(s.x+(s.u-s.x)*f)]=YES;
   }
  }
  ready=YES;
 }
 double dt=fmin(.06,fmax(0,t-wishTime));wishTime=t;shifting=NO;
 int tint[]={0xffddca,0xffd2e2,0xd7e3ff,0xe2daff};
 for(int pass=0;pass<5;pass++)for(int n=0;n<13;n++){
  for(int j=0;j<9;j++)for(int i=0;i<7;i++){
   if(!mask[n][j][i])continue;
   int hash=(i*47+j*79+n*43+i*j*11)%101;
   double a=(t-5.66-n*.037-hash*.0018)/.56;if(a<=0)continue;
   double f=1-ease(a);
   // Equal arc-length spacing with extra space between words.

   double a0=angles[n],theta=.82*atan2(78*sin(a0),181*cos(a0))+.025*sin(t*1.7+n);
   double dx=(i-3)*2.85,dy=(j-4)*3.28;
   int x=round(218.5+181*sin(a0)+dx*cos(theta)-dy*sin(theta));
   int y=round(101-78*cos(a0)+dy*cos(theta)+dx*sin(theta)+1.35*sin(1.45*t+1.9*n));
   Offset *p=&dots[n][j][i];
   if(!pass){
    double dx=x+1.5-pointerPos.x,dy=y+1.5-pointerPos.y,d=hypot(dx,dy);
    double strength=10*(1-ease(d/34))*(1-f);
    if(d<.5){dx=cos(hash);dy=sin(hash);d=1;}
    double k=1-exp(-dt*(strength>0?20:10));
    p->dx+=(strength*dx/d-p->dx)*k;p->dy+=(strength*dy/d-p->dy)*k;
    if(hypot(p->dx,p->dy)>.06)shifting=YES;else if(!strength)*p=(Offset){0};
   }
   x+=round(p->dx+f*(hash-50)*.85);y+=round(p->dy+f*(48+hash*.33)-5*sin(M_PI*unit(a)));
   if(a<.32){if(pass==2)disk(x,y,1+hash%2,0xfff3df);continue;}
   int cx=2*x+3+hash%2,cy=2*y+3+(hash/3)%2;
   int radius=round((5+((hash/4+i*3+j*5)%2))*(.45+.55*ease((a-.32)/.5)));
   if(pass==0)mist(cx,cy+2,radius+1,0x8880ac);
   if(pass==1)mist(cx,cy+1,radius+1,tint[n%4]);
   if(pass==2)mist(cx,cy-1,radius,0xfff6ec);
   if(pass==3)mist(cx-1,cy-2,MAX(1,radius-2),0xffffff);
   if(pass==4&&hash%4==0)mist(cx-2,cy-3,radius/2,0xffffff);
  }
 }
}
// One small wisp at a time, detaching from a different letter on each pass.
static void wisps(double t){
 if(t<6.43)return;
 int cycle=(int)((t-6.43)/2.05),id=1200+cycle*9;
 double u=(t-6.43-cycle*2.05-.34*noiseAt(id))/1.52;
 if(u<=0||u>=1)return;
 int n=(int)(noiseAt(id+1)*6);
 static const int source[]={1,3,4,9,10,11};
 n=source[n];
 double a=angles[n];
 double x=220+181*sin(a)+(n<6?-1:1)*(10+21*u)+3*sin(5*u);
 double y=102-78*cos(a)-12-26*u;
 double size=sin(M_PI*pow(u,.74));
 for(int pass=0;pass<2;pass++)for(int k=-1;k<=1;k++){
  int r=lround((k==0?8:5)*size)-pass;
  if(r>0)mist(round(2*x+8*k*size),round(2*y+abs(k)*3-2*pass),r,pass?0xfffcf5:0xd9d5f3);
 }
}
