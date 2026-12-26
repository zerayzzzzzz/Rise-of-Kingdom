# 构建与运行指南

本文说明如何从本仓库编译《王国崛起》。本仓库只有源码，没有游戏美术、音频、字体和关卡数据；编译出的 exe 需要和完整游戏包中的资源放在一起才能运行。

> 本次仓库整理已在 Visual Studio 2022 17.14 / MSVC 14.44、Release x64 与 Debug x64 下验证构建通过；Release 版本也已放入完整游戏包并启动到主菜单。

## 1. 环境要求

- Windows 10 或 Windows 11，x64
- Visual Studio 2022，安装 **“使用 C++ 的桌面开发”** 工作负载
- Windows 10/11 SDK
- 平台工具集 `v143`，C++17
- SDL2 2.32.4、SDL2_image 2.8.8、SDL2_mixer 2.8.1、SDL2_ttf 2.24.0
- UniConv 2.1.1

工程只保留 `Debug | x64` 和 `Release | x64` 两种配置。发布游戏请使用 `Release | x64`。

## 2. 准备 SDL2 与 UniConv

可以从官方发布页下载对应的 VC 开发包：

- SDL2 2.32.4：<https://github.com/libsdl-org/SDL/releases/tag/release-2.32.4>（下载 `SDL2-devel-2.32.4-VC.zip`）
- SDL2_image 2.8.8：<https://github.com/libsdl-org/SDL_image/releases/tag/release-2.8.8>（下载 `SDL2_image-devel-2.8.8-VC.zip`）
- SDL2_mixer 2.8.1：<https://github.com/libsdl-org/SDL_mixer/releases/tag/release-2.8.1>（下载 `SDL2_mixer-devel-2.8.1-VC.zip`）
- SDL2_ttf 2.24.0：<https://github.com/libsdl-org/SDL_ttf/releases/tag/release-2.24.0>（下载 `SDL2_ttf-devel-2.24.0-VC.zip`）
- UniConv 2.1.1：<https://github.com/hesphoros/UniConv>

工程默认按下面的目录结构查找依赖（`SDLDevRoot` 可以是任意目录，下面只是示例）：

```text
C:\dev\SDL开发包\
├─ SDL2-devel-2.32.4-VC\
│  └─ SDL2-2.32.4\
│     ├─ include\
│     └─ lib\x64\                 SDL2.lib、SDL2main.lib 等
├─ SDL2_image-2.8.8\
│  ├─ include\
│  └─ lib\x64\                    SDL2_image.lib
├─ SDL2_mixer-2.8.1\
│  ├─ include\
│  └─ lib\x64\                    SDL2_mixer.lib
├─ SDL2_ttf-2.24.0\
│  ├─ include\
│  └─ lib\x64\                    SDL2_ttf.lib
└─ UniConv-2.1.1\
   ├─ include\                    UniConv.h 等头文件
   └─ UniConv-build\
      └─ lib\
         ├─ Debug\                UniConv.lib
         └─ Release\              UniConv.lib
```

几个容易踩的细节：

- 版本号和解压后的目录名要匹配上面的结构；如果使用其他版本，需要同时修改工程里的路径。
- SDL2 的 VC 开发包解压后，工程期望 `SDL2-2.32.4\include\SDL.h` 位于 `SDL2-devel-2.32.4-VC` 之下。
- UniConv 需要按它的仓库说明编译出静态库，默认工程读取 `UniConv-build\lib\Debug` / `Release` 下的 `UniConv.lib`。
- 不需要 SDL2_net；当前源码没有使用它，旧工程里的 SDL2_net 配置已经移除。
- 不需要 EasyX；源码里没有实际使用 EasyX，旧工程里的 EasyX 配置也已经移除。

## 3. 配置 `SDLDevRoot`

在仓库根目录，把示例文件复制一份并改名为 `Directory.Build.props`：

```text
Directory.Build.props.example  →  Directory.Build.props
```

用记事本或 VS Code 打开 `Directory.Build.props`，把 `SDLDevRoot` 改成你的实际路径：

```xml
<Project>
  <PropertyGroup>
    <SDLDevRoot>C:\dev\SDL开发包</SDLDevRoot>
  </PropertyGroup>
</Project>
```

`Directory.Build.props` 已被 `.gitignore` 忽略，不需要、也不应该提交到 GitHub。

也可以不创建这个文件，而是设置名为 `SDL_DEV_ROOT` 的环境变量，然后重新打开 Visual Studio：

```powershell
setx SDL_DEV_ROOT "C:\dev\SDL开发包"
```

工程在缺少 `SDLDevRoot` 或找不到关键头文件时会在构建前直接报错，并给出提示。

## 4. 用 Visual Studio 构建

1. 双击仓库根目录的 `王国崛起.sln`。
2. 在工具栏选择 `Release` 和 `x64`。
3. 选择“生成 → 重新生成解决方案”。
4. 成功后，可执行文件位于：

