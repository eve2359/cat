# EvE 桌面小猫

EvE 是一只独立运行的 macOS 像素桌宠。支持 Apple 芯片和 Intel Mac，构建目标为 macOS 12 或更高版本。

## 使用

下载 [EvE-Mac.zip](./EvE-Mac.zip)，解压后打开 EvE.app。当前版本采用本地临时签名，未经 Apple 公证。

- 启动时小猫会坐在原地，眼睛和脑袋跟着鼠标转动。
- 鼠标移到小猫身上，点击脚下的 ▶ 开启点击移动。点击桌面上的目标位置，小猫就会跑过去。点击 ⏸ 暂停。
- 点击爪印按钮，试播挥爪、蹦跳、扭头、舔爪、入睡和伸懒腰。
- 默认 3 分钟没有附近的鼠标活动后入睡。将鼠标移回附近可以唤醒它。
- 从菜单栏的 🐾 可以切换蛋糕款式、调整入睡时间或退出。

## V5 双猫生日派对

点击小猫脚下的 🎂，金渐层会从天而降。EvE 按下礼炮按钮后，云朵会在两只猫上方排成半圆形的 HAPPY BIRTHDAY。用鼠标轻扫字母，云朵会散开，移开后重新聚拢。再次点击 🎂 收起场景。

![双猫生日动画和鼠标交互演示](./party.gif)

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
