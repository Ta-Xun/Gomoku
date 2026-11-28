#include "gobank_ui.h"
#include <graphics.h>
#include <conio.h>

// 界面 UI 常量
const int L_W = 50;
const int bianju = 50;
const int bianjie = bianju + (Size - 1) * L_W;
const int R = 20;

// n 和 m 主要是用来控制悔棋和回合数的，只在 UI 里用，所以放在这里即可
static int n = 0, m = 0;

// 判断并弹窗提示胜负
int shenfu(int x, int y)
{
    if (panduan(a, x, y) == 'V')
    {
        HWND hwnd = GetHWnd();
        if (ALL % 2 != 0) MessageBox(hwnd, _T("黑棋胜！"), _T("游戏结束"), MB_OK);
        else MessageBox(hwnd, _T("白棋胜！"), _T("游戏结束"), MB_OK);
        return 1;
    }
    return 0;
}

// 绘制棋盘地图
void map()
{
    cleardevice();
    setlinecolor(BLACK);
    for (int i = bianju; i <= bianjie; i += L_W)
    {
        line(bianju, i, bianjie, i);
        line(i, bianju, i, bianjie);
    }
    setfillcolor(LIGHTGRAY);
    fillrectangle(bianjie + 20, bianjie - 20, bianjie + 120, bianjie - 80);
    settextcolor(BLACK);
    settextstyle(40, 0, _T("华文行楷"));
    setbkmode(TRANSPARENT);
    outtextxy(bianjie + 20, 80, _T("Esc:一键退出"));
    outtextxy(bianjie + 35, bianjie - 68, _T("悔棋"));
}

// 绘制棋子
void huaqi(char a[Size][Size])
{
    BeginBatchDraw();
    map();
    for (int x = 0; x < Size; x++)
    {
        for (int y = 0; y < Size; y++)
        {
            if (a[x][y] != 0)
            {
                if (a[x][y] == Black)   setfillcolor(BLACK);
                else   setfillcolor(WHITE);
                int drawX = L_W * y + bianju;
                int drawY = L_W * x + bianju;
                fillcircle(drawX, drawY, R);
            }
        }
    }
    EndBatchDraw();
}

void xuanxiang1()
{
    cleardevice();
    setlinecolor(BLACK);
    setfillcolor(LIGHTGRAY);
    fillrectangle(350, 300, 650, 380);
    fillrectangle(350, 450, 650, 530);
    settextcolor(BLACK);
    settextstyle(40, 0, _T("华文行楷"));
    setbkmode(TRANSPARENT);
}

int xuanxiang2()
{
    ExMessage msg;
    while (true)
    {
        if (peekmessage(&msg, EM_MOUSE))
        {
            if (msg.message == WM_LBUTTONDOWN)
            {
                int mx = msg.x;
                int my = msg.y;
                if (mx >= 350 && mx <= 650 && my >= 300 && my <= 380)   return 1;
                if (mx >= 350 && mx <= 650 && my >= 450 && my <= 530)   return 2;
            }
        }
        Sleep(10);
    }
}

int Player_And_Player()
{
    int all_X[255] = { {0} };
    int all_Y[255] = { {0} };
    ExMessage msg;
    map();
    char b = 0;
    while (true)
    {
        if (peekmessage(&msg, EM_MOUSE | EM_KEY))
        {
            if (msg.message == WM_LBUTTONDOWN)
            {
                if (msg.x >= bianjie + 20 && msg.x <= bianjie + 120 && msg.y >= bianjie - 80 && msg.y <= bianjie - 20 && ALL > 2)
                {
                    a[all_X[ALL - 1]][all_Y[ALL - 1]] = 0;
                    a[all_X[ALL - 2]][all_Y[ALL - 2]] = 0;
                    ALL -= 2;
                    n -= 1;
                    m -= 1;
                    huaqi(a);
                }
                else
                {
                    int y = (msg.x - bianju + L_W / 2) / L_W;
                    int x = (msg.y - bianju + L_W / 2) / L_W;
                    if (x >= 0 && x < Size && y >= 0 && y < Size)
                    {
                        if (text(a, x, y) == 0)
                        {
                            if (ALL % 2 == 0)
                            {
                                all_X[ALL] = x;
                                all_Y[ALL] = y;
                                a[x][y] = Black;
                                n++;
                                ALL++;
                                huaqi(a);
                                if (shenfu(x, y) == 1) break;
                            }
                            else
                            {
                                all_X[ALL] = x;
                                all_Y[ALL] = y;
                                a[x][y] = White;
                                m++;
                                ALL++;
                                huaqi(a);
                                if (shenfu(x, y) == 1) break;
                            }
                            if (ALL == Size * Size)
                            {
                                HWND hwnd = GetHWnd();
                                MessageBox(hwnd, _T("平局！"), _T("游戏结束"), MB_OK);
                                break;
                            }
                        }
                    }
                }
            }
            if (msg.message == WM_KEYDOWN && msg.vkcode == VK_ESCAPE)   break;
        }
        Sleep(10);
    }
    return zailai();
}

