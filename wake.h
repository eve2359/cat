// Push up from the current sleep depth, then stretch with planted paws.
// Never resample the tail, haunches or paws to lengthen the torso.
static const double wakeTime=5.15;
static NSBitmapImageRep *wakeFrame(double t,BOOL left,double depth,double breath,double tail){
 memset(stage,0,sizeof stage);
 if(t<2.22){
  double push=smoothStep((t-.12)/2.1);
  foldedPose(depth*(1-push),0,1.75*sin(M_PI*push),breath*(1-push),tail*(1-push),YES);
 }else{
  double load=smoothStep((t-2.22)/.37)*(1-smoothStep((t-2.59)/.40));
  double reach=smoothStep((t-2.59)/.93)*(1-smoothStep((t-3.82)/1.05));
  double release=sin(M_PI*smoothStep((t-4.48)/.65));
  int lift=lround(3*reach-3*load-2*release);
  int eyes=t<4.43?2:t<4.66?1:0;
  // The torso and feet keep their original outline. Lift the bib in
  // one piece, and rotate the intact head around the collar.
  part(0,2,0,119,71,130,0,0);
  part(0,2,0,130,192,208,0,0);
  for(int y=119;y<149;y++){
   int l=y<130?84:78;
   int r=y<130?135:144;
   part(0,2,l,y,r,y+1,0,-lift);
  }
  double angle=-.098*reach+.037*load;
  double c=cos(angle),s=sin(angle);
  for(int y=12;y<136;y++)for(int x=34;x<177;x++){
   if(x<71&&y>=119)continue; // Keep the raised cheek clear of the tail.
   double dx=x-110,dy=y+lift-120;
   int u=110+lround(c*dx+s*dy),v=120+lround(-s*dx+c*dy);
   if(u<43||u>=168||v<27||v>=123||(v>=119&&u<71))continue;
   int cell=(u>=79&&u<147&&v>=76&&v<98)?eyes:2;
   put(16+x,22+y,atlas[v][192*cell+u]);
  }
 }
 return stageBitmap(left);
}
