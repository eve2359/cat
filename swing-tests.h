static void verifySwing(void){
 for(int dir=-1;dir<=1;dir+=2)for(int hz=30;hz<=120;hz*=2){
  Swing slow={0},fast={0};
  double dt=1./hz;
  for(int i=1;i<=hz/2;i++){
   advanceSwing(&slow,NSMakePoint(70*i*dt,0),dir,dt);
   advanceSwing(&fast,NSMakePoint(980*i*dt,720*i*dt),dir,dt);
  }
  assert(-dir*fast.x>.6 && fabs(fast.x)>4*fabs(slow.x) && fast.y>.5);
  BOOL rebound=NO;
  for(int i=0;i<2*hz;i++){
   advanceSwing(&fast,fast.last,dir,dt);
   if(fast.x*dir>.1)rebound=YES;
  }
  assert(rebound && fabs(fast.x)<.001 && fabs(fast.y)<.001);
 }
 for(int dx=-1;dx<=1;dx++)for(int dy=-1;dy<=1;dy++){
  swingFrame(.5,(Swing){.x=dx*1.5,.y=dy*1.5,.paws=dx*1.5},NO);
  for(int x=0;x<W;x++)assert(!stage[0][x].a&&!stage[H-1][x].a);
  for(int y=0;y<H;y++)assert(!stage[y][0].a&&!stage[y][W-1].a);
 }
 int changes=0;
 for(int i=0;i<140;i++){@autoreleasepool{
  static Pixel prior[H][W];
  settleFrame(i/30.,NO);
  if(memcmp(prior,stage,sizeof stage))changes++;
  memcpy(prior,stage,sizeof stage);
 }}
 assert(changes>75);
 fprintf(stderr,"PASS swing speed, mirroring, overshoot, damping and margins. %d distinct settling steps\n",changes);
}
