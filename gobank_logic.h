#pragma once

// 1. 宏定义
const int Size = 15;
const char Black = 5;
const char White = 7;
// 权值数组（索引增加以覆盖最低权值 10）
const int quanzhi[6] = { 0, 10, 100, 1000, 10000, 100000 };

// 2. 声明跨文件使用的全局变量
// 加了 extern 代表“借用”，告诉编译器这些变量在别的 cpp 文件里有定义;
extern char a[Size][Size];
extern int ALL;

// 3. 逻辑函数的声明
char panduan(char a[Size][Size], int x, int y);
int Score(char a[Size][Size], int x, int y, char role);
void aimove(char a[Size][Size], int& bestX, int& bestY);
int text(char a[Size][Size], int x, int y);
