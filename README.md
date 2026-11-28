# 五子棋

这是我学习 C++ 时写的一个新手练习项目，用 EasyX 绘制棋盘和界面。代码保留了当时的写法，主要用来练习鼠标事件、棋局判断和简单的电脑落子。

## 功能

- 双人对战，两名玩家在同一台电脑上轮流落子。
- 人机对战，可以选择黑棋或白棋。电脑按棋形评分选择落点。
- 支持悔棋、胜负和平局提示，以及结束后再开一局。

## 依赖

- Windows 10 或 11。
- Visual Studio 2022，安装「使用 C++ 的桌面开发」工作负载，包含 MSVC v143 和 Windows SDK。
- EasyX 图形库。先安装 Visual Studio，再安装 EasyX 并选择对应的 VS2022 实例。[EasyX 官网](https://easyx.cn/)

## 使用说明

1. 克隆仓库，或在 GitHub 下载 ZIP 并解压。
2. 用 Visual Studio 2022 打开根目录的 `fristProject1.sln`。
3. 选择 `Release | x64`，按 `F5` 编译并启动。
4. 在菜单中选择对战模式。用鼠标左键点击棋盘交叉点落子，点「悔棋」撤回落子，按 `Esc` 结束当前对局。

## 游戏截图

<p align="center">
  <img src="image/image1.png" width="32%" alt="对战模式选择" />
  <img src="image/image2.png" width="32%" alt="游戏界面" />
  <img src="image/image3.png" width="32%" alt="游戏窗口" />
</p>
