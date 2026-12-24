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
static void restPose(double n,double tuck,double curve,double lift,double curlLift){
 int hx=lround(5*n-tuck),hy=lround(10*n-lift*.38);
 int rear=lround(87-43*n/6),shoulder=lround(106+3*n);
 int arch=lround(151-20*n/6-lift);
 // Sweep the tail down along the near side of the haunch.
 double tx[8]={rear+2,rear-16,18,10,9,15,26,37};
 double seated[]={70,59,52,46,45,48,54,59};
 double fold=n/6;
 for(int i=0;i<8;i++)tx[i]=seated[i]+(tx[i]-seated[i])*fold;
 int ty[8]={183,182,175,161,147,136,130,127};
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
  for(int y=top;y<base-2;y+=3){
   int rgb=(y<top+3||y>=base-3||x==rear-30)?ink:y<top+8?0x52485b:y>base-13?darkCoat:fur;
   block(x,y,rgb);
  }
  block(x,base-3,ink);
 }
 oval(rear+6,169,27,24,darkCoat);
 oval(rear+4,167,24,21,fur);
 oval(rear+13,178,18,12,darkCoat);
 pad(lround(87-4*n),188);
 // Elbows fold down while the white front paws reach forwards.
 for(int p=1;p>=0;p--){
  int x=lround(104+19*fold+(18+9*fold)*p-tuck/3);
  int elbow=x-lround(4*n);
  for(int pass=0;pass<2;pass++)for(int i=0;i<=16;i++){
   int u=i<8?elbow:elbow+(x-elbow)*(i-8)/8;
   int v=i<8?145+4*n+(25-2*n)*i/8:170+2*n+(16-2*n)*(i-8)/8;
   int r=pass?9:12;
   oval(u,v,r,r,!pass?ink:i>=11?cream:p?darkCoat:fur);
  }
 }
 // Preserve the seated sprite's fur, collar and knot as a single layer.
 // As the chin settles, the ruff folds behind the paws, never across the flank.
 int under=lround(5*fold*fold);
 for(int row=119;row<=165;row++){
  int y=row+hy-under;
  if(y>186)break;
  int l=row<130?87:row<150?79:row<154?94:row<160?99:105;
  int r=row<130?134:row<150?144:row<154?137:row<160?130:123;
  int offset=hx-lround(fold*(row-119)*.20);
  part(0,2,l,row,r,row+1,offset,hy-under);
 }
 part(0,2,48,0,171,116,hx,hy);
 for(int p=0;p<2;p++)pad(lround(104+19*fold+(18+9*fold)*p-tuck/3),188);
 part(0,2,71,116,171,121,hx,hy);
}

static void resting(int k,int lift,int curlLift){
 restPose(k>=15?6:k-9,k==20?15:k==19?6:0,k==20?8:k==19?4:0,lift,curlLift);
}
