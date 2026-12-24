static int headX,headY,blinkFrame;
static BOOL headLeft;
static int tailPhase;
static void seatedBase(void){
 // Keep the stationary tail and torso separate from the original jaw.
 part(0,0,0,119,64,124,0,0);
 part(0,0,0,124,73,130,0,0);
 part(0,0,0,130,192,208,0,0);
 // Only the raised tip moves. Pin the root just below the bend.
 if(tailPhase){
  for(int y=110;y<162;y++){
   int limitX=y<148?72:56;
   int up=lround(1.6*tailPhase*fmin(1.,(162.-y)/26.));
   for(int x=21;x<limitX;x++)stage[22+y][16+x]=stage[22+y+up][16+x];
  }
 }
 // Neck follows the head at the top, widening into the fixed collar.
 for(int y=104;y<=129;y++){
  int x0=110+headX*(128-y)/24;
  int radius=18+(y-104)/6;
  for(int x=-radius;x<=radius;x++){
   int color=abs(x)>=radius-3?ink:(x< -10?fur:(y<120?pink:cream));
   put(16+x0+x,22+y,(Pixel){color>>16,color>>8,color,255});
  }
 }
 part(0,0,87,124,135,132,0,0);
}
static void tiltedFace(int idx,int lift,double pitch,double offset){
 static Pixel face[126][192];
 int cell=blinkFrame;
 part(0,0,0,0,192,125,0,0);
 if(cell)part(0,cell,79,76,147,98,0,0);
 if(!cell)gaze(idx);
 for(int y=0;y<125;y++)memcpy(face[y],&stage[y+22][16],192*sizeof(Pixel));
 memset(stage,0,sizeof(stage));
 seatedBase();
 double angle=pitch*.039, c=cos(angle),s=sin(angle);
 for(int y=6;y<=150;y++)for(int x=14;x<=188;x++){
  double dx=x-110-headX*.65,dy=y+lift-120-offset;
  int u=lround(c*dx+s*dy),v=lround(-s*dx+c*dy)+120;
  int fx=108+(headLeft?-u:u);
  if(fx>=43&&fx<168&&v>=28&&v<123 && !(v>=119&&fx<71))put(x+16,y+22,face[v][fx]);
 }
}
static void lookAtRaised(int idx,int lift){tiltedFace(idx,lift,headY,(headLeft?-headY:headY)/2);}
static void lookAt(int idx){lookAtRaised(idx,0);}
#include "tracking.h"
