// Normalized rise, wrist load, extension and release. Use the same sleeping
// silhouette and the same seated paws as the rest of the desktop pet.
static const double wakeTime=5.15;
static NSBitmapImageRep *wakeFrame(double t,BOOL left,double depth,double breath,double tail){
 memset(stage,0,sizeof stage);
 double push=smoothStep((t-.12)/2.1);
 if(t<2.22){
  double stretch=sin(M_PI*push);
  restPose(depth*(1-push),0,1.75*stretch,breath*(1-push),tail*(1-push));
 }else{
  double load=smoothStep((t-2.22)/.37)*(1-smoothStep((t-2.59)/.40));
  double reach=smoothStep((t-2.59)/.93)*(1-smoothStep((t-3.82)/1.05));
  double settle=sin(M_PI*smoothStep((t-4.48)/.65));
  int lift=lround(15*reach-5*load-2*settle);
  int tilt=lround(-4*reach+load);
  int eyes=t<4.43?2:t<4.66?1:0;
  tailPhase=lround(3*reach);
  headX=0;headY=tilt;headLeft=NO;blinkFrame=eyes;
  lookAt(20);headY=blinkFrame=0;
  static Pixel base[H][W];
  memcpy(base,stage,sizeof stage);memset(stage,0,sizeof stage);
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   double body=MAX(smoothStep((132.-(y-22))/35.),smoothStep((x-74.)/32.));
   int v=y+lround(lift*body*smoothStep((211.-y)/49.));
   if(v>=0&&v<H)stage[y][x]=base[v][x];
  }
  tailPhase=0;
 }
 return stageBitmap(left);
}
