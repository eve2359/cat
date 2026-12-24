#define main renderPreview
#include "preview.m"
#undef main
#include "swing.h"
#include "swing-tests.h"
#include "tracking-tests.h"
int main(void){@autoreleasepool{
 loadSprites(@"EvE.png");loadKit(@"Golden.png");
 verifySwing();
 verifyTracking();
 int lastShock=0,firstLaugh=999;
 for(int i=440;i<=780;i++){
  double t=i*.01;
  memset(partyPixels,0,sizeof partyPixels);
  surprised(t);giggle(t);
  BOOL shock=NO,laugh=NO;
  for(int y=140;y<350;y++){
   for(int x=650;x<800;x++)shock|=partyPixels[y][x].a!=0;
   for(int x=0;x<170;x++)laugh|=partyPixels[y][x].a!=0;
  }
  assert(!(shock&&laugh));
  if(shock)lastShock=i;
  if(laugh)firstLaugh=MIN(i,firstLaugh);
 }
 assert(lastShock>580&&firstLaugh<615&&firstLaugh-lastShock>=12);
 fprintf(stderr,"PASS reaction gap %d ms\n",10*(firstLaugh-lastShock));
 memset(partyPixels,0,sizeof partyPixels);
 static Pixel neutral[PH][PW];
 drawGolden(3.0);memcpy(neutral,partyPixels,sizeof neutral);
 for(int i=0;i<3;i++){
  memset(partyPixels,0,sizeof partyPixels);drawGolden(3.0+3.6*(i+1));
  assert(memcmp(neutral,partyPixels,sizeof neutral)==0);
 }
 assert(glance(7.59)>.99 && admire(8.89)>.99 && !glance(9.89) && !admire(9.89));
 assert(fabs(sway(4.54,4.46,-7.2))>4 && !sway(6,4.46,-7.2));
 for(cakeStyle=0;cakeStyle<3;cakeStyle++){
  resetFlames();
  int y=cakeStyle==2?169:176;
  pointerPos=NSMakePoint(220,y-30);
  for(int j=0;j<12;j++)gateau(10+j*.04);
  assert(draft[0]<-4 && draft[1]>4);
  pointerPos=NSMakePoint(-500,-500);
  for(int j=0;j<24;j++)gateau(11+j*.04);
  assert(fabs(draft[0])<.01&&fabs(draft[1])<.01);
  for(int i=0;i<2;i++){
   Pixel center=partyPixels[2*(y-(i?24:28))][2*(207+26*i)];
   assert(center.r>240&&center.g>170&&center.a==255);
  }
 }
 fprintf(stderr,"PASS glance, pom, three cake styles, flame deflection and recovery\n");
 resetWish();pointerPos=NSMakePoint(228,25);
 for(int i=0;i<12;i++)wish(9+i*.04);
 assert(shifting && hypot(dots[6][4][3].dx,dots[6][4][3].dy)>8);
 assert(!dots[0][4][3].dx);
 pointerPos=NSMakePoint(-100,-100);
 for(int i=0;i<20;i++)wish(9.48+i*.04);
 assert(!shifting);
 memset(partyPixels,0,sizeof partyPixels);wish(10.3);
 memcpy(neutral,partyPixels,sizeof neutral);
 resetWish();memset(partyPixels,0,sizeof partyPixels);wish(10.3);
 assert(!memcmp(neutral,partyPixels,sizeof neutral));
 fprintf(stderr,"PASS face reset, localized scatter, pixel-perfect return\n");
}return 0;}
