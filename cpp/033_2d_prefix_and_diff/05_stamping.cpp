// 网格里 0 是空格子，1 是被占据的格子。用 h * w 的邮票，盖住所有的空格子，不能盖住被占据的格子。
// 邮票的数量不限，可以互相重叠，不能旋转，不能超出网格。问能不能做到
// 对应原库：class048/Code04_StampingTheGrid.java
// 测试链接：https://leetcode.cn/problems/stamping-the-grid/
//
// 输入：第一行 n m h w；接下来 n 行，每行 m 个 0 或 1（n * m <= 2e5，h、w <= 1e5）
// 输出：能就输出 1，不能就输出 0
// 样例输入：
// 5 4 4 3
// 1 0 0 0
// 1 0 0 0
// 1 0 0 0
// 1 0 0 0
// 1 0 0 0
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 二维前缀和。求和、还原差分，用的是同一个过程
void build(vector<vector<int>>& s) {
    for (int i = 1; i < (int)s.size(); i++)
        for (int j = 1; j < (int)s[0].size(); j++) s[i][j] += s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1];
}

bool possibleToStamp(vector<vector<int>>& grid, int h, int w) {
    int n = grid.size(), m = grid[0].size();
    // 前缀和只用到 n + 1 大小，差分要用到第 n + 1 行，所以都开 n + 2
    vector<vector<int>> s(n + 2, vector<int>(m + 2)), d = s;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) s[i][j] = grid[i - 1][j - 1];
    build(s);
    // 能贴的地方全都贴上。邮票不限数量，又可以重叠，多贴没有坏处
    for (int a = 1, c = h; c <= n; a++, c++) {
        for (int b = 1, e = w; e <= m; b++, e++) {
            // 前缀和：这个范围里全是 0，才能贴
            if (s[c][e] - s[a - 1][e] - s[c][b - 1] + s[a - 1][b - 1] == 0) {
                // 差分：一张邮票只改四个数，不管邮票有多大
                d[a][b]++, d[c + 1][e + 1]++;
                d[c + 1][b]--, d[a][e + 1]--;
            }
        }
    }
    build(d);  // d[i][j] 变成了：(i, j) 上贴了几张邮票
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            if (grid[i - 1][j - 1] == 0 && d[i][j] == 0) return false;  // 空格子，但是一张都没有盖住它
    return true;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, h, w;
    cin >> n >> m >> h >> w;
    vector<vector<int>> g(n, vector<int>(m));
    for (auto& v : g)
        for (int& x : v) cin >> x;
    cout << possibleToStamp(g, h, w) << "\n";
    return 0;
}
