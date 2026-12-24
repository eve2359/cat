// Work from the actual frames; zoom into the face for eye and head gestures.
static NSImage *actionThumbnail(NSInteger i){
 const int keys[]={WaveStart+9,110,76,WashStart+11,4,42,20,24,57,62,7};
 headLeft=i==1;headX=i==1?-6:0;headY=i==2?-5:0;blinkFrame=0;
 NSBitmapImageRep *rep=sprite(keys[i],NO);
 headLeft=NO;headX=headY=0;
 NSImage *source=[[NSImage alloc]initWithSize:NSMakeSize(W,H)];
 [source addRepresentation:rep];
 int l=W,r=0,t=H,b=0;
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  if(rep.bitmapData[y*rep.bytesPerRow+x*4+3]<100)continue;
  l=MIN(l,x);r=MAX(r,x);t=MIN(t,y);b=MAX(b,y);
 }
 NSRect crop=NSMakeRect(l,H-b-1,r-l+1,b-t+1);
 CGFloat scale=MIN(40./crop.size.width,39./crop.size.height);
 NSSize size=NSMakeSize(round(crop.size.width*scale),round(crop.size.height*scale));
 NSRect box=NSMakeRect(round((42-size.width)/2),round((42-size.height)/2),size.width,size.height);
 NSImage *icon=[NSImage imageWithSize:NSMakeSize(42,42) flipped:NO drawingHandler:^BOOL(NSRect bounds){
  [source drawInRect:box fromRect:crop operation:NSCompositingOperationSourceOver fraction:1 respectFlipped:NO hints:@{NSImageHintInterpolation:@(NSImageInterpolationHigh)}];
  return YES;
 }];
 icon.template=NO;
 return icon;
}
