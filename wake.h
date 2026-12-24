// The chin covers the shoulders as the paws slide under the body.
// Bring the seated legs up from behind the toes before lifting the bib.
static void rise(double push,double depth,double breath,double tail){
 double f=depth/6*(1-push);
 double low=smoothStep((f-.14)/.86);

 int dx=lround(30*f),dy=lround(60*f-breath*f*.38);
 int stride=lround(21*low),sink=lround(30*low);
 // Sleep silhouette behind the rising forelegs.
 if(low>0){
  foldedPose(6*low,0,0,breath*low,tail*low,YES);
  for(int y=116;y<204;y++){
   int edge=y<144?74:y<160?64:63+(y-160)/3;
   int end=edge+lround((117-edge)*low);
   memset(&stage[22+y][16+end],0,(192-end)*sizeof(Pixel));
  }
 }
 int sole=204-lround(5*low);
 for(int y=116;y<sole;y++){
  int edge=y<144?74:y<160?64:63+(y-160)/3;
  if(!low)part(0,2,0,y,edge,y+1,0,0);
  if(y<130+sink)continue;
  int left=edge+lround((94-edge)*low);
  part(0,2,left,y,162,y+1,stride,0);
 }
 for(int j=119;j<=167;j++){
  int l=j<130?87:j<150?79:j<154?94:j<160?99:105;
  int r=j<130?134:j<150?144:j<154?137:j<160?130:123;
  int under=lround(5*f*f);
  if(j+dy-under<=186)part(0,2,l,j,r,j+1,dx,dy-under);
 }
 for(int p=0;p<2;p++)toeRows(lround(104+19*low+(20+7*low)*p),188,lround(7*(1-low)));
 part(0,2,0,0,192,116,dx,dy);
 part(0,2,74,116,171,130,dx,dy);
}
// Push up from the current sleep depth, then stretch with planted paws.
// Never resample the tail, haunches or paws to lengthen the torso.
static const double wakeTime=5.85;
static NSBitmapImageRep *wakeFrame(double t,BOOL left,double depth,double breath,double tail){
 memset(stage,0,sizeof stage);
 if(t<2.22){
  double push=smoothStep((t-.12)/2.1);
  if(push==0)restPose(depth,0,0,breath,tail);
  else rise(push,depth,breath,tail);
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
  part(0,2,0,116,74,208,0,0);
  int cut[170];
  for(int x=74;x<170;x++){
   int seam=x<80?143:x<87?148:x<96?153:x<102?158:x<108?162:
            x<116?169:x<121?165:x<128?162:x<136?155:x<145?151:143;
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
