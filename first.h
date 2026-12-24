enum { PW=880,PH=520, plum=0x45253f,rose=0xfa5476,wine=0xad3158,melon=0xffa09c,ivory=0xfff5d7,butter=0xffd250,amber=0xe78a37,mint=0x58dfcb,sea=0x278fa0,lav=0xbb96ff };
static Pixel partyPixels[PH][PW],kit[250][250];
static void loadKit(NSString *path){
 NSBitmapImageRep *b=(id)[NSBitmapImageRep imageRepWithContentsOfFile:path];
 CGColorSpaceRef s=CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
 CGContextRef ctx=CGBitmapContextCreate(kit,250,250,8,1000,s,kCGImageAlphaPremultipliedLast|kCGBitmapByteOrder32Big);
 CGContextSetInterpolationQuality(ctx,kCGInterpolationNone);
 CGContextDrawImage(ctx,CGRectMake(0,0,250,250),b.CGImage);CGContextRelease(ctx);CGColorSpaceRelease(s);
}
static double unit(double a){return fmax(0,fmin(a,1));}
static double ease(double a){a=unit(a);return a*a*(3-2*a);}
static void pix(int x,int y,int w,int h,int c){
 Pixel p={c>>16,c>>8,c,255};
 for(int j=MAX(0,y*2);j<MIN(PH,(y+h)*2);j++)for(int i=MAX(0,x*2);i<MIN(PW,(x+w)*2);i++)partyPixels[j][i]=p;
}
static void disk(int x,int y,int r,int c){
 for(int j=-r;j<=r;j+=2){int w=round(sqrt(r*r-j*j));pix(x-w,y+j,2*w+2,2,c);}
}
static void glint(int x,int y,int r,int c){
 if(r<2)return;
 pix(x-1,y-r,2,2*r,c);pix(x-r,y-1,2*r,2,c);pix(x-2,y-2,4,4,ivory);
 if(r>6)pix(x-1,y-2,2,4,0xffffff);
}
static void launcher(int sign,double t){
 double u=t-4.42;
 int base=sign>0?16:424;
 int recoil=u>0?round(6*exp(-12*u)*sin(22*u)):0;
 for(int y=0;y<19;y++){
  int w=3+y/3;
  for(int x=-w;x<=w;x++){
   int c=abs(x)==w||!y||y==18?plum:y==17?butter:y==16?amber:y==15?plum:
   ((y+x/2+12)%7<3?(x<0?ivory:butter):(x<0?rose:wine));
   pix(base+sign*lround((y-recoil)*1.25+x*1.7)-1,211-lround((y-recoil)*1.7-x*1.25),3,3,c);
  }
 }
 disk(base,214,7,plum);disk(base,213,5,amber);disk(base,212,3,butter);
 pix(base-11,217,23,4,plum);pix(base-8,217,17,2,wine);
 if(u>=0&&u<.16)glint(base+sign*31,170,14*(1-u/.16),butter);
}
static void buzzer(double t){
 int d=round(5*(ease((t-4.32)/.10)-ease((t-4.68)/.15)));
 pix(137,196,34,25,plum);pix(139,198,30,20,0x857495);pix(141,198,14,2,0xd2c7dc);pix(139,210,30,8,0x52495d);pix(149,203,10,4,plum);pix(151,204,6,2,d==5?mint:butter);
 pix(141,190+d,26,8-d,plum);pix(144,187+d,20,4,plum);
 pix(143,192+d,22,5-d/2,wine);pix(145,189+d,18,5,rose);pix(147,189+d,8,2,0xffdad0);
 if(t>3.35&&t<3.94){pix(153,176,2,6,butter);pix(144,179,3,3,butter);pix(163,179,3,3,butter);}
}
static void drawEve(double t){
 memset(stage,0,sizeof stage);
 tailPhase=breathLevel(t,3);
 if(t<6.16){
  seatedHead(t>3.72&&t<4.76?3:0,0,(t>4.43&&t<4.55)?2:0);
  if(t>=3.76&&t<5.23){
   static Reach a[]={{105,185,95,163,0},{116,171,97,162,0},{133,157,100,164,0},{150,137,110,160,0},{159,130,116,157,0},{166,129,120,154,0},{169,136,122,156,0},{170,145,123,159,0},{170,158,124,164,0}};
   double n=t<4.20?5*ease((t-3.76)/.44):t<4.42?5+3*ease((t-4.2)/.22):t<4.68?8:8*(1-ease((t-4.68)/.55));
   int j=MIN(7,(int)n);double f=n-j;Reach p=a[j],q=a[j+1];
   foreleg((Reach){round(p.x+(q.x-p.x)*f),round(p.y+(q.y-p.y)*f),round(p.ex+(q.ex-p.ex)*f),round(p.ey+(q.ey-p.ey)*f),0},1);
  }
 }else{
  part(9,t<6.33?1:0,0,0,192,208,0,0);
  if(t>=6.33)for(int eye=0;eye<2;eye++){
   int ex=eye?124:89;
   for(int j=-6;j<=6;j++)for(int i=-9;i<=9;i++){
    if(abs(i)+abs(j)>11)continue;
    int c=abs(i)+abs(j)>9||j<=-5||j>=6?ink:abs(i)>5?cream:abs(i)<3&&j<3?ink:0xd48a39;
    if(i>=-4&&i<=-2&&j>=-3&&j<=-1)c=0xfffaf0;
    put(16+ex+i,22+77+j,(Pixel){c>>16,c>>8,c,255});
   }
  }
 }
 int breath=breathLevel(t,3);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  Pixel p=stage[y][x];if(p.a<90)continue;
  int xx=94+lround(x*1.125),yy=194+lround(y*1.125)-lround(breath*unit((220-y)/80.));
  for(int j=0;j<2;j++)for(int i=0;i<2;i++)partyPixels[yy+j][xx+i]=p;
 }
}
static void drawGolden(double t){
 double w=t-.56,u=t-4.46;
 double fall=w<0?255*(1-pow(t/.56,2)):w<.22?12*sin(w*M_PI/.22):0;
 double roll=w>0&&w<1.18?.24*sin(w*4*M_PI/1.18)*pow(1-w/1.18,.65):0;
 double twitch=u>=0&&u<.55?sin(22*u)*exp(-4*u):0;
 double jump=u>0&&u<.28?9*sin(M_PI*u/.28):0;
 double squash=w>0&&w<.28?.18*sin(2*M_PI*w/.28)*exp(-7*w):0;
 double turn=ease((t-6.1)/.36);
 double c=cos(roll),s=sin(roll);
 for(int y=0;y<=442;y++)for(int x=484;x<796;x++){
  double a=x-640,b=y-440+fall+jump+fabs(s)*48;
  double xx=125+(a*c+b*s)/(1+squash*.6),yy=212+(-a*s+b*c)/(1-squash+breathLevel(t,3.6)*.004);
  if(yy<0||yy>216||xx<0||xx>=249)continue;
  if(yy<54){
   double wt=unit((54-yy)/18);
   xx+=(xx<95?1:-1)*twitch*16*wt;
   yy-=wt*(twitch*14+MAX(0.,twitch)*7);
  }
  if(yy>49&&yy<121&&xx<155){
   double weight=unit((yy-49)/16)*unit((121-yy)/16)*unit((xx-36)/18)*unit((155-xx)/24);
   xx-=turn*12*weight;
  }
  int ix=lround(xx),iy=lround(yy);if(ix<0||ix>=250||iy<0||iy>=250)continue;
  Pixel p=kit[iy][ix];
  if(p.a<100)continue;
  if(u>0&&u<.33&&iy>=74&&iy<=94&&(abs(ix-64)<12||abs(ix-105)<12)){
   int ex=ix<85?64:105,r=(ix-ex)*(ix-ex)+(iy-84)*(iy-84);
   if(r<=91)p=r>65?(Pixel){58,36,28,255}:r>26?(Pixel){149,177,113,255}:(Pixel){43,33,28,255};
   if(abs(ix-ex+3)<2&&abs(iy-81)<2)p=(Pixel){255,248,218,255};
  }else if(turn>.7&&iy>=81&&iy<=88&&(abs(ix-64)<7||abs(ix-105)<7)){
   int dx=ix-(ix<85?64:105);p=abs(dx)<3?(Pixel){52,50,33,255}:(Pixel){149,174,124,255};
  }
  partyPixels[y][x]=p;
 }
}
static void gateau(double t){
 double a=t-1.82;if(a<0)return;
 double h=a<.38?1.13*(1-pow(1-a/.38,3)):1+.13*cos((a-.38)*15)*exp(-5*(a-.38));
 int y=218-lround(h*49),x=220;
 if(h>.04){
  pix(181,215,78,6,plum);pix(184,215,72,3,0xffdfbc);
  pix(184,y,72,216-y,plum);pix(187,y+3,66,212-y,0xf49c71);
  pix(189,y+3,57,211-y,0xffd091);
  pix(187,y+round(22*h),66,round(12*h),wine);
  pix(187,y+round(25*h),66,round(8*h),0xfff4da);
  for(int i=0;i<6;i++)disk(193+i*11,y+round(25*h),2,rose);
  for(int i=0;i<7;i++){
   int r=(i%2?6:4);
   disk(190+i*10,y+round((i%2?11:8)*h),round(r*h),wine);
   disk(190+i*10,y+round((i%2?9:6)*h),round(r*h),0xfff0dd);
  }
  pix(184,y-1,72,round(10*h),0xfff0dd);pix(184,y-2,72,3,plum);
  pix(187,y+1,66,3,0xffc0c5);
  for(int i=0;i<5;i++){
   int k=192+14*i;
   disk(k,y-2,round(6*h),plum);disk(k,y-2,round(4*h),i%2?ivory:rose);
   if(i%2==0){pix(k-2,y-4,2,2,ivory);pix(k-1,y-9,4,4,sea);pix(k+2,y-10,4,2,mint);}
  }
  for(int i=0;i<5;i++)pix(194+i*12,y+round(40*h),4,2,i%2?wine:rose);
 }
 if(t>3.02){
  double v=t-3.02;
  int drop=5+(v<.58?round(-172*(1-pow(v/.58,2))):round(-10*MAX(0.,sin((v-.58)*15))*exp(-7*(v-.58))));
  double lean=.32+.18*sin(v*9)*exp(-2*v);
  for(int j=0;j<22;j++){
   int r=1+j*3/7;
   for(int i=-r;i<=r;i++){
    int col=abs(i)==r||j==21?plum:j>=18?butter:(j+i/2+24)%8<4?(i>3?sea:mint):(i>3?wine:rose);
    pix(x+round(i*2+(20-j)*lean*2)-1,y+drop-48+2*j+round(i*lean*2),3,3,col);
   }
  }
  disk(x+40*lean,y+drop-49,6,plum);disk(x+40*lean,y+drop-49,4,butter);pix(x+40*lean-2,y+drop-51,3,3,ivory);
 }
 for(int j=0;j<16;j++){
  double f=(a-.1-.08*j)/.76;
  if(f<=0||f>=1)continue;
  glint(220+(j%2?1:-1)*(24+(j*13)%26),196-(j*19)%54-20*f,round((5+j%4)*sin(M_PI*f)),j%3?butter:ivory);
 }
 if(t>3.62&&t<4.24)for(int i=-1;i<=1;i+=2)glint(223+i*30,123,8*sin((t-3.62)*5),butter);
}
static void celebrate(double t){
 int cols[]={rose,butter,mint,lav,ivory,0xff8346,0x82c6ff};
 for(int i=0;i<148;i++){
  int side=i%2?1:-1;
  double a=t-4.42-(i%11)*.014;if(a<0||a>2.65)continue;
  double v=185+(i*73%134),g=225+(i*17%60);
  double speed=55+(i*193%298);
  double x=220+side*(-177+speed*(1-exp(-1.28*a)))+6*sin(8*a+i);
  double y=178-v*a+.5*g*a*a;
  int col=cols[i%7];
  if(y>224||y<3)continue;
  if(i<18){
   for(int j=0;j<20;j++){
    int xx=x+5*sin(j*.52+i+a*6),yy=y+j*1.8;
    if(yy<221)pix(xx,yy,3,3,j%8<2?ivory:col);
   }
  }else if(i%9==0)glint(x,y,4,col);
  else pix(x,y,2+fabs(4*cos(i+8*a)),2+fabs(5*sin(i+8*a)),col);
 }
}
static NSBitmapImageRep *scene(double t){
 memset(partyPixels,0,sizeof partyPixels);
 launcher(1,t);launcher(-1,t);gateau(t);buzzer(t);drawEve(t);drawGolden(t);celebrate(t);
 NSBitmapImageRep *r=[[NSBitmapImageRep alloc]initWithBitmapDataPlanes:NULL pixelsWide:PW pixelsHigh:PH bitsPerSample:8 samplesPerPixel:4 hasAlpha:YES isPlanar:NO colorSpaceName:NSDeviceRGBColorSpace bytesPerRow:PW*4 bitsPerPixel:32];
 memcpy(r.bitmapData,partyPixels,sizeof partyPixels);r.size=NSMakeSize(PW/2,PH/2);return r;
}
