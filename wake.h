// Unfold, open the eyes, brace both paws, reach, then relax.
static const double wakeTime=5.85;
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
 }else return sprite(t<5.57?9:t<5.71?8:7,left);
 return stageBitmap(left);
}