```text
x64\Release\王国崛起.exe
```

Debug 配置同样可用，输出位于 `x64\Debug\王国崛起.exe`，但仅供开发调试。工程现有的强制类型转换、`size_t` 转 `int` 等警告是历史代码产生的，通常不影响生成；除非在专门处理这些问题，不建议为了消除警告而做全局改动。

## 5. 用命令行构建（可选）

在安装好 Visual Studio 2022 的机器上打开 PowerShell，进入仓库目录：

```powershell
# 找到 MSBuild
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$msbuild = & $vswhere -latest -requires Microsoft.Component.MSBuild -find 'MSBuild\**\Bin\MSBuild.exe'

# 构建 Release x64
& $msbuild .\王国崛起.sln /m /p:Configuration=Release /p:Platform=x64
```

如果 PowerShell 对路径中的中文或参数解析有问题，直接在 Visual Studio 图形界面构建即可。

## 6. 让编译出的 exe 能运行

`x64\Release\王国崛起.exe` 只是一个 exe，源码仓库里没有它需要的资源。下面两种方法任选一种：

### 方法 A：替换完整包里的 exe（推荐）

1. 从 itch.io 或 GitHub Releases 下载完整游戏包并解压。
2. 用刚编译出的 `x64\Release\王国崛起.exe` 覆盖完整包里的 `王国崛起.exe`。
3. 在完整包目录中双击 `王国崛起.exe`。

这样资源、DLL、关卡和字体都来自完整包，只有程序本身被替换。

### 方法 B：自己组装运行目录

把以下内容放到 exe 同级目录：

```text
SDL2.dll
SDL2_image.dll
SDL2_mixer.dll
SDL2_ttf.dll
GameBGM\
GamePhotoRes\
GameSound\
MenuPhotoRes\
TTFs\
gamefiles\
```

缺少资源时，游戏可能在启动阶段直接退出、黑屏或加载失败，而不会给出很完整的错误提示。运行目录中也不要随意移动 exe 到其他位置；游戏以 exe 所在目录为工作目录。

## 7. 常见问题

### `SDLDevRoot is not set`

没有创建 `Directory.Build.props`，或者没有设置 `SDL_DEV_ROOT`。按第 3 节配置，然后重新打开工程或重新运行 MSBuild。

### 找不到 `SDL.h`、`SDL_image.h`、`SDL_ttf.h`

`SDLDevRoot` 不正确，或者目录结构与第 2 节不一致。检查 `SDLDevRoot\SDL2-devel-2.32.4-VC\SDL2-2.32.4\include\SDL.h` 是否存在。

### 找不到 `UniConv.h` 或链接时找不到 `UniConv.lib`

确认 UniConv 的头文件位于 `SDLDevRoot\UniConv-2.1.1\include`，并且 `UniConv-build\lib\Debug` / `Release` 中确实生成了库文件。

### 编译时出现大量 C4244 / C4267 / C4305 警告

这是现有代码的类型转换警告，通常不会阻止构建。除非你正在专门修复这些问题，否则可以先忽略。

### 游戏启动后立刻退出或没有窗口

优先检查 exe 同级目录是否有完整的资源目录、四个 SDL2 DLL 和 `gamefiles`。另外确认运行的是完整包目录中的 exe，而不是只复制了 `x64\Release` 下的 exe。

### 提示“已经开启了一个游戏窗口”

如果确认没有其他游戏进程，可以删除：

```text
gamefiles\gamesettings\settings.sav
```

该文件同时保存设置和多开锁。删除前可以先备份；游戏下次启动会重新生成它。

### 中文乱码或编译报编码错误

源码历史编码不统一：大部分 `.cpp` / `.h` 为 GBK/ANSI，部分文件为带 BOM 的 UTF-8，`王国崛起.rc` 为 UTF-16LE。建议在中文 Windows 上使用 Visual Studio 2022 构建，不要批量转换源码编码。若必须在非中文系统上构建，请先在单独分支中处理代码页/字符串字面量并完整测试。

## 8. 打包发行版时的注意事项

- 不要把 `x64\Release\王国崛起.pdb`、`.lib`、`.exp` 放进发行包。
- 不要把 `x64\Debug` 或 `.vs`、`临时文件`、`游戏资源.zip` 放进发行包。
- 完整包需要保留 exe 所需资源目录和 DLL；`GameBGM`、`GamePhotoRes`、`GameSound`、`MenuPhotoRes`、`TTFs`、`gamefiles` 都不能少。
- 如果从玩家自己的目录打包，请先确认 `gamefiles` 中是否包含个人存档/记录。发布一个“全新开始”的版本时，应使用干净的初始 `gamefiles`。
- 发行包中的图片、音频和字体不适用源码的 MIT License，说明见 [THIRD_PARTY.md](../THIRD_PARTY.md)。
