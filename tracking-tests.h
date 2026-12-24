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
  int rear=-lround(27*sleepFold(t).depth/6);
  for(int y=168;y<=184;y++)for(int x=70;x<=89;x++)
   assert(!memcmp(&stage[22+y][16+x+rear],&atlas[y][384+x],sizeof(Pixel)));
 }}
 for(int b=0;b<=4;b++)for(int c=0;c<=4;c++){@autoreleasepool{
  pose(SleepStart+5*b+c,NO);
  memcpy(prev,stage,sizeof stage);
  wakeFrame(0,NO,(Fold){6},b,c);
  assert(!memcmp(prev,stage,sizeof stage));
 }}
 fprintf(stderr,"PASS continuous fur across interrupted sleep and all breathing frames\n");
 for(int i=0;i<wakeTime*30;i++){@autoreleasepool{
  wakeFrame(i/30.,NO,(Fold){6},0,0);
  if(i==120){
   // The forehead and the bow rise together at full extension.
   for(int y=60;y<143;y++)for(int x=97;x<128;x++)
    assert(!memcmp(&stage[22+y-18][16+x-6],&atlas[y][384+x],sizeof(Pixel)));
  }
  if(i>=68){
   for(int y=172;y<201;y++)for(int x=31;x<150;x++)
    assert(!memcmp(&stage[22+y][16+x],&prev[22+y][16+x],sizeof(Pixel)));
   for(int y=121;y<173;y++)for(int x=25;x<64;x++)
    assert(!memcmp(&stage[22+y][16+x],&prev[22+y][16+x],sizeof(Pixel)));
  }
  if(memcmp(prev,stage,sizeof stage))changes++;
  memcpy(prev,stage,sizeof stage);
 }}
 assert(changes>85);fprintf(stderr,"PASS wake motion %d distinct steps\n",changes);
 fprintf(stderr,"PASS downward gaze, eye lead, turn through center, both facings at 30/60/120 Hz\n");
}
