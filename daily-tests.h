 // Dispatch local mouse events through the actual view, without moving the system cursor.
 [win orderFrontRegardless];
 assert(loginItem && loginItem.target==self);
 NSURL *scratch=[NSURL fileURLWithPath:[NSTemporaryDirectory() stringByAppendingPathComponent:NSUUID.UUID.UUIDString]];
 NSURL *job=[scratch URLByAppendingPathComponent:@"check.plist"];
 assert(saveLoginJob(job,YES,NULL));
 NSDictionary *plist=[NSDictionary dictionaryWithContentsOfURL:job error:NULL];
 assert([plist[@"ProgramArguments"][1] isEqual:NSBundle.mainBundle.bundlePath]);
 assert(saveLoginJob(job,NO,NULL) && ![NSFileManager.defaultManager fileExistsAtPath:job.path]);
 [NSFileManager.defaultManager removeItemAtURL:scratch error:NULL];
 fprintf(stderr,"PASS isolated login configuration on/off\n");
 if(@available(macOS 13.0,*)){
  [self menuNeedsUpdate:status.menu];
  assert(loginItem.action==@selector(toggleLogin:));
  fprintf(stderr,"login item status %ld\n",(long)SMAppService.mainAppService.status);
 }
 for(int flip=0;flip<2;flip++){
  dir=flip?-1:1;[self change:Idle];clockTime+=.05;[self tick];
  for(int i=0;i<3;i++){
   NSPoint p=i==0?NSMakePoint(72,96):i==1?NSMakePoint(31,68):NSMakePoint(67,60);
   if(flip)p.x=126-p.x;
   fake=[win convertPointToScreen:p];clockTime+=.05;[self tick];
   assert(!win.ignoresMouseEvents && [win.contentView hitTest:p]==view);
   assert(handVisible && NSCursor.currentCursor==petCursor());
   fake=[win convertPointToScreen:NSMakePoint(3,148)];clockTime+=.02;[self tick];
   assert(!handVisible && NSCursor.currentCursor!=petCursor());
   fake=[win convertPointToScreen:p];clockTime+=.02;[self tick];
   #define CLICK_EVENT(kind,pt) [NSEvent mouseEventWithType:kind location:pt modifierFlags:0 timestamp:clockTime windowNumber:win.windowNumber context:nil eventNumber:1 clickCount:1 pressure:1]
   [win sendEvent:CLICK_EVENT(NSEventTypeLeftMouseDown,p)];
   assert(pressed&&NSCursor.currentCursor==grabCursor());
   assert(NSEqualPoints(grabCursor().hotSpot,petCursor().hotSpot));
   if(i==2){
    NSPoint q=NSMakePoint(p.x+44,p.y+30);
    fake=[win convertPointToScreen:q];clockTime+=.04;
    [win sendEvent:CLICK_EVENT(NSEventTypeLeftMouseDragged,q)];
    [self tick];
    assert(NSCursor.currentCursor==grabCursor());
    assert(swing.x*dir<0 && swing.y>0);
    assert(state==Held&&pos.x==home.x+44&&pos.y==home.y+30&&toggle.hidden);
   }
   [win sendEvent:CLICK_EVENT(NSEventTypeLeftMouseUp,[win convertPointFromScreen:fake])];
   assert(NSCursor.currentCursor!=grabCursor());
   if(i!=2)assert(NSCursor.currentCursor==petCursor());
   assert(!pressed && state==(i==0?Petting:i==1?Flicking:LandingPose));
   for(int j=0;j<85;j++){clockTime+=.04;[self tick];}
   assert(state==Idle && paused);
   pos=home;[self tick];
  }
 }
 dir=1;delay=10;[self change:Idle];
 fake=NSMakePoint(home.x+300,home.y);clockTime+=7.1;[self tick];
 assert(state==Idle&&lastKey< -1);int peekKey=lastKey;
 clockTime+=2;[self tick];assert(state==Idle&&lastKey< -1&&lastKey!=peekKey);
 clockTime+=1;[self tick];assert(state==Settling);
 clockTime+=7;[self tick];assert(state==Asleep);
 delay=180;[self change:Idle];clockTime+=.04;[self tick];
 fprintf(stderr,"PASS head, tail, drag, landing, both directions, idle peek/nap\n");
