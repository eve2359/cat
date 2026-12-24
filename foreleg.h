// Forearm follows a quadratic arc from the tucked elbow through the wrist.
typedef struct {int x,y,ex,ey,bend;} Reach;
static void foreleg(Reach p,int pads){
 Pixel planted[65][71];
 for(int y=139;y<204;y++)memcpy(planted[y-139],&stage[22+y][16+78],sizeof planted[0]);
 // Remove only the lifted foreleg. Keep the original supporting paw.
 for(int y=153;y<=201;y++)for(int x=89;x<115;x++){
  if(x<92&&y>=165)continue;
  if(x<97&&y>=184)continue;
  if(x>=110&&y<187)continue;
  if(x>=109&&y>=187&&y<193){stage[22+y][16+x]=(Pixel){25,21,30,255};continue;}
  int bottom=189-abs(x-103)/5;
  if(y>=bottom+4)stage[22+y][16+x]=(Pixel){0};
  else if(y>=bottom)stage[22+y][16+x]=(Pixel){25,21,30,255};
  else if(y>172-(x-96)/2)stage[22+y][16+x]=(Pixel){50,41,56,255};
  else stage[22+y][16+x]=(Pixel){70,60,78,255};
 }
 for(int y=184;y<201;y++)for(int x=113;x<=134;x++)stage[y+22][x+16]=planted[y-139][x-78];
 for(int y=184;y<=192;y++)for(int x=110;x<=120;x++)if(stage[y+22][x+16].a<100)stage[y+22][x+16]=(Pixel){25,21,30,255};
 // Roll the elbow forward as the paw turns, keeping the upper arm short.
 double lift=fmin(1.,fmax(0.,(174.-p.y)/43.));
 p.ey-=lround(5*lift);
 p.ex+=lround((p.x>110?5:-1)*lift);
 p.bend=p.x>110?3:-3;
 double dx=p.x-p.ex,dy=p.y-p.ey,d=MAX(1,hypot(dx,dy));
 for(int pass=0;pass<2;pass++){
  for(int i=0;i<=14;i++){
   double t=i/14.;
   int r=pass?9:12;
   oval(lround(97+(p.ex-97)*t),lround(154+(p.ey-154)*t),r,r,pass?fur:darkCoat);
  }
 }
 // The chest is part of the original seated sprite, behind the moving wrist.
 for(int x=78;x<123;x++){
  int edge=x<89?143:x<95?146:x<100?149:x<105?152:x<109?155:158;
  for(int y=139;y<=edge;y++)stage[22+y][16+x]=planted[y-139][x-78];
 }
 // Extend the original chest edge over the shoulder, leaving the wrist free.
 const int tips[]={146,149,152,152,155,158,155,158,161,158};
 for(int i=0;i<10;i++){
  int x=89+i*3;
  for(int y=146;y<=tips[i];y+=3)
   block(x,y,y==tips[i]?pink:cream);
 }
 for(int pass=0;pass<2;pass++){
  for(int i=pass?0:3;i<=24;i++){
   double t=i/24.,b=4*t*(1-t)*p.bend/d;
   int x=lround(p.ex+dx*t-dy*b),y=lround(p.ey+dy*t+dx*b);
   int r=pass?8:11;
   oval(x,y,r,r,!pass?ink:(1-t)*d>14?fur:(1-t)*d>11?pink:cream);
  }
 }
 const char *up[]={"...###...","..#ccc##.",".#cccccc#","#ccpcpcp#","#ccccccc#","#sccppcc#",".#sppps#.","..#sss#..","...###..."};
 const char *side[]={".........","...###...","..#ccc#..",".#ccccc#.",".#cccccc#",".#sccccs#.","..#ssss#.","...####..","........."};
 const char *down[]={".........",".........","...ccc...","..ccccc..",".#cccccc.",".#cscsc#.","..sssss..","..#####..","........."};
 for(int j=0;j<9;j++)for(int i=0;i<9;i++){
  char c=(pads==2?up:pads?side:down)[j][i];
  if(c=='#'&&pads==1&&((i-4)*dx+(j-4)*dy)<-1.5*d)c='s';
  if(c!='.')block(p.x+3*i-12,p.y+3*j-12,c=='#'?ink:c=='p'?0xe29297:c=='s'?pink:cream);
 }

 // Blend back to the planted pose by sliding the original toes into place.
 if(p.y>=173&&p.x<128){
  for(int y=139;y<204;y++)for(int x=78;x<149;x++){
   if(x<90||x>115||y<155||p.y>=185)stage[22+y][16+x]=planted[y-139][x-78];
   else stage[22+y][16+x]=atlas[624+y][576+x];
  }
  if(p.y<185)for(int y=155;y<=198;y++){
   double f=fmin(1.,(y-155.)/32.);
   int off=lround((p.x-105)*f),up=lround((186-p.y)*f);
   int l=y<169?89:y<183?91:96;
   int r=y<169?110:y<183?112:115;
   for(int x=l;x<r;x++)stage[22+y-up][16+x+off]=planted[y-139][x-78];
  }
 }
}
