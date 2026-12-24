#define main renderPreview
#include "preview.m"
#undef main
int main(void){@autoreleasepool{
 loadSprites(@"EvE.png");loadKit(@"Golden.png");
 static Pixel neutral[PH][PW];
 drawGolden(4.3);memcpy(neutral,partyPixels,sizeof neutral);
 for(int i=0;i<3;i++){
  memset(partyPixels,0,sizeof partyPixels);drawGolden(4.3+3.6*(i+1));
  assert(memcmp(neutral,partyPixels,sizeof neutral)==0);
 }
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
