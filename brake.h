static void limb(int x,int y,int kneeX,int kneeY,int footX,int footY,int color){
 for(int layer=0;layer<2;layer++)for(int j=0;j<=16;j++){
  int r=layer?9:12;
  int px=j<8?x+(kneeX-x)*j/8:kneeX+(footX-kneeX)*(j-8)/8;
  int py=j<8?y+(kneeY-y)*j/8:kneeY+(footY-kneeY)*(j-8)/8;
  oval(px,py,r,r,layer?(j>=12?cream:color):ink);
 }
 paw(footX,footY);
}
static void skid(int n){
 // Front contacts alternate. The hind paws drive back low along the ground.
 const int nearX[]={132,129,137,143,141,139,134,142,145,136,136,135,126,116};
 const int nearUp[]={0,0,0,0,0,0,12,24,14,0,0,0,0,0};
 const int farX[]={160,156,164,179,181,174,172,175,173,160,153,162,154,145};
 const int farUp[]={14,24,15,0,0,0,0,0,0,0,15,0,0,0};
 const int rear[]={68,58,45,31,23,33,55,63,50,32,28,44,65,77};
 const int rearUp[]={0,0,0,0,0,6,10,0,0,0,0,4,3,0};
 const int lean[]={5,9,12,16,17,16,14,13,14,15,13,10,6,2};
 const int down[]={0,1,5,9,10,8,5,3,6,9,7,5,3,1};
 int f=lean[n],b=down[n],hip=146+n;
 tail(0,-18-b);
 limb(75,hip,81,171,91-n/3,187,darkCoat);
 limb(116,137+b,132+farUp[n]/2,158+b-farUp[n]/2,farX[n],187-farUp[n],darkCoat);
 oval(81,hip+5,45,30,ink);oval(81,hip+5,42,27,fur);
 limb(62,hip+8,55+(rear[n]-50)/3,170-rearUp[n],rear[n],187-rearUp[n],darkCoat);
 oval(63,hip+7,21,18,fur);
 limb(99-f/3,143+b,107-nearUp[n]/2,164+b-nearUp[n]/2,nearX[n],187-nearUp[n],fur);
 part(0,0,77,123,144,165,-7-f,6+b);
 part(0,0,45,0,171,116,-7-f,6+b);
 part(0,0,74,116,171,124,-7-f,6+b);
 for(int j=0;j<2;j++){
  int p=n-3-j*6;
  if(p<0||p>4)continue;
  for(int i=0;i<3;i++){
   int x=25-p*5-i*6,y=195-i*(p+2)-p*3,r=MAX(2,6-i-p/2);
   oval(x,y,r,r,0xbda791);oval(x,y-1,r-1,r-1,0xffedda);
  }
 }
}
