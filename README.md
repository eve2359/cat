# EvE 桌面小猫

一只住在 Mac 桌面上的像素猫，支持 macOS 12 及以上版本的 Apple 芯片和 Intel Mac。

[下载 EvE-Mac.zip · V12.6](https://github.com/eve2359/cat/raw/refs/tags/v12.6/EvE-Mac.zip)

如果下载链接显示 404，请登录有仓库访问权限的 GitHub 账号，再到 [V12.6 文件页](https://github.com/eve2359/cat/blob/v12.6/EvE-Mac.zip) 点击 **Download raw file**。

## 怎么打开和退出

- **更新旧版**　先从菜单栏 🐾 退出 EvE，再将新解压的 `EvE.app` 拖入「应用程序」并选择「替换」，最后从「应用程序」重新打开。

- **第一次打开**　双击下载的 ZIP 解压，把 `EvE.app` 拖到访达的「应用程序」文件夹，再双击它，看到小猫和菜单栏的 🐾 就启动成功了。
- **以后打开**　在「应用程序」里双击 EvE，或按 `⌘ 空格` 搜索 EvE 后按回车，无需再次解压。
- **自动启动**　点击屏幕顶部的 🐾，勾选「登录时启动 EvE」，取消勾选即可关闭。
- **退出**　鼠标移到猫身上，点击脚下最右侧的 **×**，也可以从菜单栏 🐾 选择「退出独立版 EvE」。

### 如果看到 “EvE” Not Opened

V12.6 使用本地临时签名，未经 Apple 公证。若提示 Apple 无法验证 EvE 是否含有恶意软件，请先点 **Done（完成）**。只有确认下载来源可信、文件未被修改，且愿意承担风险时，才按以下步骤为 EvE 单独放行。

1. 尝试打开后的一小时内，进入 **系统设置 → 隐私与安全性**（System Settings → Privacy & Security）。
2. 在「安全性」下找到 EvE，点击 **仍要打开（Open Anyway）**。如果没看到这个按钮，先重新双击一次 EvE，再回到设置查看。

   <img src="./docs/eve-open-anyway.png" width="499" alt="macOS 隐私与安全性设置中，红色箭头指向 EvE 旁的 Open Anyway 按钮">

3. 如果弹出 **Open “EvE”?**，请先看清按钮文字。确认来源可信且文件未被修改后，点击中间的 **Open Anyway（仍要打开）**，按系统提示确认身份。

   - 顶部蓝色的 **Move to Trash（移到废纸篓）** 会把 EvE 移到废纸篓。
   - 如果不确定文件来源，点底部的 **Done（完成）** 关闭弹窗，保留应用但暂不打开。

   <img src="./docs/eve-confirm-open.png" width="340" alt="打开 EvE 的确认窗口，中间是 Open Anyway，上方是 Move to Trash，下方是 Done">

4. 成功打开后，以后可直接双击同一份 EvE。

若系统提示应用「将损坏你的电脑」或「已损坏」，请停止打开。详见 [Apple 的安全说明](https://support.apple.com/zh-cn/102445) 和 [首次打开指南](https://support.apple.com/zh-cn/guide/mac-help/mh40616/mac)。

<details>
<summary>核对 V12.6 下载包</summary>

如果 ZIP 保存在「下载」文件夹，可在终端运行以下命令，将结果与下方的 SHA-256 比对。校验值一致仅说明文件与本次发布的 ZIP 一致。

```sh
shasum -a 256 ~/Downloads/EvE-Mac.zip
```

`2095c99bd07d402d65eec3ad53badf628a77021ae245749dd390e3a50ad1ffd5`

</details>

## 和小猫玩

| 动作 | 怎么玩 |
| --- | --- |
| 看鼠标 | 移动鼠标，小猫会转头看向指针。 |
| 摸头 | 鼠标移到猫身上会变成白色小手，轻点脑袋，小猫就会眯眼蹭蹭。 |
| 甩尾 | 轻点尾巴，小猫会不耐烦地甩两下。 |
| 拎起 | 按住猫身时小手会握紧，拖动时小猫会垂下四肢，跟着力度轻轻晃动。 |
| 落地 | 松开鼠标，小猫会在新位置轻轻弹一下。 |
| 跑动 | 点击脚下的 ▶，再点击桌面上的目的地，小猫就会跑过去。 |
| 暂停 | 点击脚下的 ⏸，小猫就会停止跟随桌面点击。 |
| 偷看 | 一段时间没理它，小猫会偷偷瞄你一眼。 |
| 入睡 | 默认安静 3 分钟后小猫会趴下睡觉，可在菜单栏 🐾 的「多久后入睡」里调整时间。 |
| 唤醒 | 把鼠标移回小猫附近，它就会醒来。 |

## 动作菜单

鼠标移到猫身上，点击脚下的爪印，选择一个动作。

- **挥挥爪**　小猫抬起前爪跟你打招呼。
- **蹦一下**　小猫原地跳起来再落下。
- **傲娇扭头**　小猫把脸扭向一旁。
- **舔爪爪**　小猫抬起前爪舔一舔。
- **蹭蹭入睡**　小猫蹭一蹭，趴下来打个盹。
- **伸懒腰**　小猫撑开前爪伸展身体，再依次收爪、睁眼坐好。

## 生日派对

- **开场**　点击脚下的 🎂，金渐层会从天而降，EvE 会放礼炮庆生。
- **换蛋糕**　在菜单栏 🐾 的「生日蛋糕」里选择喜欢的款式。
- **拨云朵**　用指针轻扫空中的 HAPPY BIRTHDAY，云朵会散开，移开后又聚拢。
- **收起派对**　再点一次 🎂 就能回到日常模式。

![生日派对](./party.gif)

<details>
<summary>动作预览</summary>

![拎起动作](./daily.gif)

![入睡](./sleep.gif)

![起床和伸懒腰](./docs/wake.gif)

![悬停和按住时的指针](./docs/grab.png)

</details>

<details>
<summary>开发与构建</summary>

## 从源码构建

在安装了 Xcode 命令行工具的 Mac 上，从仓库根目录运行以下命令。

```sh
sh build.sh
open build/EvE.app
```

构建结果写入 build 目录，不会覆盖仓库中的 ZIP。打包前可先退出当前运行的 EvE，测试新版本后再运行以下命令。

```sh
ditto -c -k --keepParent build/EvE.app build/EvE-Mac.zip
```

## 验证与预览

在仓库根目录运行以下命令，检查受惊复位、鼠标局部驱散和云朵回聚。

```sh
clang -O2 -fobjc-arc -framework Cocoa verify.m -o verify
./verify
```

安装 FFmpeg 后，执行 `sh render.sh` 可重新生成 `party.gif` 和关键帧预览 `check.png`。GIF 中的鼠标为模拟指针。

运行 `sh test.sh` 可在 Mac 图形会话中验证点击、拖放、入睡和生日互动。登录配置测试只读系统状态，在临时目录中测试文件的添加和移除。构建后可用 `sh daily-preview.sh` 生成日常动作预览。

## 修改动作和素材

| 文件 | 用途 |
| --- | --- |
| [EvE.png](./EvE.png) | 原始透明像素精灵图，8 列 × 11 行，每格 192 × 208 像素 |
| Golden.png | 金渐层素材 |
| party.h、styles.h | 生日场景、礼炮和三款蛋糕 |
| wish.h、reactions.h | 云朵字、鼠标交互、闪光和表情 |
| cat.m | 窗口、悬停按钮、追逐速度和动作切换 |
| sprites.h | 读取精灵图，组合坐下、睡觉和伸展动作 |
| gaze.h、lookat.h | 眼神和头部跟随 |
| times.h | 收步、入睡和醒来的帧序列，每帧时长以毫秒计 |
| Info.plist、build.sh | 应用配置与构建脚本 |

部分动作由程序组合生成。替换精灵图时请保留网格尺寸和布局，改动眼睛位置后还需同步调整 gaze.h 中的坐标。

</details>
