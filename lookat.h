static int headX,headY,blinkFrame;
static BOOL headLeft;
static void lookAt(int idx){
 static Pixel face[126][192];
 int cell=blinkFrame;
 part(0,cell,0,0,192,125,0,0);
 if(!cell)gaze(idx);
 for(int y=0;y<125;y++)memcpy(face[y],&stage[y+22][16],192*sizeof(Pixel));
 memset(stage,0,sizeof(stage));
 part(0,0,0,116,74,208,0,0);
 part(0,0,74,123,192,208,0,0);
 oval(111,120,18,9,ink);oval(111,120,15,6,cream);
 part(0,0,83,123,139,136,0,0);
 double angle=headY*.048, c=cos(angle),s=sin(angle);
 for(int y=6;y<=150;y++)for(int x=14;x<=188;x++){
  double dx=x-111-headX,dy=y-120-(headLeft?-headY:headY)/2;
  int u=lround(c*dx+s*dy),v=lround(-s*dx+c*dy)+120;
  int fx=108+(headLeft?-u:u);
  if(fx>=43&&fx<168&&v>=28&&v<123 && !(v>=116&&fx<72))put(x+16,y+22,face[v][fx]);
 }
}
