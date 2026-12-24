static void block(int x,int y,int rgb){
 for(int j=0;j<3;j++)for(int i=0;i<3;i++)put(16+x+i,22+y+j,(Pixel){rgb>>16,rgb>>8,rgb,255});
}
// Cut below the white bib, leaving the socks on the legs.
static int bibEdge(int x){
 return x<80?143:x<87?148:x<96?153:x<102?158:x<108?162:
        x<116?169:x<121?165:x<128?162:x<136?155:x<145?151:143;
}
static void restPose(double n,double tuck,double curve,double lift,double curlLift){
 double f=n/6;
 int rear=-lround(27*f),front=lround(22*f),hx=lround(30*f-tuck),hy=lround(57*f-.4*lift);
 // Open the back along the original outline of the folded thigh.
 // Sample the dark coat from the sprite so the new area has the same tone.
 for(int y=116;y<204;y++){
  int split=y<144?74:y<150?80:y<154?83:y<159?86:y<165?89:
            y<173?91:y<180?93:y<185?95:y<188?96:99;
  int joint=split+rear;
  int top=148-lround(14*f+lift);
  for(int x=joint;x<split+front;x++){
   int arch=top+3*MAX(0,(abs(x-78)-8)/6);
   if(y<arch||y>=198)continue;
   Pixel p=atlas[160][384+76];
   if(y<arch+3||y>=195)p=atlas[160][384+87];
   else if(y>189+(x-joint)/9)p=atlas[166][384+81];
   put(16+x,22+y,p);
  }
  int tailEnd=y<120?64:y<144?73:y<160?67:0;
  int curl=lround((10*f-curve*2-curlLift)*MIN(1.,MAX(0.,(160-y)/22.)));
  if(tailEnd)part(0,2,0,y,tailEnd,y+1,rear,curl);
  for(int x=tailEnd;x<split;x++)
   if((x<74&&y>=144)||y>=bibEdge(x))part(0,2,x,y,x+1,y+1,rear,0);
  for(int x=split;x<162;x++)
   if(y>=bibEdge(x))part(0,2,x,y,x+1,y+1,front,0);
 }
 // The bib passes behind the rounded tops of the two front paws.
 part(0,2,0,0,192,116,hx,hy);
 for(int x=64;x<170;x++){
  int end=x<74?120:bibEdge(x);
  int foot=x+hx-front;
  int wrist=foot<98?181:foot<102?186:foot<111?183:foot<114?186:
            foot<121?189:foot<125?186:foot<134?183:181;
  if(end+hy>wrist&&foot>=98&&foot<137){
   for(int y=wrist;y<MIN(wrist+3,end+hy);y++)
    put(16+x+hx,22+y,atlas[160][384+87]);
  }
  part(0,2,x,116,x+1,MIN(end,wrist-hy),hx,hy);
 }
}
static void resting(int k,int lift,int curlLift){
 restPose(k>=15?6:k-9,k==20?15:k==19?6:0,k==20?8:k==19?4:0,lift,curlLift);
}
