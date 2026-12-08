# JKPS-Mod

JKPS-Mod 是一个用于显示按键状态、每秒按键数（KPS）、总按键数以及当前每分钟节拍数（BPM）的程序，主要面向 osu!、Etterna、Stepmania 等节奏类游戏。

本分支在原版基础上完成了**界面汉化**，并内置中文字体与图标，提供**完全静态链接的单文件可执行程序**，无需安装运行库或额外资源。

# 来源

JKPS-Mod 是 [Tonetfal/JKPS](https://github.com/Tonetfal/JKPS) 的衍生版本，原项目采用 MIT License，版权归原作者 Tonetfal 所有（完整许可见下方「许可证」）。

本仓库与上游的差异：界面汉化、内嵌 Noto Sans SC 中文字体与图标、改为完全静态链接的单文件构建，以及若干保存与稳定性修复。

上游仓库：<https://github.com/Tonetfal/JKPS>

# 下载

前往 [Releases](https://github.com/a13025/JKPS-Mod/releases) 下载最新的可执行文件，双击即可运行。

当前发布的 `JKPS.exe` 由当前源码构建，窗口标题为 `JKPS-Mod`；直接 `cmake --build` 的产物名为 `JKPS-Mod.exe`。

首次运行会在 exe 同目录生成配置文件 `JKPS.cfg`，所有外观与按键设置都保存在其中。

# 预览

程序运行时的效果如下：

![](Wiki/Previews/white-orange-2-preview.gif)

# 使用方法

添加键盘按键请按 **Ctrl** + **=**（即主键盘的 `+`），添加鼠标按键请按 **Ctrl** + **>**，删除按键请按 **Ctrl** + **-**。

要重新绑定按键，请用鼠标右键点击对应按钮，然后按下键盘或鼠标上想要的按键。如果想修改按键显示的文字，请在第二个文本框中输入。

这些操作的效果如下：

![](Wiki/Previews/modifications-preview.gif)

要修改程序外观，请按 **Ctrl** + **A** 打开菜单。如果想更换贴图或字体，需要把文件放在程序所在的同一目录下，然后在对应的文本框中填写**完整的资源文件名（包含扩展名）**，再按回车键或点击 Refresh 按钮。

# 快捷键

用**鼠标右键**点击按钮即可编辑该按钮

**Ctrl** + **= / -** - 添加 / 删除键盘按键（小键盘 `+` / `-` 同样可用，需按住 Alt）

**Ctrl** + **>** - 添加鼠标按键

**Ctrl** + **<** - 删除鼠标按键

**Ctrl** + **W** - 关闭程序

**Ctrl** + **X** - 重置所有统计数据

**Ctrl** + **A** - 打开菜单

**Ctrl** + **K** - 打开额外的 KPS 窗口

**Ctrl** + **G** - 打开 KPS 曲线图

**Alt**（按住）- 显示按钮的反向数值

## 菜单快捷键

**上方向键**（选中某个数值时）- 将数值加 1

**下方向键**（选中某个数值时）- 将数值减 1

**Tab** - 将光标切换到下一个数值（如果有）

**Shift + Tab** - 将光标切换到上一个数值（如果有）

**Ctrl + Tab** - 向前切换标签页

**Ctrl + Shift + Tab** - 向后切换标签页

# 按键可视化

![](Wiki/Previews/key-press-visualization-preview.gif)

# 注意事项

- 在 OBS 中请以「游戏」方式捕获该程序，而不要以「窗口」方式捕获。
- 如需配合绿幕使用，请在菜单 **「主窗口」->「背景贴图文件路径」** 中填写 **"GreenscreenBG.png"**（该贴图需自行准备并放在 exe 同目录）。
- 如果程序只在 OBS 中卡顿，请关闭它的菜单。
- 发布版为 Windows 10/11 64 位单文件，界面中文由内嵌字体提供；如需显示界面以外的生僻汉字，可自行在配置中更换字体路径。

# 从源码构建

Windows（MSYS2 UCRT64 + 静态 SFML）：

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_PREFIX_PATH=/path/to/static/sfml
cmake --build build
```

项目需要 SFML 2.5 及以上（system、window、graphics 三个模块）。Linux 用户需先安装 [SFML](https://www.sfml-dev.org/)，例如 `sudo apt install libsfml-dev`。

也可以直接用发布脚本（在仓库根目录执行，脚本位于 `Headers/`）：

```powershell
./Headers/build_release.ps1 -SfmlDir C:/path/to/static/sfml   # 编译 + 复制 + UPX + 门禁
./Headers/build_release.ps1 -Dev                              # 只编译，快速迭代
```

# [主题](Wiki/Themes.md)

![](Wiki/Previews/7k-4k-mania-white-orange-2-preview.gif)

![](Wiki/Previews/adofai-white-orange-2-preview.gif)

![](Wiki/Previews/red-violet-preview.gif)

![](Wiki/Previews/dark-minimalistic-2-nano-preview.gif)

![](Wiki/Previews/dark-minimalistic-1-nano-preview.gif)

![](Wiki/Previews/modern-purple-preview.gif)

![](Wiki/Previews/dark-violet-preview.gif)

![](Wiki/Previews/dark-classic-preview.gif)

# 链接

[下载](https://github.com/a13025/JKPS-Mod/releases/)

[主题](Wiki/Themes.md)

[上游项目](https://github.com/Tonetfal/JKPS)

# 许可证

MIT License

Copyright (c) 2021 Tonetfal

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

界面字体为 Noto Sans SC 的子集，依据 SIL Open Font License 1.1 使用，许可证见 [Resources/OFL-NotoSansSC.txt](Resources/OFL-NotoSansSC.txt)。
