// Unfold, open the eyes, brace both paws, reach, then relax.
static const double wakeTime=6.52;
// As the weight shifts back, tuck each foreleg over the seated paw.
// The rear paw stays fixed under the moving wrist.
static void relaxPaws(double t){
 double near=smoothStep((t-.12)/.51),far=smoothStep((t-.04)/.53);
 double nod=sin(M_PI*smoothStep(t/.86));
 blinkFrame=t<.59?2:t<.78?1:0;
 headX=headY=0;headLeft=NO;
 tiltedFace(17,-lround(4*nod),.8*nod,0);
 blinkFrame=0;
 if(near>=1&&far>=1)return;
 static Pixel seated[H][W];memcpy(seated,stage,sizeof stage);
 memset(stage,0,sizeof stage);
 stretch(3,0);
 if(t<=0)return;
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int u=x-16,v=y-22;
  if(v<162||u<94||u>145){stage[y][x]=seated[y][x];continue;}
  double fold=u<113?near:far;
  int cx=u<113?103:123;
  int ex=u<113?100:121;
  int mid=ex+lround((cx-ex)*smoothStep((v-167.)/20.));
  int top=159+lround(24*fold)+abs(u-mid)/3;
  int w=lround((u<113?13:24)*(1-fold));
  if(u>=113)mid+=lround(4*fold);
  if(fold>=1||v<top||abs(u-mid)>w||v>=200-lround(9*fold))stage[y][x]=seated[y][x];
 }
}
static NSBitmapImageRep *wakeFrame(double t,BOOL left,Fold start,double breath,double tail){
 memset(stage,0,sizeof stage);
 if(t<2.04){
  double f=1-smoothStep(t/2.04);
  restPose(start.depth*f,start.tuck*f,start.sweep*f,breath*f,tail*f);
 }else if(t<2.65){
  return sprite(t<2.19||t>=2.53?8:7,left);
 }else if(t<5.45){
  double phase;
  if(t<2.97)phase=smoothStep((t-2.65)/.32);
  else if(t<4.09)phase=1+6*smoothStep((t-2.97)/1.12);
  else if(t<4.45)phase=7;
  else phase=7-4*smoothStep((t-4.45)/1.);
  stretch(phase,smoothStep((t-2.65)/.28)*smoothStep((5.45-t)/.34));
 }else relaxPaws(t-5.45);
 return stageBitmap(left);
}
