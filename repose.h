static void block(int x,int y,int rgb){
 for(int j=0;j<3;j++)for(int i=0;i<3;i++)put(16+x+i,22+y+j,(Pixel){rgb>>16,rgb>>8,rgb,255});
}
static void pad(int x,int y){
 for(int j=0;j<7;j++){
  int w[]={2,3,4,4,4,3,2};
  for(int i=-w[j];i<=w[j];i++){
   int color=j==0||j==6||abs(i)==w[j]?ink:j==5||i==-3?pink:cream;
   if(j==4&&(i==0||i==2))color=0xceafb5;
   block(x+i*3,y+j*3-9,color);
  }
 }
}
// Continuous version of the six original folding poses.
static void restPose(double n,double tuck,double curve,double lift,double curlLift){
 if(n<=0){part(0,2,0,0,192,208,0,0);return;}
 int hx=lround(5*n-tuck),hy=lround(10*n);
 // Bring the hindquarters and tail out from behind the seated silhouette.
 double seat=MAX(0.,1-n/2);
 seat*=seat*(3-2*seat);
 int rear=62-lround(3*n)+lround(19*seat),shoulder=106+lround(3*n);
 int arch=125+lround(n-lift+23*seat);
 // Sweep the tail down along the near side of the haunch.
 int tx[8]={rear+2,rear-16,18,10,9,15,26,37};
 int ty[8]={183,182,175,161,147,136,130,127};
 int upright[]={76,58,49,44,44,47,53,60};
 for(int j=0;j<8;j++)tx[j]+=lround((upright[j]-tx[j])*seat);
 for(int pass=0;pass<2;pass++)for(int j=0;j<7;j++)for(int i=0;i<5;i++){
  double t=j+i/5.,q=t/7.;
  int x=lround(tx[j]*(1-i/5.)+tx[j+1]*(i/5.)+q*q*(curve*5-2*n));
  int y=lround(ty[j]*(1-i/5.)+ty[j+1]*(i/5.)+q*(n*7-curve*8)-q*q*curlLift*1.5);
  y=MIN(184,y);int r=pass?9:12;
  oval(x,y,r,r,!pass?ink:t<4.9?fur:t<5.5?pink:cream);
 }
 // Continuous arched back and grounded belly.
 for(int x=rear-30;x<=shoulder+18;x+=3){
  double t=(x-rear)/32.;
  int top=arch+round(t<0?28*pow(-t,2.5):MIN(12.,t*5.));
  int base=197-(t<0?round(10*t*t):0);
  for(int y=base-3;y>=top;y-=3){
   int rgb=(y<top+3||y==base-3||x==rear-30)?ink:y<top+8?0x52485b:y>base-13?darkCoat:fur;
   block(x,y,rgb);
  }
 }
 oval(rear+6,169,27,24,darkCoat);
 oval(rear+4,167,24,21,fur);
 oval(rear+13,178,18,12,darkCoat);
 if(seat>.1){
  oval(rear+2,178,lround(13*seat),lround(9*seat),cream);
 }
 pad(rear+19-lround(14*seat),188);
 // Elbows fold down while the white front paws reach forwards.
 for(int p=1;p>=0;p--){
  int x=99+lround(4*n-tuck/3)+27*p;
  int elbow=x-lround(4*n);
  for(int pass=0;pass<2;pass++)for(int i=0;i<=16;i++){
   int u=i<8?elbow:elbow+(x-elbow)*(i-8)/8;
   int v=i<8?145+4*n+(25-2*n)*i/8:170+2*n+(16-2*n)*(i-8)/8;
   int r=pass?9:12;
   oval(u,v,r,r,!pass?ink:i>=11?cream:p?darkCoat:fur);
  }

 }
 // Carry the seated ruff and bow down intact, behind the tucked toes.
 for(int x=74;x<149;x++){
  int end=x<80?143:x<87?148:x<96?153:x<102?158:x<108?162:
          x<116?169:x<121?165:x<128?162:x<136?155:x<145?151:143;
  part(0,2,x,120,x+1,MIN(end,184-hy),hx,hy);
 }
 for(int p=0;p<2;p++)pad(99+lround(4*n-tuck/3)+27*p,188);
 part(0,2,48,0,171,116,hx,hy);
 part(0,2,71,116,171,120,hx,hy);
}
static void resting(int k,int lift,int curlLift){
 restPose(k>=15?6:k-9,k==20?15:k==19?6:0,k==20?8:k==19?4:0,lift,curlLift);
}
