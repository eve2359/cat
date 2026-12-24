s=open('cat.m').read().replace('static double now(void){return NSProcessInfo.processInfo.systemUptime;}','static double clockTime=1; static NSPoint fake; static double now(void){return clockTime;}').replace('NSEvent.mouseLocation','fake').replace('prev=fake;', 'fake=NSMakePoint(NSMidX(NSScreen.mainScreen.visibleFrame),NSMidY(NSScreen.mainScreen.visibleFrame));prev=fake;')
s=s.replace('[win orderFrontRegardless];','''NSPoint home=pos;
 #include "daily-tests.h"
 NSPoint far=NSMakePoint(home.x+324,home.y-56);
 [self goToClick:far];assert(paused && state==Idle);
 [self freeze:nil];assert(clickMonitor && !paused);
 for(int t=0;t<2;t++){
  assert(pawButton.image && pawButton.title.length==0);
  BOOL oldPause=paused;
  fake=[win convertPointToScreen:NSMakePoint(65,88)];clockTime+=.03;[self tick];
  assert(!pawButton.hidden&&!toggle.hidden);
  assert(quitButton.image&&!quitButton.hidden&&quitButton.target==NSApp&&quitButton.action==@selector(terminate:));
  fake=[win convertPointToScreen:NSMakePoint(109,14)];clockTime+=.04;[self tick];
  assert(!win.ignoresMouseEvents && !handVisible && [win.contentView hitTest:NSMakePoint(109,14)]==quitButton);
  assert(cake.image && !cake.hidden && cake.title.length==0);
  fake=[win convertPointToScreen:NSMakePoint(78,14)];clockTime+=.04;[self tick];
  assert(!win.ignoresMouseEvents);
  [cake performClick:nil];assert(together && guest.visible && guest.ignoresMouseEvents);
  assert(paused==oldPause && view.hidden && partyView.image.valid);
  NSRect bounds=win.screen.visibleFrame;
  for(int i=0;i<2;i++){
   savedPos=NSMakePoint(i?NSMaxX(bounds)-60:NSMinX(bounds)+60,i?NSMaxY(bounds)-68:NSMinY(bounds)+95);
   [self placeGuest];assert(NSContainsRect(bounds,guest.frame));
  }
  savedPos=home;[self placeGuest];
  [self goToClick:far];assert(!pending);
  for(int j=0;j<(t==0?245:42);j++){
    clockTime=partyStart+j/25.;[self tick];
    assert(together && partyView.image.valid && NSEqualPoints(pos,home));
    if(!t){
      NSBitmapImageRep *rep=(id)partyView.image.representations.firstObject;
      [[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[NSString stringWithFormat:@"demo/p%03d.png",j] atomically:YES];
    }
  }
  fprintf(stderr,"PASS birthday toggle, playback, edges, movement lock\\n");
  if(!t){
   fake=[guest convertPointToScreen:NSMakePoint(228,235)];
   for(int i=0;i<12;i++){clockTime+=.04;[self tick];}
   assert(shifting && hypot(dots[6][4][3].dx,dots[6][4][3].dy)>8);
   assert(guest.ignoresMouseEvents && !dots[0][4][3].dx);
   fake=[guest convertPointToScreen:NSMakePoint(22,29)];
   for(int i=0;i<22;i++){clockTime+=.04;[self tick];}
   assert(!shifting && dots[6][4][3].dx==0 && dots[6][4][3].dy==0);
   fprintf(stderr,"PASS window mouse mapping, scatter and return\\n");
  }
  NSMenu *choices=[status.menu itemWithTitle:@"生日蛋糕"].submenu;
  assert(choices.numberOfItems==3);
  for(int c=0;c<3;c++){
   [self selectCake:[choices itemAtIndex:c]];assert(cakeStyle==c&&[choices itemAtIndex:c].state);
  }
  [self selectCake:[choices itemAtIndex:0]];
  fake=[win convertPointToScreen:NSMakePoint(65,88)];clockTime+=.04;[self tick];
  fake=[win convertPointToScreen:NSMakePoint(78,14)];clockTime+=.04;[self tick];
  assert(!cake.hidden && !win.ignoresMouseEvents);
  [cake performClick:nil];assert(!together&&!guest.visible&&paused==oldPause);
  fake=[win convertPointToScreen:NSMakePoint(47,14)];clockTime+=.04;[self tick];
  fake=[win convertPointToScreen:NSMakePoint(47,14)];clockTime+=.04;[self tick];
  assert(!win.ignoresMouseEvents);
  assert(pawButton.action==@selector(showActions:));
 [win orderFrontRegardless];actions.animates=NO;
 [pawButton performClick:nil];assert(actions.shown);
 NSView *panel=actions.contentViewController.view;
 [panel layoutSubtreeIfNeeded];[panel displayIfNeeded];
 NSBitmapImageRep *snap=[panel bitmapImageRepForCachingDisplayInRect:panel.bounds];
 [panel cacheDisplayInRect:panel.bounds toBitmapImageRep:snap];
 [[snap representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:@"six.png" atomically:YES];
 [pawButton performClick:nil];assert(!actions.shown);
 NSArray *tiles=actions.contentViewController.view.subviews;assert(tiles.count==6);
 for(NSButton *mi in tiles){
  assert((mi.tag<4||mi.tag==6||mi.tag==7) && mi.title.length>0 && mi.imagePosition==NSImageAbove && mi.image.TIFFRepresentation.length);
  [mi performClick:nil];assert(choice==mi.tag && state==(mi.tag<4?Showcase:mi.tag==6?Settling:Waking));
  int levels=0,tails=0;
  for(int j=0;j<600;j++){
   clockTime+=.025;[self tick];assert(NSEqualPoints(pos,home)&&paused==oldPause);
   if(mi.tag==6&&j<260){
    if(j<185)assert(state==Settling);else if(j>=186)assert(state==Asleep);
    if(j==246)assert(!zzz.hidden);
   }
   if(t==0&&mi.tag==6&&j<300){
    NSRect box=view.frame;
    NSBitmapImageRep *pic=[win.contentView bitmapImageRepForCachingDisplayInRect:box];
    [win.contentView cacheDisplayInRect:box toBitmapImageRep:pic];
    [[pic representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[NSString stringWithFormat:@"demo/nap-%03d.png",j] atomically:YES];
    NSBitmapImageRep *r=(NSBitmapImageRep *)view.image.representations.firstObject;
    [[r representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[NSString stringWithFormat:@"demo/%ld-%03d.png",(long)mi.tag,j] atomically:YES];
   }
   if(state==Idle){levels|=1<<chestLift;tails|=1<<tailPhase;}
   if(state==Asleep)for(int f=SleepStart;f<GazeStart;f++)if(view.image==frames[f][dir<0]){levels|=1<<((f-SleepStart)/5);tails|=1<<((f-SleepStart)%5); }
  }
  if(mi.tag==7||mi.tag==6)assert(levels==31 && tails==31);
  assert(!preview&&(state==Idle||state==Asleep));
 }
  [toggle performClick:nil];
 }
 fprintf(stderr,"PASS hover, paw button with movement enabled and paused, in-place preview and return to idle\\n");
 fake=far;
 for(int j=0;j<60;j++){clockTime+=.02;[self tick];}
 assert(NSEqualPoints(pos,home)&&state==Idle);
 BOOL skidSeen=NO;
 for(int j=0;j<160;j++){
  if(j==15)[self goToClick:far];
  clockTime+=.025;[self tick];
  if(braking)skidSeen=YES;
  NSBitmapImageRep *r=(NSBitmapImageRep *)view.image.representations.firstObject;
  [[r representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:[NSString stringWithFormat:@"demo/%03d.png",j] atomically:YES];
  printf("%d %.2f %.2f %d\\n",j,pos.x-home.x,pos.y-home.y,braking);
 }
 assert(state==Idle&&skidSeen==(324>halfWidth)&&NSEqualPoints(pos,target));
 NSRect screenRect=NSScreen.mainScreen.visibleFrame;
 double half=NSWidth(NSScreen.mainScreen.frame)/2;
 NSPoint base=NSMakePoint(NSMinX(screenRect)+95,NSMidY(screenRect));
 for(int delta=-1;delta<=1;delta++){
  pos=base;fake=NSMakePoint(pos.x+half+delta,pos.y-56);
  [self goToClick:fake];assert(longTrip==(delta>0));BOOL seen=NO;
  for(int j=0;j<2500 && state!=Idle;j++){clockTime+=.02;[self tick];seen|=braking;}
  assert(state==Idle && seen==(delta>0) && NSEqualPoints(pos,target));
  fprintf(stderr,"distance %.0f threshold %.0f skid %d\\n",half+delta,half,seen);
 }
 pos=base;[self goToClick:NSMakePoint(pos.x+half+30,pos.y-56)];assert(longTrip);
 for(int j=0;j<20;j++){clockTime+=.02;[self tick];}
 [self goToClick:NSMakePoint(pos.x+100,pos.y-56)];assert(!longTrip);
 for(int j=0;j<110;j++){clockTime+=.02;[self tick];assert(!braking);}
 pos=NSMakePoint(home.x+324,home.y);
 [self goToClick:NSMakePoint(pos.x-30,pos.y-56)];
 for(int j=0;j<90;j++){clockTime+=.025;[self tick];assert(!braking);}
 assert(state==Idle&&NSEqualPoints(pos,target));
 [self goToClick:NSMakePoint(home.x,home.y-56)];
 for(int j=0;j<12;j++){clockTime+=.025;[self tick];}
 [self goToClick:far];
 for(int j=0;j<100;j++){clockTime+=.025;[self tick];}
 assert(NSEqualPoints(pos,target));
 [self goToClick:NSMakePoint(home.x,home.y-56)];
 for(int j=0;j<12;j++){clockTime+=.025;[self tick];}
 [self freeze:nil];assert(!clickMonitor&&paused);
 NSPoint hold=pos;
 for(int j=0;j<100;j++){clockTime+=.025;[self tick];}
 assert(NSEqualPoints(hold,pos));
 [self freeze:nil];NSRect f=NSScreen.mainScreen.visibleFrame;
 [self goToClick:NSMakePoint(NSMinX(f)+2,NSMinY(f)+2)];
 assert(target.x==NSMinX(f)+60&&target.y==NSMinY(f)+93);
 fprintf(stderr,"PASS click-only, pause, short walk, long skid, retarget, edges\\n");exit(0);''')
s=s.replace('[NSUserDefaults.standardUserDefaults setInteger:cakeStyle forKey:@"BirthdayCake"];','').replace('[NSUserDefaults.standardUserDefaults integerForKey:@"BirthdayCake"]','0')
open('test.m','w').write(s)
