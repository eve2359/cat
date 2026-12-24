// Positions in the original 192 x 208 cell. The outside margin allows for swing.
typedef enum {Rub,Swish,Peek,Yawn,Carry,Land} Daily;
static double smoothStep(double x){x=fmax(0,fmin(1,x));return x*x*(3-2*x);}
static void sweepTail(double swing,double down){
 for(int pass=0;pass<2;pass++)for(int i=0;i<=30;i++){
  double u=i/30.;
  int x=lround(68-46*sin(2.33*u)+swing*u*u);
  int y=lround(178-59*smoothStep(u)+down*u*u);
  int r=pass?10:13;
  oval(x,y,r,r,!pass?ink:u>.82?cream:u>.73?pink:fur);
 }
}
static void looseLeg(int x,int y,int end,int base,int shade){
 for(int pass=0;pass<2;pass++)for(int j=0;j<=14;j++){
  double f=j/14.;
  int r=pass?7:10;
  oval(round(x+(end-x)*f),round(y+(base-y)*f),r,r,!pass?ink:f>.80?pink:shade);
 }
 oval(end,base,10,8,ink);oval(end,base,7,5,cream);
 block(end-3,base+2,0xd4bdc7);
}
static void carried(double t,double drift){
 double lean=drift*13+3*sin(4*t);
 // Tail and hind legs pass behind the belly.
 for(int pass=0;pass<2;pass++)for(int k=0;k<26;k++){
  double u=k/25.;
  int x=round(85-44*sin(2.23*u)+lean*u),y=round(138+55*u+8*sin(4*u+t*4)*u);
  oval(x,y,pass?8:11,pass?8:11,pass?(u>.77?cream:fur):ink);
 }
 for(int sign=-1;sign<=1;sign+=2)
  looseLeg(99+sign*17,153,round(99+sign*23+lean),198+round(sign*2*sin(t*5)),darkCoat);
 oval(100,133,38,48,ink);oval(100,133,35,45,fur);
 oval(103,141,18,30,pink);oval(104,140,15,27,cream);
 for(int sign=-1;sign<=1;sign+=2)
  looseLeg(104+sign*16,114,round(104+sign*13+lean*.68),169+round(sign*3*sin(t*5+.7)),fur);
 part(0,0,87,124,136,144,-5,-14);
 part(0,0,43,26,168,119,-5,-10);
 part(0,0,74,119,164,124,-5,-10);
}
static void dailyPose(Daily mode,double t,double side){
 memset(stage,0,sizeof stage);headLeft=NO;tailPhase=0;
 if(mode==Carry){carried(t,side);return;}
 if(mode==Land){
  double depth=21*smoothStep(t/.11)*(1-smoothStep((t-.11)/.20))-4*sin(M_PI*MIN(1.,MAX(0.,(t-.31)/.21)));
  for(int y=0;y<208;y++){
   int dy=lround(depth*smoothStep((196-y)/75.));
   int src=y-dy;
   if(src>=0&&src<208)part(0,0,0,src,192,src+1,0,dy);
  }
  return;
 }
 if(mode==Swish){
  double f=fmin(1,t/1.08),wave=sin(f*4*M_PI)*pow(sin(M_PI*f),.4);
  seatedHead(lround(-3*sin(M_PI*f)),0,t<.17?2:0);
  for(int y=97;y<189;y++)for(int x=0;x<(y<146?72:61);x++)
   if(y>=119||x<47)stage[22+y][x+16]=(Pixel){0};
  sweepTail(27*wave,13*wave-9*fabs(wave));
 }else if(mode==Rub){
  double q=smoothStep(t/.18)*(1-smoothStep((t-1.01)/.30));
  double arc=sin(t*9.5);
  seatedHead(lround(q*side*(5+arc*2)),lround(q*side*(13+7*arc)),t>.07&&t<1.13?2:0);
  if(q>.4)for(int i=-1;i<=1;i+=2)for(int j=0;j<3;j++)
   block(110+round(side*q*(13+7*arc))+i*33+3*j,100+i*round(4*side),0xf3b1b1);
 }else if(mode==Peek){
  double q=smoothStep(t/.34)*(1-smoothStep((t-1.20)/.40));
  headX=lround(-7*q);headY=lround(-4*q);blinkFrame=t>.85&&t<.97?2:0;
  lookAt(20-lround(6*q));
 }else{
  double q=smoothStep(t/.63)*(1-smoothStep((t-1.12)/.62));
  seatedHead(lround(-4*q),0,t>.15?2:0);
  if(q>.11){
   int h=MAX(2,lround(8*q)),w=MAX(3,lround(7*q));
   int x=119+lround(2*q),y=103+h/4;
   oval(x,y,w+2,h+2,ink);oval(x,y,w,h,0x743849);
   if(h>=5)oval(x,y+h-3,w-1,2,0xf1949d);
  }
 }
 headX=headY=blinkFrame=0;headLeft=NO;
}
static NSBitmapImageRep *dailyFrame(Daily mode,double t,double side,BOOL left){
 dailyPose(mode,t,side);
 return stageBitmap(left);
}
