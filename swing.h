// Integrate once per display tick, independent of mouse event frequency.
// Positive sway moves the feet right in unmirrored sprite coordinates.
typedef struct { double x,y,vx,vy,paws; NSPoint last; } Swing;
static void advanceSwing(Swing *s,NSPoint pos,int facing,double dt){
 if(dt<=0)return;
 double u=-facing*(pos.x-s->last.x)/dt,v=(pos.y-s->last.y)/dt;
 s->last=pos;
 double tx=tanh(u/650.),ty=tanh(v/720.);
 int n=MAX(1,(int)ceil(dt*180));
 double h=dt/n;
 for(int i=0;i<n;i++){
  s->vx+=(183*(tx-s->x)-9.5*s->vx)*h;
  s->vy+=(270*(ty-s->y)-14*s->vy)*h;
  s->x+=h*s->vx;s->y+=h*s->vy;
  s->paws+=(s->x-s->paws)*(1-exp(-h*16));
 }
}
static NSBitmapImageRep *swingFrame(double t,Swing s,BOOL left){
 double lean=tanh(s.x*1.16),lift=tanh(s.y*1.2);
 double lag=tanh(1.55*s.paws-.32*s.x);
 dailyPose(Carry,t,lag);
 // Sample from the original pose each time. The grip stays steady above
 // the ears; the bib, tail and paws follow increasingly large arcs.
 static Pixel source[H][W];
 memcpy(source,stage,sizeof stage);
 memset(stage,0,sizeof stage);
 for(int y=0;y<H;y++){
  double weight=.20+.80*smoothStep((y-48.)/114.);
  double a=.252*lean*weight,c=cos(a),sn=sin(a);
  double dy=y-73.-6*lift*weight;
  for(int x=0;x<W;x++){
   double dx=x-122.;
   int px=lround(122.+dx*c-dy*sn),py=lround(73.+dy*c+dx*sn);
   if(px>=0&&px<W&&py>=0&&py<H)stage[y][x]=source[py][px];
  }
 }
 return stageBitmap(left);
}
