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
