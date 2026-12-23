# ncmppGui

一个用C++编写的极速ncm转换工具。

从v1.2开始支持多线程解密。

多线程命令行版本见[Majjcom/ncmpp](https://github.com/Majjcom/ncmpp)。

## 使用方法

- 下载[Release](https://github.com/Mech-Who/ncmppGui/releases/latest)中的软件包
- 使用压缩软件解压
- 运行目录中的`ncmppGui.exe`（若提示缺少运行库，请安装微软 VC++ x64 运行库 `vc_redist.x64.exe`）
- 选择输出路径
- 拖入`ncm`文件或点击导入目录
- 点击转换即可

## Fork 优化与更新说明

本仓库基于 [Majjcom/ncmppGui](https://github.com/Majjcom/ncmppGui) Fork，并在界面导入、列表处理与空闲性能方面做了以下修复与优化：

- **批量导入与防重复**：导入目录与拖拽文件统一走批量插入流程，插入期间暂缓重绘与排序，完成后一次性恢复，提升大量 `.ncm` 文件导入时的界面响应速度；同时基于规范化路径（`QDir::cleanPath`）自动去重（保留路径精确大小写语义）。
- **扩展名大小写兼容**：目录导入与拖拽导入统一忽略 `.ncm` 扩展名大小写（如 `.NCM`），并过滤非文件项。
- **空闲进度条性能优化**：修复 `QtMaterialProgress` 在确定进度模式、隐藏或禁用状态下仍持续运行无限循环动画并触发重绘的问题，减少空闲时的无谓 CPU/重绘开销。
- **边界与样式细节修复**：优化输出目录校验（仅在样式变化时更新样式表），并在进度更新回调中增加 `total <= 0` 防护。

## 注意

本工具解密的歌曲文件可能会吞掉音乐的封面等元数据，可以使用工具`musictag`来补全音乐元数据。

`musictag`作者博客：[https://www.cnblogs.com/vinlxc/p/11347744.html](https://www.cnblogs.com/vinlxc/p/11347744.html)

开源docker网页版：[https://github.com/xhongc/music-tag-web](https://github.com/xhongc/music-tag-web)

## ✨✨Github访问慢的请看这里！！！✨✨

- 国内蓝奏云下载：

  - [Majjcom/ncmppGui](https://majjcom.lanzouy.com/b01x26kxg)

  - 密码：dr4s

## 😊😊现在，安卓设备也可以使用啦😃😃

下载Release中的APK包，安装使用。

使用方法与PC端基本一致。

**注意，部分较新的安卓系统可能出现无法找到文件的问题，需要在设置中打开“管理所有文件”权限。**

## 构建环境

Windows 11 23H2

GUI: Qt 5.15.14

kit: msvc2022_x64