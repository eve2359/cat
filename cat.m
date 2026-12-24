#import "sprites.h"
@interface SharpView:NSImageView
@end
@implementation SharpView
-(void)drawRect:(NSRect)dirty {
 [self.image drawInRect:self.bounds fromRect:NSZeroRect operation:NSCompositingOperationSourceOver fraction:1 respectFlipped:YES hints:@{NSImageHintInterpolation:@(NSImageInterpolationNone)}];
}
@end
@interface ClickButton:NSButton
@end
@implementation ClickButton
-(BOOL)acceptsFirstMouse:(NSEvent *)event{return YES;}
@end
typedef struct {int frame,ms;} Step;
#include "times.h"
typedef enum {Idle,Running,Stopping,Settling,Asleep,Waking} Mode;
static double now(void){return NSProcessInfo.processInfo.systemUptime;}
static CGFloat limit(CGFloat a,CGFloat l,CGFloat h){return MAX(l,MIN(a,h));}
@interface Kitty : NSObject <NSApplicationDelegate> {
  NSButton *toggle; NSWindow *win; NSImageView *view; NSTextField *zzz; NSStatusItem *status; NSMenuItem *pauseItem;
 NSImage *frames[FrameCount][2]; NSPoint pos,prev; int dir,side; Mode state;
 NSImage *tracked; int lastKey; double aimX,aimY,runSince,yaw,pitch,gazeX,gazeY,hoverUntil,start,last,idleTime,delay; BOOL paused,preview,initial;
}
@end
@implementation Kitty
-(void)change:(Mode)m {state=m;start=now();runSince=0;if(m==Idle){idleTime=start;preview=NO;}}
-(void)syncButton {
 NSString *action=paused?@"继续跟随":@"暂停跟随";
 pauseItem.title=action;
 toggle.title=@"";
 toggle.imagePosition=NSImageOnly;
 toggle.image=[NSImage imageWithSystemSymbolName:paused?@"play.fill":@"pause.fill" accessibilityDescription:nil];
 [toggle setAccessibilityLabel:action];
}
-(void)freeze:(id)sender {
 paused=!paused;
 if(paused && state==Running)[self change:Stopping];
 [self syncButton];
}
-(void)demo:(NSMenuItem*)sender {preview=YES; [self change:sender.tag==1?Settling:Waking];}
-(void)choose:(NSMenuItem*)sender {delay=sender.tag;for(NSMenuItem *i in sender.menu.itemArray)i.state=i==sender?1:0;}
-(void)applicationDidFinishLaunching:(NSNotification*)n {
 loadSprites([NSBundle.mainBundle pathForResource:@"EvE" ofType:@"png"]);
 for(int i=0;i<FrameCount;i++)for(int j=0;j<2;j++){
  NSBitmapImageRep *rep=sprite(i,j);rep.size=NSMakeSize(112,120);
  NSImage *im=[[NSImage alloc]initWithSize:rep.size];[im addRepresentation:rep];frames[i][j]=im;
 }
 win=[[NSWindow alloc]initWithContentRect:NSMakeRect(0,0,126,155) styleMask:NSWindowStyleMaskBorderless backing:NSBackingStoreBuffered defer:NO];
 win.opaque=NO;win.backgroundColor=NSColor.clearColor;win.hasShadow=NO;win.ignoresMouseEvents=YES;
 win.level=NSFloatingWindowLevel;win.collectionBehavior=NSWindowCollectionBehaviorCanJoinAllSpaces|NSWindowCollectionBehaviorFullScreenAuxiliary|NSWindowCollectionBehaviorStationary|NSWindowCollectionBehaviorIgnoresCycle;
 view=[[SharpView alloc]initWithFrame:NSMakeRect(0,20,126,135)]; view.imageScaling=NSImageScaleProportionallyUpOrDown;[win.contentView addSubview:view];
 zzz=[NSTextField labelWithString:@"Zzz"];zzz.font=[NSFont boldSystemFontOfSize:15];zzz.textColor=[NSColor colorWithCalibratedRed:.53 green:.46 blue:.67 alpha:1];[zzz sizeToFit];[win.contentView addSubview:zzz];
 toggle=[[ClickButton alloc]initWithFrame:NSMakeRect(49,0,28,28)];toggle.bordered=NO;toggle.wantsLayer=YES;toggle.layer.backgroundColor=[NSColor colorWithWhite:.12 alpha:.96].CGColor;toggle.layer.cornerRadius=14;toggle.layer.borderWidth=1;toggle.layer.borderColor=[NSColor colorWithWhite:.7 alpha:.65].CGColor;
 toggle.font=[NSFont boldSystemFontOfSize:13];toggle.contentTintColor=NSColor.whiteColor;toggle.target=self;toggle.action=@selector(freeze:);[win.contentView addSubview:toggle];
 status=[NSStatusBar.systemStatusBar statusItemWithLength:NSVariableStatusItemLength];status.button.title=@"🐾";status.button.toolTip=@"EvE · 独立桌面版";
 NSMenu *menu=[NSMenu new];status.menu=menu;
 pauseItem=[menu addItemWithTitle:@"暂停跟随" action:@selector(freeze:) keyEquivalent:@""];pauseItem.target=self;
 toggle.hidden=YES;paused=YES;[self syncButton];
 [menu addItem:NSMenuItem.separatorItem];
 for(int i=1;i<=2;i++){NSMenuItem *m=[menu addItemWithTitle:i==1?@"试播 · 蹭一蹭入睡":@"试播 · 醒来伸展" action:@selector(demo:) keyEquivalent:@""];m.tag=i;m.target=self;}
 NSMenuItem *settings=[menu addItemWithTitle:@"多久后入睡" action:nil keyEquivalent:@""];settings.submenu=[NSMenu new];delay=180;
 for(NSNumber *s in @[@10,@60,@180,@300]){int v=s.intValue;NSMenuItem *m=[settings.submenu addItemWithTitle:v<60?@"10 秒":[NSString stringWithFormat:@"%d 分钟",v/60] action:@selector(choose:) keyEquivalent:@""];m.tag=v;m.target=self;m.state=v==180;}
 [menu addItem:NSMenuItem.separatorItem];[menu addItemWithTitle:@"退出独立版 EvE" action:@selector(terminate:) keyEquivalent:@"q"].target=NSApp;
 prev=NSEvent.mouseLocation;pos=NSMakePoint(prev.x-77,prev.y-56);side=-1;dir=1;initial=YES;last=now();[self change:Idle];[self tick];[win orderFrontRegardless];
 [NSTimer scheduledTimerWithTimeInterval:1.0/60 target:self selector:@selector(timer:) userInfo:nil repeats:YES];
}
-(void)timer:(NSTimer*)t{[self tick];}
-(void)tick {
 double time=now(),dt=MIN(.05,time-last);last=time;
 NSPoint m=NSEvent.mouseLocation;BOOL moved=hypot(m.x-prev.x,m.y-prev.y)>0.5;prev=m;
 NSScreen *screen=NSScreen.mainScreen;BOOL visible=NO;
 for(NSScreen *s in NSScreen.screens){if(NSPointInRect(m,s.frame))screen=s;if(NSPointInRect(pos,s.frame))visible=YES;}
 NSRect f=screen.visibleFrame;if(!visible)pos=NSMakePoint(m.x-70,m.y-50);
 if(m.x<NSMinX(f)+70)side=1;else if(m.x>NSMaxX(f)-70)side=-1;
 NSPoint goal=NSMakePoint(limit(m.x+side*76,NSMinX(f)+60,NSMaxX(f)-60),limit(m.y-50,NSMinY(f)+93,NSMaxY(f)-68));
 if(!visible||initial){pos=goal;initial=NO;}
 double dx=goal.x-pos.x,dy=goal.y-pos.y,d=hypot(dx,dy),md=hypot(m.x-pos.x,m.y-pos.y);
 NSRect area=[win convertRectToScreen:toggle.frame];
 NSPoint loc=[win convertPointFromScreen:m];
 BOOL overCat=NO;
 if(view.image && NSPointInRect(loc,view.frame)){
  NSBitmapImageRep *rep=(NSBitmapImageRep *)view.image.representations.firstObject;
  int px=(int)(loc.x*W/126.0),py=H-1-(int)((loc.y-20)*H/135.0);
  if(px>=0&&px<W&&py>=0&&py<H)overCat=rep.bitmapData[py*rep.bytesPerRow+4*px+3]>40;
 }
 BOOL onButton=!toggle.hidden&&NSPointInRect(m,area);
 BOOL bridge=!toggle.hidden&&NSPointInRect(loc,NSMakeRect(45,25,36,13));
 if(overCat||onButton||bridge)hoverUntil=time+.16;
 BOOL nearButton=time<hoverUntil;
 toggle.hidden=!nearButton;
 win.ignoresMouseEvents=!onButton;
 if(!preview){
  if(state==Asleep && moved && md<205)[self change:Waking];
  if(state==Idle){
   if(moved&&md<205)idleTime=time;
   if(time-idleTime>=delay)[self change:Settling];
   else if(!paused&&!nearButton&&d>64&&md<340){
    if(!runSince)runSince=time;
    if(time-runSince>=.32)[self change:Running];
   }else runSince=0;
  }
  if(state==Running){
   if(d<5||md>340||nearButton)[self change:Stopping];
   else{double q=MIN(1,MIN(dt*3,dt*270/d));pos.x+=q*dx;pos.y+=q*dy;if(fabs(dx)>24)dir=dx>0?1:-1;}
  }
 }
 int k=7;double elapsed=time-start;zzz.hidden=YES;
 if(state==Running){k=25+((int)(MAX(0,elapsed)/.135)%8);}
 else if(state==Stopping||state==Settling||state==Waking){
  const Step *p=state==Stopping?stopRun:state==Settling?nap:rise;
  double ms=elapsed*1000;while(p->frame>=0&&ms>=p->ms){ms-=p->ms;p++;}
  if(p->frame>=0)k=p->frame;
  else if(state==Settling){[self change:Asleep];preview=NO;k=15;}
  else [self change:Idle];
 }else if(state==Asleep){
  k=15;double u=fmod(elapsed,2.8)/2.8;zzz.hidden=NO;zzz.alphaValue=sin(M_PI*u);[zzz setFrameOrigin:NSMakePoint(dir>0?91:12,98+26*u)];
 }
 if(state==Idle && k==7){int phase=(int)(MAX(0,elapsed)*12)%60;if(phase>=54)k=33+phase-54;}
 if(state==Idle){
  double ex=(m.x-pos.x)*dir-8,ey=pos.y+6-m.y;
  if(hypot(ex-aimX,ey-aimY)>24){aimX=ex;aimY=ey;}
  ex=aimX;ey=aimY;
  double gain=1-exp(-dt*6), turn=1-exp(-dt*3.1);
  yaw+=(6*tanh(ex/145)-yaw)*turn;
  pitch+=(5*tanh(ey/160)-pitch)*turn;
  if(yaw< -2.6)headLeft=YES;else if(yaw>2.6)headLeft=NO;
  headX=lround(yaw);headY=lround(pitch)*(headLeft?-1:1);
  gazeX+=(3*tanh(ex/125)-gazeX)*gain;
  gazeY+=(2*tanh(ey/125)-gazeY)*gain;
  int idx=7*(2+(int)round(gazeY))+3+(headLeft?-1:1)*(int)round(gazeX);
  blinkFrame=(k==35||k==36)?2:0;
  int key=((((((headX+6)*11+headY+5)*2+headLeft)*3+blinkFrame)*35+idx)*2+(dir<0));
  if(!tracked || key!=lastKey){
   NSBitmapImageRep *rep=sprite(GazeStart+idx,dir<0);rep.size=NSMakeSize(112,120);
   tracked=[[NSImage alloc]initWithSize:rep.size];[tracked addRepresentation:rep];lastKey=key;
  }
  if(view.image!=tracked)view.image=tracked;
 }else{
  if(view.image!=frames[k][dir<0])view.image=frames[k][dir<0];
  headLeft=NO;aimX=aimY=yaw=pitch=gazeX=gazeY=0;
 }
 NSPoint at=NSMakePoint(round(pos.x)-63,round(pos.y)-87);
 if(!NSEqualPoints(at,win.frame.origin)){[win setFrameOrigin:at];}
}
@end
int main(){@autoreleasepool{NSApplication *app=NSApplication.sharedApplication;[app setActivationPolicy:NSApplicationActivationPolicyAccessory];Kitty * __attribute__((objc_precise_lifetime)) pet=[Kitty new];app.delegate=pet;[app run];}return 0;}
