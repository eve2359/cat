static int cakeStyle=0;
static void berry(int x,int y,int shade){
 disk(x,y,6,plum);disk(x,y,4,shade);pix(x-2,y-3,2,2,ivory);
 pix(x-1,y-9,4,4,sea);pix(x+2,y-10,4,2,mint);
}
static void cocoa(int y,double h){
 int base=216;
 pix(179,215,82,6,plum);pix(182,215,76,3,0xffc484);
 pix(182,y,76,base-y,plum);pix(185,y+2,70,212-y,0x884439);
 for(int j=0;j<2;j++){
  int line=y+round((16+13*j)*h);
  pix(185,line,70,round(7*h),0xe39668);pix(185,line,70,round(4*h),0xffe0b5);
  for(int i=0;i<7;i++)pix(188+i*10,line,5,round(4*h),wine);
 }
 pix(182,y-2,76,5,plum);pix(185,y+1,70,10*h,0x5b2730);
 for(int i=0;i<8;i++)disk(189+9*i,y+round((i%3==0?12:8)*h),4*h,0x5b2730);
 for(int i=0;i<6;i++)disk(190+i*12,y-2,5*h,ivory);
 for(int k=-1;k<=1;k++){
  int x=220+k*26;
  disk(x,y-6,6*h,plum);disk(x,y-6,4*h,0xde2545);
  pix(x-2,y-9,2,3,0xffb2bc);
  for(int j=0;j<4;j++)pix(x+j,y-11-j*2,2,3,0x624128);
 }
 for(int i=0;i<4;i++)pix(192+i*17,y+round(13*h),3,3,butter);
}
static void night(int y,double h){
 int mid=y+round(24*h);
 pix(178,215,84,6,plum);pix(181,215,78,3,0xdedefd);
 for(int i=0;i<2;i++){
  int r=i?27:39,top=i?y:mid,base=i?mid:217;
  pix(220-r,top,2*r,base-top,plum);
  pix(223-r,top+2,2*r-6,base-top-5,i?0x9874d7:0x54519e);
  pix(223-r,top+2,2*r-6,h*6,0xe1cfff);
  for(int j=0;j<(i?5:7);j++)disk(226-r+11*j,top+round((j%2?8:6)*h),4*h,ivory);
  for(int j=0;j<(i?3:5);j++){
   int x=230-r+j*14;
   glint(x,top+round(15*h),4*h,j%2?mint:butter);
  }
  pix(223-r,base-4,2*r-6,2,butter);
 }
 for(int k=-1;k<=1;k+=2){
  int x=220+20*k;
  disk(x,y-2,6*h,plum);disk(x,y-2,4*h,mint);
  glint(220+34*k,mid-4,6*h,butter);
 }
}