int Player_And_AI()
{
    int all_X[255] = { {0} };
    int all_Y[255] = { {0} };
    ExMessage msg;
    map();
    char b = 0;
    int aiX, aiY;
    while (true)
    {
        if (n == m)
        {
            if (peekmessage(&msg, EM_MOUSE | EM_KEY))
            {
                if (msg.message == WM_LBUTTONDOWN)
                {
                    if (msg.x >= bianjie + 20 && msg.x <= bianjie + 120 && msg.y >= bianjie - 80 && msg.y <= bianjie - 20 && ALL > 2)
                    {
                        a[all_X[ALL - 1]][all_Y[ALL - 1]] = 0;
                        a[all_X[ALL - 2]][all_Y[ALL - 2]] = 0;
                        ALL -= 2;
                        n -= 1;
                        m -= 1;
                        huaqi(a);
                    }
                    else
                    {
                        int y = (msg.x - bianju + L_W / 2) / L_W;
                        int x = (msg.y - bianju + L_W / 2) / L_W;
                    if (x >= 0 && x < Size && y >= 0 && y < Size)
                        {
                            if (text(a, x, y) == 0)
                            {
                                all_X[ALL] = x;
                                all_Y[ALL] = y;
                                if (ALL % 2 == 0) a[x][y] = Black;
                                else a[x][y] = White;
                                ALL++;
                                n++;
                                huaqi(a);
                                if (shenfu(x, y) == 1) break;
                            }
                        }
                    }
                }
                if (msg.message == WM_KEYDOWN && msg.vkcode == VK_ESCAPE)   break;
            }
            Sleep(0);
        }
        else
        {
            Sleep(250);
            aimove(a, aiX, aiY);
            all_X[ALL] = aiX;
            all_Y[ALL] = aiY;
            if (ALL % 2 == 0) a[aiX][aiY] = Black;
            else a[aiX][aiY] = White;
            ALL++;
            m++;
            huaqi(a);
            if (shenfu(aiX, aiY) == 1) break;
            if (ALL == Size * Size)
            {
                HWND hwnd = GetHWnd();
                MessageBox(hwnd, _T("平局！"), _T("游戏结束"), MB_OK);
                break;
            }
        }
    }
    return zailai();
}

int chushi()
{
    xuanxiang1();
    outtextxy(420, 320, _T("人人对战"));
    outtextxy(420, 470, _T("人机对战"));
    int mode = xuanxiang2();
    if (mode == 1)
    {
        return Player_And_Player();
    }
    else if (mode == 2)
    {
        xuanxiang1();
        outtextxy(460, 320, _T("黑方"));
        outtextxy(460, 470, _T("白方"));
        int Mode = xuanxiang2();
        if (Mode == 2)
        {
            m = m - 1;
        }
        return Player_And_AI();
    }
    return 0;
}

int zailai()
{
    xuanxiang1();
    outtextxy(420, 320, _T("再来一局"));
    outtextxy(420, 470, _T("下线不来"));
    int mode = xuanxiang2();
    if (mode == 2)  return 0;
    else if (mode == 1)
    {
        cleardevice();
        for (int i = 0; i < Size; i++)
        {
            for (int f = 0; f < Size; f++)
            {
                a[i][f] = 0;
            }
        }
        n = m = 0;
        ALL = 0;
        return 1;
    }
    return 0;
}