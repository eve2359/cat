// Upright open hand, with the palm over the original mouse hit point.
static NSCursor *petCursor(void){
 static NSCursor *cursor;
 if(cursor)return cursor;
 NSImage *image=[NSImage imageWithSize:NSMakeSize(22,26) flipped:YES drawingHandler:^BOOL(NSRect rect){
  NSBezierPath *hand=[NSBezierPath bezierPath];
  [hand moveToPoint:NSMakePoint(7,15)];
  [hand lineToPoint:NSMakePoint(7,5)];
  [hand curveToPoint:NSMakePoint(10.25,5) controlPoint1:NSMakePoint(7,2.5) controlPoint2:NSMakePoint(10.25,2.5)];
  [hand lineToPoint:NSMakePoint(10.25,3)];
  [hand curveToPoint:NSMakePoint(13.65,3) controlPoint1:NSMakePoint(10.25,.5) controlPoint2:NSMakePoint(13.65,.5)];
  [hand lineToPoint:NSMakePoint(13.65,6)];
  [hand curveToPoint:NSMakePoint(17,6) controlPoint1:NSMakePoint(13.65,3.5) controlPoint2:NSMakePoint(17,3.5)];
  [hand lineToPoint:NSMakePoint(17,9)];
  [hand curveToPoint:NSMakePoint(20,9) controlPoint1:NSMakePoint(17,6.6) controlPoint2:NSMakePoint(20,6.6)];
  [hand lineToPoint:NSMakePoint(20,17)];
  [hand curveToPoint:NSMakePoint(14,24) controlPoint1:NSMakePoint(20,22) controlPoint2:NSMakePoint(18,24)];
  [hand lineToPoint:NSMakePoint(10,24)];
  [hand curveToPoint:NSMakePoint(5.5,21) controlPoint1:NSMakePoint(8,24) controlPoint2:NSMakePoint(6.5,23)];
  [hand lineToPoint:NSMakePoint(1.5,14)];
  [hand curveToPoint:NSMakePoint(4.6,12.4) controlPoint1:NSMakePoint(.3,11.6) controlPoint2:NSMakePoint(3,10.5)];
  [hand closePath];
  [NSColor.whiteColor setFill];[hand fill];
  [hand moveToPoint:NSMakePoint(10.25,5)];[hand lineToPoint:NSMakePoint(10.25,12)];
  [hand moveToPoint:NSMakePoint(13.65,6)];[hand lineToPoint:NSMakePoint(13.65,12)];
  [hand moveToPoint:NSMakePoint(17,9)];[hand lineToPoint:NSMakePoint(17,13)];
  hand.lineWidth=1.25;hand.lineJoinStyle=NSLineJoinStyleRound;hand.lineCapStyle=NSLineCapStyleRound;
  [NSColor.blackColor setStroke];[hand stroke];
  return YES;
 }];
 cursor=[[NSCursor alloc]initWithImage:image hotSpot:NSMakePoint(12,14)];
 return cursor;
}

// Keep the palm and hotspot aligned with the open hand as the fingers curl.
static NSCursor *grabCursor(void){
 static NSCursor *cursor;
 if(cursor)return cursor;
 NSImage *image=[NSImage imageWithSize:NSMakeSize(22,26) flipped:YES drawingHandler:^BOOL(NSRect rect){
  NSBezierPath *hand=[NSBezierPath bezierPath];
  [hand moveToPoint:NSMakePoint(5.5,10)];
  [hand lineToPoint:NSMakePoint(5.5,7)];
  [hand curveToPoint:NSMakePoint(9.25,7) controlPoint1:NSMakePoint(5.5,4.5) controlPoint2:NSMakePoint(9.25,4.5)];
  [hand lineToPoint:NSMakePoint(9.25,5.7)];
  [hand curveToPoint:NSMakePoint(13,5.7) controlPoint1:NSMakePoint(9.25,3.2) controlPoint2:NSMakePoint(13,3.2)];
  [hand lineToPoint:NSMakePoint(13,7)];
  [hand curveToPoint:NSMakePoint(16.75,7) controlPoint1:NSMakePoint(13,4.5) controlPoint2:NSMakePoint(16.75,4.5)];
  [hand lineToPoint:NSMakePoint(16.75,9)];
  [hand curveToPoint:NSMakePoint(20.5,9) controlPoint1:NSMakePoint(16.75,6.5) controlPoint2:NSMakePoint(20.5,6.5)];
  [hand lineToPoint:NSMakePoint(20.5,16)];
  [hand curveToPoint:NSMakePoint(18.5,24) controlPoint1:NSMakePoint(20.5,19) controlPoint2:NSMakePoint(18.5,21)];
  [hand lineToPoint:NSMakePoint(7,24)];
  [hand curveToPoint:NSMakePoint(2,15) controlPoint1:NSMakePoint(7,21) controlPoint2:NSMakePoint(2,20)];
  [hand curveToPoint:NSMakePoint(5.5,10) controlPoint1:NSMakePoint(2,12) controlPoint2:NSMakePoint(3.5,10)];
  [hand closePath];
  [NSColor.whiteColor setFill];[hand fill];
  CGFloat start[]={10,7,7,9},end[]={14,10,10.5,11.5};
  for(int i=0;i<4;i++){
   [hand moveToPoint:NSMakePoint(5.5+3.75*i,start[i])];
   [hand lineToPoint:NSMakePoint(5.5+3.75*i,end[i])];
  }
  hand.lineWidth=1.25;hand.lineJoinStyle=NSLineJoinStyleRound;hand.lineCapStyle=NSLineCapStyleRound;
  [NSColor.blackColor setStroke];[hand stroke];
  return YES;
 }];
 cursor=[[NSCursor alloc]initWithImage:image hotSpot:petCursor().hotSpot];
 return cursor;
}
