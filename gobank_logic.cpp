#include "gobank_logic.h"

// 判断输赢
char panduan(char a[Size][Size], int x, int y)
{
    int dx[4] = { -1,-1,0,1 };
    int dy[4] = { 0,1,1,1 };
    for (int i = 0; i < 4; i++)
    {
        int w = 1;
        for (int j = 1; j <= 4; j++)
        {
            if (x + j * dx[i] >= 0 && x + j * dx[i] < Size && y + j * dy[i] >= 0 && y + j * dy[i] < Size && a[x][y] == a[x + j * dx[i]][y + j * dy[i]])    w++;
            else break;
        }
        for (int j = 1; j <= 4; j++)
        {
            if (x - j * dx[i] >= 0 && x - j * dx[i] < Size && y - j * dy[i] >= 0 && y - j * dy[i] < Size && a[x][y] == a[x - j * dx[i]][y - j * dy[i]])    w++;
            else break;
        }
        if (w >= 5) return 'V';
    }
    return 'C';
}

// 检查落子是否合法
int text(char a[Size][Size], int x, int y)
{
    int i = 1;
    if ((x < 0 || x >(Size - 1) || y < 0 || y >(Size - 1)) || a[x][y] != 0)
    {
        return i;
    }
    else return 0;
}

// AI 算分函数
int Score(char a[Size][Size], int x, int y, char role)
{
    int dx[4] = { 1,0,1,1 };
    int dy[4] = { 0,1,1,-1 };
    int score = 0;
    for (int si = 0; si < 4; si++)
    {
        int lian = 1;
        int kong = 0;
        for (int i = 1; i <= 4; i++)
        {
            int nx = x + dx[si] * i;
            int ny = y + dy[si] * i;
            if (nx < 0 || nx >= Size || ny < 0 || ny >= Size)   break;
            if (a[nx][ny] == role)  lian++;
            else if (a[nx][ny] == 0)
            {
                kong++;
                break;
            }
            else break;
        }
        for (int i = 1; i <= 4; i++)
        {
            int nx = x - dx[si] * i;
            int ny = y - dy[si] * i;
            if (nx < 0 || nx >= Size || ny < 0 || ny >= Size)    break;
            if (a[nx][ny] == role)  lian++;
            else if (a[nx][ny] == 0)
            {
                kong++;
                break;
            }
            else break;
        }
        if (lian >= 5) score += quanzhi[5];
        else if (lian == 4 && kong == 2) score += quanzhi[4];
        else if (lian == 4 && kong == 1) score += quanzhi[3];
        else if (lian == 3 && kong == 2) score += quanzhi[3];
        else if (lian == 3 && kong == 1) score += quanzhi[2];
        else if (lian == 2 && kong == 2) score += quanzhi[2];
        else if (lian == 2 && kong == 1) score += quanzhi[1];
    }
    return score;
}

// AI 移动逻辑
void aimove(char a[Size][Size], int& bestX, int& bestY)
{
    int maxScore = -1;
    for (int i = 0; i < Size; i++)
    {
        for (int j = 0; j < Size; j++)
        {
            if (a[i][j] == 0)
            {
                char aiColor = (ALL % 2 == 0) ? Black : White;
                char humanColor = (ALL % 2 == 0) ? White : Black;
                int gong = Score(a, i, j, aiColor);
                int shou = Score(a, i, j, humanColor);
                int zong = 0;
                if (gong >= 10000) zong = gong;
                else if (shou >= 10000) zong = shou;
                else zong = gong + shou + gong;
                int I = i > 7 ? i - 7 : 7 - i;
                int J = j > 7 ? j - 7 : 7 - j;
                int qipan = 14 - I - J;
                zong = zong + qipan;
                if (zong > maxScore)
                {
                    maxScore = zong;
                    bestX = i;
                    bestY = j;
                }
            }
        }
    }
}