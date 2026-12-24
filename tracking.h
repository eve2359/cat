// Direction is expressed relative to the seated body, including mirrored poses.
typedef struct {double yaw,pitch,eyeX,eyeY,turnTime; BOOL left;} Focus;
static void followPointer(Focus *f,double dx,double dy,double dt){
 double horizontal=tanh(dx/108.);
 double vertical=tanh(dy/(dy>0?66.:136.));
 double eye=1-exp(-13*dt);
 f->eyeX+=(horizontal-f->eyeX)*eye;
 f->eyeY+=(vertical-f->eyeY)*eye;
 // Hysteresis keeps tiny movements across the nose from triggering a turn.
 if(f->turnTime>0){
  double old=f->turnTime;
  f->turnTime=fmax(0,f->turnTime-dt);
  if(old>.16&&f->turnTime<=.16)f->left=!f->left;
 }else if((f->left?dx>48:dx< -48)&&(f->left?f->yaw>-.42:f->yaw<.42)){
  f->turnTime=.32;
 }
 double turn=1-exp(-6.5*dt);
 double change=(horizontal-f->yaw)*turn;
 f->yaw+=fmax(-3.4*dt,fmin(3.4*dt,change));
 f->pitch+=(vertical-f->pitch)*(1-exp(-5.6*dt));
}
static int focusKey(Focus f,int blink,BOOL mirrored,int chest,int tail){
 int id=(lround(f.yaw*20)+20)*31+lround(f.pitch*15)+15;
 id=(id*7+lround(3*f.eyeX)+3)*5+lround(2*f.eyeY)+2;
 id=(id*2+f.left)*17+lround(f.turnTime*50);
 return (((id*3+blink)*2+mirrored)*5+chest)*5+tail;
}

// The ears, forehead, cheeks and muzzle always come from one unscaled
// seated sprite. Only the pupils and eyelids use their own animation.
static void aimHead(Focus f){
 int save=blinkFrame;
 int sign=f.left?-1:1;
 double nod=sin(M_PI*f.turnTime/.32);
 if(f.turnTime>.055&&f.turnTime<.27)blinkFrame=2;
 int idx=7*(2+lround(2*f.eyeY))+3+sign*lround(3*f.eyeX);
 headLeft=f.left;
 headX=lround(9*f.yaw);
 headY=sign*lround((f.pitch>0?6:5)*f.pitch+2*nod);
 // Keep the pivot near the ears when looking down, so the chin lowers.
 int drop=lround(8*MAX(0.,f.pitch)+4*nod);
 lookAtRaised(idx,-drop);
 headX=headY=0;headLeft=NO;blinkFrame=save;
}
