#pragma once
#include "gobank_logic.h" // 引入逻辑头文件，因为UI需要用到 Size, Black, White 等宏定义

// 界面 UI 函数的声明
void map();
void huaqi(char a[Size][Size]);
int shenfu(int x, int y);
void xuanxiang1();
int xuanxiang2();
int Player_And_Player();
int Player_And_AI();
int chushi();
int zailai();