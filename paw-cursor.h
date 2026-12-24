// Four pink pads, a cream paw and a dark one-pixel outline.
static NSCursor *petCursor(void){
 static NSCursor *cursor;
 if(cursor)return cursor;
 static const char *shape[]={
 ".....##..##.....",
 "....#ww##ww#....",
 "....#pp##pp#....",
 ".##.#pp##pp#.##.",
 "#ww#wwwwwwww#ww#",
 "#pp#wwwwwwww#pp#",
 "#ppwwwppppwwwpp#",
 ".#wwwppppppwww#.",
 ".#wwppppppppww#.",
 ".#wwppppppppww#.",
 ".#wwpppwwpppww#.",
 "..#wwwwwwwwww#..",
 "...##wwwwww##...",
 ".....######....."};
 NSImage *image=[NSImage imageWithSize:NSMakeSize(24,21) flipped:YES drawingHandler:^BOOL(NSRect rect){
  [NSGraphicsContext currentContext].shouldAntialias=NO;
  for(int y=0;y<14;y++)for(int x=0;x<16;x++){
   char c=shape[y][x];if(c=='.')continue;
   NSColor *color=c=='#'?[NSColor colorWithSRGBRed:.14 green:.10 blue:.16 alpha:1]:
    c=='p'?[NSColor colorWithSRGBRed:1 green:.56 blue:.65 alpha:1]:
    [NSColor colorWithSRGBRed:1 green:.95 blue:.91 alpha:1];
   [color setFill];NSRectFill(NSMakeRect(1.5*x,1.5*y,1.5,1.5));
  }
  return YES;
 }];
 cursor=[[NSCursor alloc]initWithImage:image hotSpot:NSMakePoint(12,10)];
 return cursor;
}
