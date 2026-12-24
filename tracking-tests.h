static void verifyTracking(void){
 for(int hz=30;hz<=120;hz*=2){
  Focus f={.yaw=1,.eyeX=1};
  int central=0;
  for(int i=0;i<hz;i++){
   double prev=f.yaw;
   followPointer(&f,-450,0,1./hz);
   assert(f.yaw<=prev&&prev-f.yaw<3.41/hz);
   if(i==hz/6)assert(f.eyeX<f.yaw);
   if(fabs(f.yaw)<.25)central++;
  }
  assert(f.left && central>=4&&f.yaw<-.96);
  for(int i=0;i<hz;i++)followPointer(&f,0,95,1./hz);
  assert(f.left && fabs(f.yaw)<.01&&f.pitch>.85&&f.eyeY>.85);
 }
 for(int k=-20;k<=20;k++)for(int p=-1;p<=1;p++){@autoreleasepool{
  Focus f={.yaw=k/20.,.eyeX=k/20.,.pitch=p,.eyeY=p};
  blinkFrame=k%5==0?2:0;
  NSBitmapImageRep *a=lookingFrame(f,NO),*b=lookingFrame(f,YES);
  Pixel *l=(Pixel *)a.bitmapData,*r=(Pixel *)b.bitmapData;
  for(int y=0;y<H;y++)for(int x=0;x<W;x++)assert(!memcmp(l+y*W+x,r+y*W+W-1-x,sizeof(Pixel)));
 }}
 blinkFrame=0;
 int changes=0;static Pixel prev[H][W];
 // Interrupt the fold at every frame, including the final chin tuck.
 for(int i=19;i<140;i++){@autoreleasepool{
  double t=i/30.;
  settleFrame(t,NO);
  memcpy(prev,stage,sizeof stage);
  wakeFrame(0,NO,sleepFold(t),0,0);
  assert(!memcmp(prev,stage,sizeof stage));
 }}
 for(int b=0;b<=4;b++)for(int c=0;c<=4;c++){@autoreleasepool{
  pose(SleepStart+5*b+c,NO);
  memcpy(prev,stage,sizeof stage);
  wakeFrame(0,NO,(Fold){6},b,c);
  assert(!memcmp(prev,stage,sizeof stage));
 }}
 fprintf(stderr,"PASS matching poses across interrupted sleep and all breathing frames\n");
 int unfoldSteps=0,stretchSteps=0;
 for(int i=0;i<wakeTime*30;i++){@autoreleasepool{
  wakeFrame(i/30.,NO,(Fold){6},0,0);
  // The extended pose must still match the original push-up keyframe.
  if(i==128){
   static Pixel peak[H][W];memcpy(peak,stage,sizeof stage);
   pose(145,NO);
   assert(!memcmp(peak,stage,sizeof stage));
  }
  if(i>=80&&i<=163){
   // One visible rear paw and exactly two extended front paws.
   int socks=0;BOOL white=NO;
   for(int x=45;x<155;x++){
    BOOL next=stage[22+194][16+x].r>170;
    if(next&&!white)socks++;
    white=next;
   }
   assert(socks==3);
  }
  if(i>=90&&i<=152){
   for(int x=95;x<=129;x+=34)assert(stage[22+195][16+x].a);
  }
  if(memcmp(prev,stage,sizeof stage)){
   changes++;
   if(i<61)unfoldSteps++;
   if(i>=80&&i<164)stretchSteps++;
  }
  memcpy(prev,stage,sizeof stage);
 }}
 // Both ends of the release must agree with the adjacent renderers.
 tailPhase=chestLift=0;
 wakeFrame(5.45-1e-6,NO,(Fold){6},0,0);
 memcpy(prev,stage,sizeof stage);
 wakeFrame(5.45,NO,(Fold){6},0,0);
 assert(!memcmp(prev,stage,sizeof stage));
 for(int frame=159;frame<=391;frame++){@autoreleasepool{
  wakeFrame(frame/60.,NO,(Fold){6},0,0);
  for(int y=186;y<201;y++)for(int x=76;x<86;x++)
   assert(!memcmp(&stage[22+y][16+x],&atlas[y][x],sizeof(Pixel)));
 }}
 fprintf(stderr,"PASS planted hind paw through stretch and release\n");
 int releases=0;
 for(int i=1;i<=60;i++){@autoreleasepool{
  wakeFrame(5.45+i/60.,NO,(Fold){6},0,0);
  if(memcmp(prev,stage,sizeof stage))releases++;
  memcpy(prev,stage,sizeof stage);
 }}
 lookingFrame((Focus){0},NO);
 assert(!memcmp(prev,stage,sizeof stage)&&releases>30);
 fprintf(stderr,"PASS stretch to tracking, %d release steps\n",releases);
 assert(unfoldSteps>45&&stretchSteps>50&&changes>85);fprintf(stderr,"PASS wake motion %d distinct steps\n",changes);
 fprintf(stderr,"PASS downward gaze, eye lead, turn through center, both facings at 30/60/120 Hz\n");
}
