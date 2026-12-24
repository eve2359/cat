typedef enum {Rub,Swish,Peek,Carry,Land} Daily;
static const double rubTime=3.10,swishTime=2.34,peekTime=4.60,landTime=.91;
static double smoothStep(double x){x=fmax(0,fmin(1,x));return x*x*(3-2*x);}
static int tailEdge(int y){
 if(y<144)return 75;
 if(y<159)return 65;
 return 61+(y-159)/3;
}
// Sample the original tail around its fixed attachment. Rotate the tip
// more than the base, carrying the boundary of the white fur with it.
static void originalTail(double angle,int ox,int oy){
 for(int y=81;y<202;y++)for(int x=-12;x<112;x++){
  double dx=x-66,dy=y-182;
  double a=angle*smoothStep(hypot(dx,dy)/52.);
  int sx=lround(66+dx*cos(a)+dy*sin(a)),sy=lround(182-dx*sin(a)+dy*cos(a));
  if(sy>=118&&sy<198&&sx>=0&&sx<tailEdge(sy))
   put(x+16+ox,y+22+oy,atlas[sy][sx]);
 }
}
// A common pixel grid keeps the underside of the bib and all four leg roots
// locked to the shoulders. The last few rows follow the momentum of the paws.
static Pixel coat(char c){
 switch(c){
  case '#':return atlas[195][77];
  case 'f':return atlas[156][85];
  case 's':return atlas[192][90];
  case 'w':return atlas[177][101];
  case 'p':return atlas[186][72];
  default:return atlas[183][90];
 }
}
static void tuft(int x,int y,char c){
 if(c=='.')return;
 Pixel p=coat(c);
 for(int k=0;k<3;k++)for(int j=0;j<3;j++)put(x+j+16,y+k+22,p);
}
static void hangingPaw(int cx,int top,int s,BOOL back,double t,double bend){
 static const char *rear[]={
  "..#####..",".#fffff#.","#fffffff#","#fffffff#","#ffffffd#","#dfffffd#",
  "#dfffffd#","#dfffffd#","#dffffdd#",".#dfffdd#",".#dfffdd#",".#ddffdd#",
  ".#ddfddd#",".#ddwddd#",".#pwwwdd#",".#pwwwwp#",".#pwwwww#",".#pwwwww#",
  ".#pswpwp#","..#pppp#.","...####.."};
 static const char *front[]={
  ".######..","#ffffff#.","#ffffff#.","#ffffff#.","#fffffd#.","#fffffd#.",
  "#ffwwfd#.","#ffwwwd#.","#pwwwww#.","#pwwwww#.","#pwwwww#.","#pwwwww#.",
  "#pwwwww#.","#pswpwp#.",".#pppp#..","..####..."};
 int n=back?21:16;
 for(int r=0;r<n;r++){
  double f=smoothStep((r-3.)/(n-4));
  int dx=lround(f*(bend*(back?1:.64)+s*(back?1:-2)));
  int dy=lround(f*(back?2:1)*s*sin(2.8*t+(back?0:.65)));
  for(int col=0;col<9;col++){
   char c=(back?rear:front)[r][s<0?col:8-col];
   int x=cx-13+3*col+dx,y=top+3*r+dy;
   tuft(x,y,c);
   if(r+1<n&&dy<lround(smoothStep((r-2.)/(n-4))*(back?2:1)*s*sin(2.8*t+(back?0:.65))))tuft(x,y+1,c);
  }
 }
}
static void carried(double t,double drift){
 const int rise=-18;
 double bend=drift*8+2*sin(t*2.9);
 originalTail(.12*sin(2.6*t)+drift*.16,1,rise+3);
 for(int s=-1;s<=1;s+=2)hangingPaw(104+s*23,153+rise,s,YES,t,bend);
 // A continuous, tapered dark coat behind the front paws.
 for(int r=0;r<21;r++){
  int widths[]={7,8,9,10,10,11,11,12,12,12,12,12,11,11,11,10,9,8,7,5,4};
  int w=widths[r],dx=lround(bend*.33*smoothStep(r/20.));
  for(int i=-w;i<=w;i++){
   char c=abs(i)==w||r==20?'#':r>15||abs(i)>w-3?'d':'f';
   if(r>8&&abs(i)>6&&(abs(i)<w||r>=13))c=r<14?'f':'d';
   tuft(103+dx+3*i,126+rise+3*r,c);
  }
 }
 for(int s=-1;s<=1;s+=2)hangingPaw(108+s*13,146+rise,s,NO,t,bend);
 // Keep the head, ribbon and ruff intact. Stop at the bib's lower outline.
 part(0,0,43,26,168,119,0,rise);
 part(0,0,74,119,164,144,0,rise);
 for(int y=144;y<=165;y++){
  int half=MAX(3,26-(y-144));
  part(0,0,112-half,y,112+half,y+1,0,rise);
 }
}
static void dailyPose(Daily mode,double t,double side){
 memset(stage,0,sizeof stage);headLeft=NO;tailPhase=0;
 if(mode==Carry){carried(t,side);return;}
 if(mode==Land){
  double depth=16*smoothStep(t/.21)*(1-smoothStep((t-.21)/.34))-3*sin(M_PI*MIN(1.,MAX(0.,(t-.55)/.36)));
  for(int y=0;y<208;y++){
   int dy=lround(depth*smoothStep((196-y)/75.));
   int src=y-dy;
   if(src>=0&&src<208)part(0,0,0,src,192,src+1,0,dy);
  }
  return;
 }
 if(mode==Swish){
  double f=smoothStep(t/swishTime);
  double wave=sin(4*M_PI*f)*(.92-.28*f);
  originalTail(.49*wave,0,0);
  for(int y=0;y<208;y++){
   int start=y<118||y>=198?0:tailEdge(y);
   part(0,0,start,y,192,y+1,0,0);
  }
 }else if(mode==Rub){
  double wait=smoothStep(t/.32)*(1-smoothStep((t-.5)/.45));
  double u=.5*smoothStep((t-.44)/.99)+.5*smoothStep((t-1.75)/1.08);
  double arc=2*M_PI*u, lift=(1-cos(arc))*.5;
  headX=round(side*(9*sin(arc)-4*wait));
  headY=round(-3*lift+side*1.4*sin(arc));
  blinkFrame=t<.76||t>2.73?0:t<.94||t>2.45?1:2;
  lookAtRaised(t<.75?14:20,round(9*lift));
  // Raise the bib with the chin, keeping the base of the chest planted.
  for(int y=114;y<165;y++){
   int d=round(6*lift*smoothStep((165-y)/28.));
   if(!d)continue;
   for(int x=76;x<147;x++)stage[y+22][x+16]=stage[y+22+d][x+16];
  }
 }else if(mode==Peek){
  double q=smoothStep(t/.85)*(1-smoothStep((t-3.52)/1.08));
  headX=lround(-7*q);headY=lround(-4*q);blinkFrame=t>2.13&&t<2.36?2:0;
  lookAt(20-lround(6*q));
 }
 headX=headY=blinkFrame=0;headLeft=NO;
}
static NSBitmapImageRep *dailyFrame(Daily mode,double t,double side,BOOL left){
 dailyPose(mode,t,side);
 return stageBitmap(left);
}
