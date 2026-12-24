-(Daily)touchAt:(NSPoint)local {
 double x=local.x*W/126.,y=H-(local.y-20)*H/135.-22;
 x=(dir<0?W-x:x)-16;
 if(y>=114 && x<66)return Swish;
 else if(y<=124 && x>38)return Rub;
 else return Peek;
}
-(void)pressAt:(NSPoint)m {
 if(together||actions.shown)return;
 NSPoint local=[win convertPointFromScreen:m];
 tap=[self touchAt:local];
 if(state==Asleep||state==Settling)tap=Peek;
 contactSide=(dir<0?126-local.x:local.x)*W/126.<124?-1:1;
 pressed=YES;pressPoint=lastDrag=m;originPos=pos;dragTime=idleTime=now();
 pending=braking=NO;speed=0;
 if(state==Running||state==Stopping)[self change:Idle];
}
-(void)moveTo:(NSPoint)m {
 if(!pressed||together)return;
 double dx=m.x-pressPoint.x,dy=m.y-pressPoint.y;
 if(state!=Held&&hypot(dx,dy)<4)return;
 if(state!=Held){preview=NO;[self change:Held];}
 double time=now(),dt=MAX(.008,time-dragTime);
 double velocity=(m.x-lastDrag.x)/dt;
 drift=.78*drift-.22*dir*tanh(velocity/520.);
 lastDrag=m;dragTime=time;
 NSScreen *screen=win.screen?:NSScreen.mainScreen;
 for(NSScreen *s in NSScreen.screens)if(NSPointInRect(m,s.frame))screen=s;
 NSRect f=screen.visibleFrame;
 pos=NSMakePoint(limit(originPos.x+dx,NSMinX(f)+63,NSMaxX(f)-63),
                 limit(originPos.y+dy,NSMinY(f)+87,NSMaxY(f)-68));
 [win setFrameOrigin:NSMakePoint(round(pos.x)-63,round(pos.y)-87)];
}
-(void)releaseAt:(NSPoint)m {
 if(!pressed)return;
 [self moveTo:m];pressed=NO;hoverUntil=0;drift=0;idleTime=now();
 if(state==Held){[self change:LandingPose];return;}
 if(state==Asleep||state==Settling){preview=NO;[self change:Waking];return;}
 if(tap==Peek)return;
 preview=NO;[self change:tap==Rub?Petting:Flicking];
}
-(void)showDaily:(Daily)kind elapsed:(double)t side:(double)s {
 int key=-2-((kind*1000+((int)(t*30)%1000))*31+15+(int)round(s*14))*2-(dir<0);
 if(key==lastKey&&view.image==tracked)return;
 NSBitmapImageRep *rep=dailyFrame(kind,t,s,dir<0);rep.size=NSMakeSize(112,120);
 tracked=[[NSImage alloc]initWithSize:rep.size];[tracked addRepresentation:rep];
 lastKey=key;view.image=tracked;
}
