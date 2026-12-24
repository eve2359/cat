#import "sprites.h"
#include "swing.h"
#import <ServiceManagement/ServiceManagement.h>
#include "thumbs.h"
@interface SharpView:NSImageView
@end
@implementation SharpView
-(void)drawRect:(NSRect)dirty {
 [self.image drawInRect:self.bounds fromRect:NSZeroRect operation:NSCompositingOperationSourceOver fraction:1 respectFlipped:YES hints:@{NSImageHintInterpolation:@(NSImageInterpolationNone)}];
}
@end
#include "interaction.h"
#include "paw-cursor.h"
@interface ClickButton:NSButton
@end
@implementation ClickButton
-(BOOL)acceptsFirstMouse:(NSEvent *)event{return YES;}
@end
typedef struct {int frame,ms;} Step;
#include "times.h"
typedef enum {Idle,Running,Stopping,Settling,Asleep,Waking,Showcase,Petting,Flicking,Held,LandingPose} Mode;
static double now(void){return NSProcessInfo.processInfo.systemUptime;}
static CGFloat limit(CGFloat a,CGFloat l,CGFloat h){return MAX(l,MIN(a,h));}
static int breathLevel(double elapsed,double period){
 double phase=fmod(MAX(0,elapsed)/period,1.);
 double f=phase<.4?phase/.4:MAX(0.,(.94-phase)/.54);
 return (int)lround(2-2*cos(f*M_PI));
}
#include "party.h"
@interface Kitty : NSObject <NSApplicationDelegate,PetInput,NSMenuDelegate> {
 NSMenuItem *loginItem;
 BOOL pressed,pawVisible;
 NSButton *quitButton;
 Daily tap;
 NSPoint pressPoint,originPos;
 Swing swing;
 double contactSide;
  NSButton *cake,*toggle,*pawButton; NSWindow *guest; BOOL together; double partyStart; NSInteger lastFrame; SharpView *partyView; NSPoint savedPos; NSWindow *win; NSImageView *view; NSTextField *zzz; NSStatusItem *status; NSMenuItem *pauseItem; NSPopover *actions; NSInteger choice;
 NSImage *frames[FrameCount][2]; NSPoint pos,prev; int dir,side; Mode state;
 NSImage *tracked; int lastKey; id clickMonitor; NSPoint target,slideFrom; BOOL braking,pending,longTrip; double halfWidth; Focus focus; Fold wakeStart; double wakeBreath,wakeTail; double speed, stride,hoverUntil,start,last,idleTime,delay; BOOL paused,preview,initial;
}
@end
@implementation Kitty
#include "input-methods.h"
#include "login.h"
-(void)change:(Mode)m {
 double stamp=now(),age=stamp-start;
 if(m==Waking){
  wakeStart=state==Settling?sleepFold(age):(Fold){6,0,0};
  wakeBreath=state==Asleep?breathLevel(age,4):0;
  wakeTail=state==Asleep?breathLevel(age-.28,4):0;
 }
 if(m==Settling||m==Waking)lastKey=-1;
 if(m==Idle){idleTime=stamp;preview=NO;}
 state=m;start=stamp;
}
-(void)placeGuest {
 NSRect f=(win.screen?:NSScreen.mainScreen).visibleFrame;
 NSPoint origin=NSMakePoint(round(limit(savedPos.x-110,NSMinX(f),NSMaxX(f)-440)),round(limit(savedPos.y-96,NSMinY(f),NSMaxY(f)-260)));
 pos=NSMakePoint(origin.x+110,origin.y+96);
 [win setFrameOrigin:NSMakePoint(pos.x-63,pos.y-87)];
 [guest setFrameOrigin:origin];
}
-(void)partyTick {
 double t=MAX(0.,now()-partyStart);
 NSPoint local=[guest convertPointFromScreen:NSEvent.mouseLocation];
 pointerPos=NSMakePoint(local.x,PH/2-local.y);
 BOOL active=shifting||NSPointInRect(pointerPos,NSMakeRect(0,-10,440,205));
 NSInteger frame=(t<8.2+followDelay||active)?floor(t*30): -2-(NSInteger)floor(t*8);
 if(lastFrame==frame)return;
 lastFrame=frame;
 NSBitmapImageRep *rep=scene(t);
 NSImage *img=[[NSImage alloc]initWithSize:rep.size];[img addRepresentation:rep];
 partyView.image=img;
}
-(void)birthday:(NSButton*)sender {
 together=!together;
 if(together){
  [actions close];savedPos=pos;pending=braking=preview=NO;speed=0;
  [self change:Idle];view.hidden=YES;zzz.hidden=YES;
  seed=arc4random();resetWish();resetFlames();partyStart=now();lastFrame=-1;
  [self placeGuest];[self partyTick];[guest orderFrontRegardless];
 }else{
  [guest orderOut:nil];partyView.image=nil;view.hidden=NO;
  pos=savedPos;[win setFrameOrigin:NSMakePoint(pos.x-63,pos.y-87)];
  [self change:Idle];lastKey=-1;
 }
 [cake setAccessibilityLabel:together?@"收起生日场景":@"播放生日场景"];
 cake.contentTintColor=together?[NSColor colorWithRed:1 green:.76 blue:.38 alpha:1]:NSColor.whiteColor;
}
-(void)syncButton {
 NSString *action=paused?@"开启点击移动":@"暂停点击移动";
 pauseItem.title=action;
 toggle.title=@"";
 toggle.imagePosition=NSImageOnly;
 toggle.image=[NSImage imageWithSystemSymbolName:paused?@"play.fill":@"pause.fill" accessibilityDescription:nil];
 [toggle setAccessibilityLabel:action];
}
-(void)goToClick:(NSPoint)point {
 if(pressed||state==Held||together||paused||preview||actions.shown)return;
 for(NSScreen *screen in NSScreen.screens){
  NSRect f=screen.visibleFrame;
  if(!NSPointInRect(point,f))continue;
  halfWidth=NSWidth(screen.frame)*.5;
  target=NSMakePoint(limit(point.x,NSMinX(f)+60,NSMaxX(f)-60),limit(point.y+56,NSMinY(f)+93,NSMaxY(f)-68));
  idleTime=now();pending=YES;
  if(state==Asleep){[self change:Waking];return;}
  if(state==Settling||state==Waking)return;
  [self startTrip];return;
 }
}
-(void)startTrip {
 pending=NO;braking=NO;
 double dx=target.x-pos.x,dy=target.y-pos.y;
 longTrip=hypot(dx,dy)>halfWidth;
 if(hypot(dx,dy)<4){[self change:Idle];return;}
 if(state!=Running||dx*dir<0){speed=0;stride=0;}
 if(fabs(dx)>3)dir=dx>0?1:-1;
 [self change:Running];
}
-(void)freeze:(id)sender {
 paused=!paused;
 if(paused){
  if(clickMonitor)[NSEvent removeMonitor:clickMonitor];
  clickMonitor=nil;pending=NO;
  if(state==Running||braking){braking=NO;[self change:Stopping];}
 }else{
  __weak Kitty *pet=self;
  clickMonitor=[NSEvent addGlobalMonitorForEventsMatchingMask:NSEventMaskLeftMouseDown handler:^(NSEvent *e){
   [pet goToClick:e.locationInWindow];
  }];
 }
 [self syncButton];
}
-(void)showActions:(NSButton*)sender {
 if(actions.shown){[actions close];return;}
 [actions showRelativeToRect:sender.bounds ofView:sender preferredEdge:NSMaxXEdge];
}
-(void)demo:(NSButton*)sender {
 [actions close];
 if(together)[self birthday:cake];
 choice=sender.tag;pending=NO;preview=YES;braking=choice==5;target=slideFrom=pos;speed=0;
 switch(choice){
  case 4: case 5:[self change:Stopping];break;
  case 6:[self change:Settling];break;
  case 7:[self change:Waking];break;
  case 10:[self change:Idle];break;
  default:[self change:Showcase];break;
 }
}
-(void)selectCake:(NSMenuItem*)sender {
 cakeStyle=(int)sender.tag;
 [NSUserDefaults.standardUserDefaults setInteger:cakeStyle forKey:@"BirthdayCake"];
 for(NSMenuItem *item in sender.menu.itemArray)item.state=item==sender;
 if(together){lastFrame=-1;[self partyTick];}
}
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
 view=[[PetView alloc]initWithFrame:NSMakeRect(0,20,126,135)];((PetView*)view).owner=self; view.imageScaling=NSImageScaleProportionallyUpOrDown;[win.contentView addSubview:view];
 zzz=[NSTextField labelWithString:@"Zzz"];zzz.font=[NSFont boldSystemFontOfSize:15];zzz.textColor=[NSColor colorWithCalibratedRed:.53 green:.46 blue:.67 alpha:1];[zzz sizeToFit];[win.contentView addSubview:zzz];
 guest=[[NSWindow alloc]initWithContentRect:NSMakeRect(0,0,PW/2,PH/2) styleMask:NSWindowStyleMaskBorderless backing:NSBackingStoreBuffered defer:NO];
 guest.opaque=NO;guest.backgroundColor=NSColor.clearColor;guest.hasShadow=NO;guest.ignoresMouseEvents=YES;
 guest.level=win.level;guest.collectionBehavior=win.collectionBehavior;
 loadKit([NSBundle.mainBundle pathForResource:@"Golden" ofType:@"png"]);
 partyView=[[SharpView alloc]initWithFrame:guest.contentView.bounds];
 [guest.contentView addSubview:partyView];
 for(int i=0;i<4;i++){
  NSButton *btn=[[ClickButton alloc]initWithFrame:NSMakeRect(2+31*i,0,28,28)];
  btn.bordered=NO;btn.wantsLayer=YES;btn.hidden=YES;
  btn.layer.backgroundColor=[NSColor colorWithWhite:.12 alpha:.96].CGColor;
  btn.layer.cornerRadius=14;btn.layer.borderWidth=1;
  btn.layer.borderColor=[NSColor colorWithWhite:.7 alpha:.65].CGColor;
  btn.title=@"";btn.imagePosition=NSImageOnly;btn.contentTintColor=NSColor.whiteColor;btn.target=self;
  if(i==0){toggle=btn;btn.action=@selector(freeze:);}
  else if(i==1){
   pawButton=btn;btn.action=@selector(showActions:);
   btn.image=[NSImage imageWithSystemSymbolName:@"pawprint.fill" accessibilityDescription:nil] ?: [NSImage imageWithSystemSymbolName:@"bolt.fill" accessibilityDescription:nil];
   [btn setAccessibilityLabel:@"选择动作"];
  }
  else if(i==2){
   cake=btn;btn.action=@selector(birthday:);
   btn.image=[NSImage imageWithSystemSymbolName:@"birthday.cake.fill" accessibilityDescription:nil] ?: [NSImage imageWithSystemSymbolName:@"gift.fill" accessibilityDescription:nil];
   [btn setAccessibilityLabel:@"播放生日场景"];
  }
  else {
   quitButton=btn;btn.action=@selector(terminate:);btn.target=NSApp;
   btn.image=[NSImage imageWithSystemSymbolName:@"xmark" accessibilityDescription:@"退出 EvE"];
   btn.toolTip=@"退出 EvE";[btn setAccessibilityLabel:btn.toolTip];
  }
  [win.contentView addSubview:btn];
 }
 status=[NSStatusBar.systemStatusBar statusItemWithLength:NSVariableStatusItemLength];status.button.title=@"🐾";status.button.toolTip=@"EvE · 独立桌面版";
 NSMenu *menu=[NSMenu new];status.menu=menu;
 pauseItem=[menu addItemWithTitle:@"暂停点击移动" action:@selector(freeze:) keyEquivalent:@""];pauseItem.target=self;
 toggle.hidden=YES;paused=YES;[self syncButton];
 [menu addItem:NSMenuItem.separatorItem];
 actions=[NSPopover new];actions.behavior=NSPopoverBehaviorTransient;
 NSViewController *vc=[NSViewController new];
 vc.view=[[NSView alloc]initWithFrame:NSMakeRect(0,0,232,160)];
 NSArray *names=@[@"挥挥爪",@"蹦一下",@"傲娇扭头",@"舔爪爪",@"蹭蹭入睡",@"伸懒腰"];
 for(NSInteger i=0;i<names.count;i++){
  ClickButton *tile=[[ClickButton alloc]initWithFrame:NSMakeRect(10+72*(i%3),82-72*(i/3),68,68)];
  tile.bordered=NO;tile.title=names[i];tile.imagePosition=NSImageAbove;
  tile.font=[NSFont systemFontOfSize:11 weight:NSFontWeightMedium];tile.alignment=NSTextAlignmentCenter;
  tile.imageScaling=NSImageScaleNone;
  tile.wantsLayer=YES;tile.layer.cornerRadius=10;
  tile.layer.backgroundColor=[NSColor colorWithWhite:.65 alpha:.16].CGColor;
  tile.tag=i<4?i:i+2;tile.image=actionThumbnail(tile.tag);tile.target=self;tile.action=@selector(demo:);
  [tile setAccessibilityLabel:names[i]];[vc.view addSubview:tile];
 }
 actions.contentViewController=vc;actions.contentSize=vc.view.frame.size;
 NSMenuItem *cakes=[menu addItemWithTitle:@"生日蛋糕" action:nil keyEquivalent:@""];
 cakes.submenu=[NSMenu new];
 cakeStyle=(int)limit([NSUserDefaults.standardUserDefaults integerForKey:@"BirthdayCake"],0,2);
 NSArray *flavors=@[@"草莓奶油",@"巧克力樱桃",@"双层星空"];
 for(int i=0;i<3;i++){
  NSMenuItem *m=[cakes.submenu addItemWithTitle:flavors[i] action:@selector(selectCake:) keyEquivalent:@""];
  m.tag=i;m.target=self;m.state=i==cakeStyle;
 }
 loginItem=[menu addItemWithTitle:@"登录时启动 EvE" action:@selector(toggleLogin:) keyEquivalent:@""];
 loginItem.target=self;menu.delegate=self;
 [self menuNeedsUpdate:menu];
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
 double md=hypot(m.x-pos.x,m.y-pos.y);
 NSRect area=[win convertRectToScreen:toggle.frame];
 NSPoint loc=[win convertPointFromScreen:m];
 BOOL overCat=together&&NSPointInRect(loc,NSMakeRect(14,28,98,102));
 if(!together && view.image && NSPointInRect(loc,view.frame)){
  NSBitmapImageRep *rep=(NSBitmapImageRep *)view.image.representations.firstObject;
  int px=(int)(loc.x*W/126.0),py=H-1-(int)((loc.y-20)*H/135.0);
  if(px>=0&&px<W&&py>=0&&py<H)overCat=rep.bitmapData[py*rep.bytesPerRow+4*px+3]>40;
 }
 BOOL onButton=!toggle.hidden&&(NSPointInRect(m,area)||NSPointInRect(loc,pawButton.frame)||NSPointInRect(loc,cake.frame)||NSPointInRect(loc,quitButton.frame));
 BOOL bridge=!toggle.hidden&&NSPointInRect(loc,NSMakeRect(2,25,121,14));
 if(overCat||onButton||bridge||(!toggle.hidden&&NSPointInRect(loc,NSMakeRect(2,0,121,28))))hoverUntil=time+.16;
 BOOL nearButton=state!=Held&&(actions.shown||time<hoverUntil);
 toggle.hidden=!nearButton;pawButton.hidden=!nearButton;cake.hidden=quitButton.hidden=!nearButton;
 win.ignoresMouseEvents=!(pressed||onButton||(!together&&overCat));
 BOOL pet=!together&&!actions.shown&&!onButton&&overCat&&state!=Held&&state!=Settling&&state!=Asleep&&
          (pressed?tap==Rub:([self touchAt:loc]==Rub||state==Petting));
 if(pet)[petCursor() set];
 else if(pawVisible&&NSCursor.currentCursor==petCursor())[NSCursor.arrowCursor set];
 pawVisible=pet;
 if(together){[self partyTick];return;}
 if(!preview){
  if(state==Asleep && moved && md<205)[self change:Waking];
  if(state==Asleep&&pending)[self change:Waking];
  if(state==Idle){
   if(pressed||actions.shown||(moved&&md<205))idleTime=time;
   if(pending&&!paused)[self startTrip];
   else if(time-idleTime>=delay)[self change:Settling];
  }
  if(state==Running){
   double dx=target.x-pos.x,dy=target.y-pos.y,d=hypot(dx,dy);
   speed=MIN(270,speed+330*dt);
   if(!longTrip)speed=MIN(speed,sqrt(2*880*d));
   double step=speed*dt;
   if(longTrip && d<=speed*.09+step){
    braking=YES;slideFrom=pos;[self change:Stopping];
   }else if(d<=step){
    pos=target;braking=NO;[self change:Stopping];
   }else{
    pos.x+=dx*step/d;pos.y+=dy*step/d;
    stride+=dt*(4.5+speed/85.);
   }
  }
  if(state==Stopping && braking){
   double u=limit((time-start)/.18,0,1),q=u*(2-u);
   pos.x=slideFrom.x+(target.x-slideFrom.x)*q;
   pos.y=slideFrom.y+(target.y-slideFrom.y)*q;
   if(u>=1)pos=target;
  }
 }
 int k=7;double elapsed=time-start;zzz.hidden=YES;
 if((state==LandingPose&&elapsed>=landTime)||(state==Petting&&elapsed>=rubTime)||(state==Flicking&&elapsed>=swishTime)){
  [self change:Idle];elapsed=0;
 }
 if(state==Showcase){
  const Step *p=acts[choice];
  double ms=MAX(0,elapsed)*1000;
  while(p->frame>=0&&ms>=p->ms){ms-=p->ms;p++;}
  if(p->frame<0)[self change:Idle];else k=p->frame;
 }
 if(state==Running){k=25+((int)stride%8);}
 else if(state==Settling){
  if(elapsed>=settleTime){[self change:Asleep];preview=NO;k=SleepStart;}
 }else if(state==Waking){
  if(elapsed>=wakeTime){
   [self change:Idle];elapsed=0;focus=(Focus){.yaw=1,.eyeX=1};
  }
 }else if(state==Stopping){
  const Step *p=braking?brakeRun:stopRun;
  double ms=elapsed*1000;while(p->frame>=0&&ms>=p->ms){ms-=p->ms;p++;}
  if(p->frame>=0)k=p->frame;
  else {braking=NO;[self change:Idle];}
 }else if(state==Asleep){
  k=SleepStart+5*breathLevel(elapsed,4)+breathLevel(elapsed-.28,4);double u=fmod(elapsed,2.8)/2.8;zzz.hidden=NO;zzz.alphaValue=sin(M_PI*u);[zzz setFrameOrigin:NSMakePoint(dir>0?91:12,98+26*u)];
 }
 if(state==Idle && k==7){int phase=(int)(MAX(0,elapsed)*12)%60;if(phase>=54)k=33+phase-54;}
 double untilNap=delay-(time-idleTime);
 if(state==Settling||state==Waking){
  int key=(state==Waking?-12000000:-10000000)-(int)(MAX(0,elapsed)*45);
  if(key!=lastKey){
   NSBitmapImageRep *rep=state==Waking?wakeFrame(elapsed,dir<0,wakeStart,wakeBreath,wakeTail):settleFrame(elapsed,dir<0);
   rep.size=NSMakeSize(112,120);
   tracked=[[NSImage alloc]initWithSize:rep.size];[tracked addRepresentation:rep];
   view.image=tracked;lastKey=key;
  }
  headLeft=NO;focus=(Focus){0};
 }else if(state==Held){
  advanceSwing(&swing,pos,dir,dt);
  NSBitmapImageRep *rep=swingFrame(elapsed,swing,dir<0);
  rep.size=NSMakeSize(112,120);
  NSImage *im=[[NSImage alloc]initWithSize:rep.size];
  [im addRepresentation:rep];view.image=im;
 }else if(state==LandingPose||state==Petting||state==Flicking){
  double lean=state==Petting?limit(((m.x-pos.x)*dir-8)/15.,-1,1):contactSide;
  if(fabs(lean)<.22)lean=contactSide*.22;
  [self showDaily:state==LandingPose?Land:state==Petting?Rub:Swish elapsed:elapsed side:lean];
 }else if(state==Idle&&untilNap<=peekTime&&untilNap>0){
  [self showDaily:Peek elapsed:peekTime-untilNap side:0];
 }else if(state==Idle){
  double ex=(m.x-pos.x)*dir-8,ey=pos.y+6-m.y;
  followPointer(&focus,ex,ey,dt);
  blinkFrame=(k==35||k==36)?2:0;
  chestLift=breathLevel(elapsed,3);
  tailPhase=breathLevel(elapsed-.22,3);
  int key=focusKey(focus,blinkFrame,dir<0,chestLift,tailPhase);
  if(!tracked || key!=lastKey){
   NSBitmapImageRep *rep=lookingFrame(focus,dir<0);rep.size=NSMakeSize(112,120);
   tracked=[[NSImage alloc]initWithSize:rep.size];[tracked addRepresentation:rep];lastKey=key;
  }
  if(view.image!=tracked)view.image=tracked;
 }else{
  if(view.image!=frames[k][dir<0])view.image=frames[k][dir<0];
  headLeft=NO;focus=(Focus){0};
 }
 NSPoint at=NSMakePoint(round(pos.x)-63,round(pos.y)-87);
 if(!NSEqualPoints(at,win.frame.origin)){[win setFrameOrigin:at];}
}
@end
int main(){@autoreleasepool{NSApplication *app=NSApplication.sharedApplication;[app setActivationPolicy:NSApplicationActivationPolicyAccessory];Kitty * __attribute__((objc_precise_lifetime)) pet=[Kitty new];app.delegate=pet;[app run];}return 0;}
