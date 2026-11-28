#define _CRT_SECURE_NO_WARNINGS 1
#pragma warning(disable:6031)

#include <graphics.h>
#include "gobank_ui.h" // 只要引入 UI 的头文件，它会自动带入 logic 的头文件

#pragma comment(linker, "/subsystem:windows /entry:mainCRTStartup")

// 之前的 extern 只是在别的房间喊它们的名字，这里才是它们的老巢。
char a[Size][Size] = { {0} };
int ALL = 0;

int main()
{
    // 1. 初始化窗口
    initgraph(1000, 800);
    setbkcolor(BROWN);

    // 2. 启动游戏主循环（调用 ui 里的 chushi 函数）
    while (chushi() == 1)
    {
        // 游戏运行中...
    }

    // 3. 关闭窗口
    closegraph();
    return 0;
}