// Prefer the system login item. Older systems and unrecognized local builds
// can opt into a per-user login job. Never install both or bypass denied consent.
static NSURL *loginFile(void){
 NSURL *library=[NSFileManager.defaultManager URLsForDirectory:NSLibraryDirectory inDomains:NSUserDomainMask].firstObject;
 return [library URLByAppendingPathComponent:@"LaunchAgents/local.eve.cursorcat.login.plist"];
}
static BOOL saveLoginJob(NSURL *file,BOOL enable,NSError **error){
 NSFileManager *fm=NSFileManager.defaultManager;
 NSString *label=@"local.eve.cursorcat.login";
 if([fm fileExistsAtPath:file.path]){
  NSDictionary *existing=[NSDictionary dictionaryWithContentsOfURL:file error:error];
  if(!existing)return NO;
  if(![existing[@"Label"] isEqual:label]){
   if(error)*error=[NSError errorWithDomain:NSCocoaErrorDomain code:NSFileWriteFileExistsError userInfo:@{NSFilePathErrorKey:file.path}];
   return NO;
  }
  if(!enable)return [fm removeItemAtURL:file error:error];
 }
 if(!enable)return YES;
 if(![fm createDirectoryAtURL:file.URLByDeletingLastPathComponent withIntermediateDirectories:YES attributes:nil error:error])return NO;
 NSDictionary *job=@{@"Label":label,@"ProgramArguments":@[@"/usr/bin/open",NSBundle.mainBundle.bundlePath],
  @"RunAtLoad":@YES,@"LimitLoadToSessionType":@"Aqua"};
 return [job writeToURL:file error:error];
}
-(BOOL)useLoginFile {
 if([NSFileManager.defaultManager fileExistsAtPath:loginFile().path])return YES;
 if(@available(macOS 13.0,*))return SMAppService.mainAppService.status==SMAppServiceStatusNotFound;
 return YES;
}
-(void)menuNeedsUpdate:(NSMenu *)menu {
 if(menu!=status.menu)return;
 loginItem.title=@"登录时启动 EvE";
 if([self useLoginFile]){
  loginItem.state=[NSFileManager.defaultManager fileExistsAtPath:loginFile().path];
 }else if(@available(macOS 13.0,*)){
  SMAppServiceStatus st=SMAppService.mainAppService.status;
  BOOL awaiting=st==SMAppServiceStatusRequiresApproval;
  if(awaiting)loginItem.title=@"登录时启动 EvE（需系统批准）";
  loginItem.state=awaiting?NSControlStateValueMixed:st==SMAppServiceStatusEnabled;
 }
}
-(void)toggleLogin:(id)sender {
 NSError *error=nil;
 if([self useLoginFile]){
  NSURL *file=loginFile();
  BOOL enable=![NSFileManager.defaultManager fileExistsAtPath:file.path];
  if(enable){
   NSAlert *dialog=[NSAlert new];dialog.messageText=@"登录时自动打开 EvE？";
   dialog.informativeText=@"当前版本将为你的账户添加 EvE 登录启动项。关闭此开关即可移除。";
   [dialog addButtonWithTitle:@"开启"];[dialog addButtonWithTitle:@"取消"];
   if(dialog.runModal!=NSAlertFirstButtonReturn)return;
  }
  if(!saveLoginJob(file,enable,&error)&&error)[[NSAlert alertWithError:error] runModal];
 }else if(@available(macOS 13.0,*)){
  SMAppService *service=SMAppService.mainAppService;
  BOOL pendingApproval=service.status==SMAppServiceStatusRequiresApproval;
  if(pendingApproval){
   NSAlert *alert=[NSAlert new];alert.messageText=@"EvE 正在等待登录项批准";
   [alert addButtonWithTitle:@"打开系统设置"];[alert addButtonWithTitle:@"取消自启动"];[alert addButtonWithTitle:@"返回"];
   NSInteger answer=alert.runModal;
   if(answer==NSAlertFirstButtonReturn){[SMAppService openSystemSettingsLoginItems];return;}
   if(answer!=NSAlertSecondButtonReturn)return;
  }
  BOOL remove=pendingApproval||service.status==SMAppServiceStatusEnabled;
  BOOL ok=remove?[service unregisterAndReturnError:&error]:[service registerAndReturnError:&error];
  if(!ok&&error)[[NSAlert alertWithError:error] runModal];
  else if(!remove&&service.status==SMAppServiceStatusRequiresApproval)[SMAppService openSystemSettingsLoginItems];
 }
 [self menuNeedsUpdate:status.menu];
}
