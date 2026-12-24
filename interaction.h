// Keep button handling in AppKit. The image view accepts the first click
// without activating the desktop pet or stealing keyboard focus.
@class PetView;
@protocol PetInput <NSObject>
-(void)pressAt:(NSPoint)point;
-(void)moveTo:(NSPoint)point;
-(void)releaseAt:(NSPoint)point;
@end
@interface PetView:SharpView
@property(nonatomic,weak) id<PetInput> owner;
@end
@implementation PetView
-(BOOL)acceptsFirstMouse:(NSEvent *)e{return YES;}
-(void)mouseDown:(NSEvent *)e{[self.owner pressAt:[self.window convertPointToScreen:e.locationInWindow]];}
-(void)mouseDragged:(NSEvent *)e{[self.owner moveTo:[self.window convertPointToScreen:e.locationInWindow]];}
-(void)mouseUp:(NSEvent *)e{[self.owner releaseAt:[self.window convertPointToScreen:e.locationInWindow]];}
@end
