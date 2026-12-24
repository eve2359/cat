// Push up from the current sleep depth, then stretch with planted paws.
// Never resample the tail, haunches or paws to lengthen the torso.
static const double wakeTime=5.85;
static NSBitmapImageRep *wakeFrame(double t,BOOL left,Fold start,double breath,double tail){
 memset(stage,0,sizeof stage);
 if(t<2.22){
  double push=smoothStep((t-.12)/2.1);
  double f=1-push;
  restPose(start.depth*f,start.tuck*f,start.sweep*f,breath*f,tail*f);
 }else{
  double load=smoothStep((t-2.22)/.46)*(1-smoothStep((t-2.68)/.48));
  double reach=smoothStep((t-2.68)/1.05)*(1-smoothStep((t-4.18)/1.06));
  double release=sin(M_PI*smoothStep((t-4.96)/.78));
  int lift=lround(18*reach-3*load-3*release);
  int lean=lround(5*load-6*reach+3*release);
  int eyes=t<4.94?2:t<5.27?1:0;
  // Keep the head, bow and chest together. Only expose more dark coat
  // between the chest and the planted socks as the shoulders rise.
  part(0,eyes,0,0,192,116,lean,-lift);
  part(0,2,0,116,64,120,0,0);
  part(0,eyes,64,116,74,120,lean,-lift);
  part(0,2,0,120,74,208,0,0);
  int cut[170];
  for(int x=74;x<170;x++){
   int seam=bibEdge(x);
   cut[x]=seam;
   part(0,2,x,lift<=0?130:seam,x+1,208,0,0);
  }
  for(int y=143-lift;y<169&&lift>0;y++){
   int dx=lround(lean*smoothStep((169.-y)/30.));
   for(int x=74;x<139;x++){
    int u=x+dx;
    if(u<74||y>=cut[u]||y<cut[u-lean]-lift)continue;
    int color=x<78||x>=135||(x>=111&&x<115)?ink:x<93||x>126?darkCoat:fur;
    put(16+u,22+y,(Pixel){color>>16,color>>8,color,255});
   }
  }
  for(int x=74;x<170;x++)part(0,eyes,x,116,x+1,cut[x],lean,-lift);
 }
 return stageBitmap(left);
}
