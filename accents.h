// Both reactions finish on the unmodified resting pose.
static double glance(double t){
 t-=followDelay;
 return ease((t-5.03)/.48)*(1-ease((t-6.20)/.45));
}
static double admire(double t){
 t-=followDelay;
 return ease((t-6.26)/.42)*(1-ease((t-7.53)/.34));
}
static Pixel goldenEye(Pixel p,int x,int y,double left,double up){
 int eye=x<85?0:1;
 int l=eye?95:59,r=eye?110:72;
 if(y<78||y>89||x<l||x>r)return p;
 int bottom=eye?(x<98?85:89):(x<64?85:88);
 int top=81-lround(1*up);
 if(y<top||y>bottom)return p;
 // Slide the pupils under stationary lids, then raise both towards the arch.
 double amount=MAX(left,up);
 int pupil=lround((eye?105:69)-left*(eye?8:7)-up*(eye?6:3));
 int dy=y-(82-lround(2*up)),dx=x-pupil;
 Pixel col=abs(dx)<=3&&dy<5?(Pixel){47,40,30,255}:
           abs(dx)>8?(Pixel){249,229,187,255}:(Pixel){158,176,118,255};
 if(dx>=-2&&dx<=-1&&dy>=0&&dy<=1)col=(Pixel){255,251,227,255};
 p.r=lround(p.r+(col.r-p.r)*amount);
 p.g=lround(p.g+(col.g-p.g)*amount);
 p.b=lround(p.b+(col.b-p.b)*amount);
 return p;
}
static double sway(double t,double hit,double amplitude){
 double u=t-hit;
 return u<0||u>1.2?0:amplitude*exp(-4.7*u)*sin(19*u);
}
static double draft[2],lastFlame;
static void resetFlames(void){draft[0]=draft[1]=lastFlame=0;}
static void candles(double t,int y,NSPoint mouse){
 double dt=fmin(.12,fmax(0,t-lastFlame));lastFlame=t;
 double grow=ease((t-1.88)/.38);if(grow<=0)return;
 for(int i=0;i<2;i++){
  int x=207+26*i,base=y-1,wick=base-lround((i?18:22)*grow);
  pix(x-3,wick,7,base-wick+1,plum);
  pix(x-2,wick+1,5,base-wick-1,i?rose:sea);
  for(int j=wick+2;j<base-2;j+=6){
   pix(x-2,j+1,3,2,ivory);pix(x+1,j,2,2,ivory);
  }
  if(grow<.75)continue;
  pix(x,wick-3,1,4,plum);
  double dx=x-mouse.x,d=hypot(dx,wick-8-mouse.y);
  double target=7*tanh(dx/6)*(1-ease(d/37));
  draft[i]+=(target-draft[i])*(1-exp(-dt*15));
  double bend=draft[i]+1.1*sin(6*t+3*i+1.8*sin(2.3*t+i))+.65*sin(13.7*t+noiseAt(2010+i)*6);
  int height=lround(11+sin(8*t+2*i+6*noiseAt(2020+i))+.8*sin(15.2*t+i)-fabs(draft[i])*.38);
  for(int j=0;j<=height;j++){
   double f=(double)j/height;
   int cx=x+lround(bend*f*f);
   int r=lround(3.9*sqrt(1-pow(2*f-1,2))*(1.3-f));
   pix(cx-r,wick-3-j,2*r+1,1,0xe57136);
   if(r>0)pix(cx-r+1,wick-3-j,2*r-1,1,0xffc54a);
   if(j>0&&j<6)pix(cx-1,wick-3-j,3,1,ivory);
  }
 }
}
