// Direction is expressed relative to the seated body, including mirrored poses.
typedef struct {double yaw,pitch,eyeX,eyeY;} Focus;
static void followPointer(Focus *f,double dx,double dy,double dt){
 double horizontal=tanh(dx/108.);
 double vertical=tanh(dy/(dy>0?66.:136.));
 double eye=1-exp(-13*dt);
 f->eyeX+=(horizontal-f->eyeX)*eye;
 f->eyeY+=(vertical-f->eyeY)*eye;
 double turn=1-exp(-6.5*dt);
 double change=(horizontal-f->yaw)*turn;
 f->yaw+=fmax(-3.4*dt,fmin(3.4*dt,change));
 f->pitch+=(vertical-f->pitch)*(1-exp(-5.6*dt));
}
static int focusKey(Focus f,int blink,BOOL mirrored,int chest,int tail){
 int id=(lround(f.yaw*20)+20)*31+lround(f.pitch*15)+15;
 id=(id*7+lround(3*f.eyeX)+3)*5+lround(2*f.eyeY)+2;
 return (((id*3+blink)*2+mirrored)*5+chest)*5+tail;
}
static double blendRange(double a){a=MAX(0.,MIN(1.,a));return a*a*(3-2*a);}
static void trackingHead(int idx,Focus f){
 static Pixel face[125][192],farEye[101][192];
 part(0,0,0,0,192,125,0,0);
 if(blinkFrame)part(0,blinkFrame,79,76,147,98,0,0);
 else gaze(idx);
 for(int j=0;j<125;j++)memcpy(face[j],&stage[22+j][16],192*sizeof(Pixel));
 if(!blinkFrame){
  part(0,0,79,76,147,98,0,0);
  gaze((idx/7)*7+6-idx%7);
  for(int j=80;j<=98;j++)memcpy(farEye[j],&stage[22+j][16],192*sizeof(Pixel));
 }
 memset(stage,0,sizeof stage);
 seatedBase();
 double yaw=round(f.yaw*20)/20.,pitch=round(f.pitch*15)/15.;
 double q=fabs(yaw),down=MAX(0.,pitch),up=MAX(0.,-pitch);
 double pivot=110+6*yaw;
 // Advance the nose before the ears. The central pose has the same contour
 // in either direction, so the source can switch sides without a face flip.
 for(int y=8;y<149;y++){
  double lower=blendRange((y-52)/44.);
  double shift=down*(6+16*lower-12*blendRange((y-113)/20.))-up*(1+8*lower-8*blendRange((y-97)/25.));
  for(int x=34;x<185;x++){
   double lateral=(x-pivot)*(yaw<0?-1:1);
   double roll=(.12*down-.13*up)*q;
   double v=y-shift-roll*lateral;
   double mask=blendRange((v-48)/33.);
   double offset=15*mask;
   double nose=offset*q-.5*q;
   double u=lateral-nose;
   double center=108+offset;
   double span=u<0?56+offset:50-offset;
   double width=u<0?55+nose:55-nose-5*q;
   double sx=center+u*span/width;
   // Expose the far cheek, eye and ear at successive angles.
   double reveal=v<76?.55:.35;
   BOOL far=u>0&&q<reveal;
   if(far){
    double edge=blendRange(u/12.);
    v+=q*edge*(9-5*blendRange((v-61)/16.))*(1-blendRange((v-98)/23.));
    sx=center-u*(56+offset)/width;
   }
   else if(u>0){
    v-=(1-q)*blendRange(u/11.)*(9-5*blendRange((v-61)/16.))*(1-blendRange((v-98)/23.));
   }
   int fx=lround(sx),fy=lround(v);
   if(fx<43||fx>=168||fy<28||fy>=123||(fy>=119&&fx<71))continue;
   if(q<.35&&fabs(u)<1.6&&fy>=68&&fy<=75)fx=118;
   put(x+16,y+22,(far&&!blinkFrame&&fy>=82&&fy<=96&&fx>=86&&fx<113)?farEye[fy][fx]:face[fy][fx]);
  }
 }
}
static void aimHead(Focus f){
 headX=lround(f.yaw*6);
 int eye=lround(f.eyeX*3)*(lround(20*f.yaw)<0?-1:1);
 int idx=7*(2+lround(2*f.eyeY))+3+eye;
 trackingHead(idx,f);
 headX=0;
}
