static void block(int x,int y,int rgb){
 for(int j=0;j<3;j++)for(int i=0;i<3;i++)put(16+x+i,22+y+j,(Pixel){rgb>>16,rgb>>8,rgb,255});
}
// Three source pixels per tuft, matching the seated cell. Keep the shape
// of the patch, the dark toe gaps and the uneven contour as the cat folds.
static void napPixel(int x,int y,char c){
 if(c=='.')return;
 int color=c=='#'?0x17131b:c=='d'?0x322b38:c=='f'?0x453c48:c=='h'?0x534958:
           c=='p'?0xceb7bf:c=='s'?0xe6d2d2:0xf9e9e3;
 block(x,y,color);
}
static void toeRows(int x,int y,int first){
 static const char *rows[]={"..####..",".#swww#.","#swwwww#","#pwwwww#","#pswpws#",".#pppp#.","..####.."};
 for(int j=first;j<7;j++)for(int i=0;i<8;i++)napPixel(x-12+i*3,y-9+j*3,rows[j][i]);
}
static void toe(int x,int y){toeRows(x,y,0);}
static void foldedPose(double n,double tuck,double curve,double lift,double curlLift,BOOL backOnly){
 double fold=n/6,open=1-fold;
 int hx=lround(5*n-tuck),hy=lround(10*n-lift*.38);
 double q=MIN(1.,MAX(0.,(.54-fold)/.39));
 double align=backOnly?q*q*(3-2*q):0;
 int rear=lround(77-24*fold+9*align);
 // Use the original hooked tail so its white marking and the dark edge
 // stay intact even when the tip moves independently of the back.
 int shift=lround(-32*fold+curve*.95);
 for(int y=118;y<194;y++){
  double u=MIN(1.,MAX(0.,(181-y)/45.));
  int off=shift+lround(10*fold*(1-u));
  int dy=lround((12*fold-curve*2.8-curlLift)*u);
  int end=y<126?64:y<144?72:y<160?63:62+(y-160)/3;
  part(0,0,18,y,end,y+1,off,dy);
 }
 static const char *body[]={
 "...........##########................",
 "........###hhhhffffff###.............",
 "......##hhffffffffffffff###..........",
 ".....#hffffffffffffffffffff####......",
 "....#hfffffffhfffffffffffffffff####..",
 "...#hffffffhhfffffffffffffffffffffd##",
 "..#hffffffhffffffffffdffffffffffffdd#",
 "..#ffffffhffffffddffffddffffffffffdd#",
 ".#ffffffhffffffffffddffddffffffffddd#",
 ".#fffffffffffffffffffdfddfffffffdddd#",
 "#dffffffffffffffffffffd#ddfffffddddd#",
 "#dfffffffffffffffffffffddfffffdddddd#",
 ".#fffffffffffffffwpfffffddfffddddddd#",
 "#dfffffffffffffwwwffpfff#ddfdddddddd#",
 "#dffffffffwwffwwwwwwpfff#ddddddddddd#",
 ".#dfffffffpswwwwwwwwspffd#dddddddddd#",
 ".#dffffpwwwwwwwwwwwwwwwpd#dddddddddd#",
 "..#ddffpwwwwwwwwwwwwssppdd#ddddddddd#",
 "...#dddfpswwwwwwwwwspppddd#ddddddddd#",
 "....##dddddppsspppddddddddddddddddd#.",
 "......###ddpppppdddddddddddddd####...",
 ".........#####################......."};
 for(int j=0;j<22;j++){
  int row=132+3*j+lround((16*open-lift)*(21-j)/21.);
  for(int i=0;body[j][i];i++){
   int x=rear-39+3*i+lround(open*(10-i*.97)+align*(5-i*.43));
   char c=body[j][i];
   napPixel(x,row,c);
   if(j<21&&lround((16*open-lift)*(20-j)/21.)>row-132-3*j)napPixel(x,row+1,c);
  }
 }
 if(backOnly)return;
 // Fold each foreleg under the chin. Narrow the dark sleeve towards the sock.
 for(int p=1;p>=0;p--){
  int x=lround(104+19*fold+(18+9*fold)*p-tuck/3);
  int top=lround(146+24*fold);
  for(int y=top;y<193;y++){
   double u=MIN(1.,(y-top)/(187.-top));
   int mid=x-lround(fold*(1-u)*26);
   int width=12-(y<top+3?3:0)-lround(2*align);
   for(int i=-width;i<width;i+=3){
    int sock=165+lround(10*fold)+(i<-6?5:i>5?3:0);
    char c=i==-width||i>=width-3?'#':y<sock?(p?'d':'f'):i< -3?'p':'w';
    napPixel(mid+i,y,c);
   }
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
 for(int p=0;p<2;p++)toe(lround(104+19*fold+(18+9*fold)*p-tuck/3),188);
 part(0,2,71,116,171,121,hx,hy);
 // Feet return to their seated positions before the shoulders. Keep the
 // toes planted and let the sleeves follow as the wrists straighten.
 if(fold<.22){
  // Change each joint at a separate key pose, never cut across the body.
  for(int y=120;y<202;y++)for(int x=20;x<169;x++){
   int region=x<65?0:x<96?1:x<113?2:3;
   double phase[]={.09,.145,.20,.175};
   int joint[]={120,141,158,152};
   if(fold>phase[region]||y<joint[region])continue;
   int slide=round(fold*(region==0?-32:region==1?-14:region==2?11:16));
   stage[22+y][16+x]=atlas[y][384+x-slide];
  }
 }

}

static void restPose(double n,double tuck,double curve,double lift,double curlLift){
 foldedPose(n,tuck,curve,lift,curlLift,NO);
}
static void resting(int k,int lift,int curlLift){
 restPose(k>=15?6:k-9,k==20?15:k==19?6:0,k==20?8:k==19?4:0,lift,curlLift);
}
