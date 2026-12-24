// The original seated eyes are small enough to read in a few discrete steps.
// Keep eyelids and fur fixed, sampling only the existing iris and sclera.
enum {WaveStart=146,WashStart=WaveStart+25,SleepStart=WashStart+24,GazeStart=SleepStart+25,FrameCount=GazeStart};
static void gaze(int index){
 int dx=index%7-3,dy=index/7-2;
 int shift=dx<=-2?-6:dx<=0?-3:0;
 int drop=dy>=2?1:0;
 if(!shift&&!drop)return;
 static const int edge[2][9][2]={
  {{104,111},{99,111},{90,111},{90,111},{90,110},{90,110},{91,109},{93,109},{93,107}},
  {{135,142},{131,142},{129,142},{128,142},{128,142},{128,142},{129,140},{130,140},{0,-1}}
 };
 for(int eye=0;eye<2;eye++){
  int top=eye?82:86;
  for(int r=0;r<9;r++)for(int x=edge[eye][r][0];x<=edge[eye][r][1];x++){
   int srcY=MAX(0,r-drop);
   int srcX=x-(eye?shift*2/3:shift);
   if(srcX<edge[eye][srcY][0])srcY=r;
   srcX=MIN(srcX,edge[eye][srcY][1]);
   put(x+16,top+r+22,atlas[top+srcY][srcX]);
  }
 }
}
