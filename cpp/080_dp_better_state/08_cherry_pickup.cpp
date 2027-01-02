// n×n 的格子，从左上角走到右下角（只能往右、往下），再走回来（只能往左、往上），最多拿几个樱桃
// 对应原库：class127/Code01_CherryPickup.java
// 测试链接：https://leetcode.cn/problems/cherry-pickup/
//
// 输入：第一行 n；接着 n 行，每行 n 个数，1 是有樱桃，0 是空的，-1 不能走。同一个樱桃只能拿一次
// 输出：最多拿几个。走不到就是 0
// 样例输入：
// 3
// 0 1 -1
// 1 0 -1
// 1 1 1
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int cherryPickup(vector<vector<int>>& grid) {
    // 走过去再走回来，看成两个人一起从左上角走到右下角
    int n = grid.size();
    // f[a][b]：两个人都走了 s 步，一个在第 a 行，一个在第 b 行，一共最多拿几个。-1 是走不到
    // 在第几列不用记：走了 s 步，往下走了 a 步，就往右走了 s - a 步
    vector<vector<int>> f(n, vector<int>(n, -1));
    f[0][0] = grid[0][0];
    for (int s = 1; s <= 2 * n - 2; s++) {
        vector<vector<int>> g(n, vector<int>(n, -1));
        int lo = max(0, s - n + 1), hi = min(s, n - 1);  // 走了 s 步，能在第几行
        for (int a = lo; a <= hi; a++)
            for (int b = lo; b <= hi; b++) {
                if (grid[a][s - a] == -1 || grid[b][s - b] == -1) continue;
                int best = f[a][b];  // 两个人都是往右走来的
                if (a > 0) best = max(best, f[a - 1][b]);
                if (b > 0) best = max(best, f[a][b - 1]);
                if (a > 0 && b > 0) best = max(best, f[a - 1][b - 1]);
                if (best == -1) continue;
                g[a][b] = best + grid[a][s - a];
                if (a != b) g[a][b] += grid[b][s - b];  // 在同一格，只能拿一次
            }
        f = g;
    }
    return max(0, f[n - 1][n - 1]);
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    vector<vector<int>> g(n, vector<int>(n));
    for (auto& r : g)
        for (int& x : r) cin >> x;
    cout << cherryPickup(g) << "\n";
    return 0;
}
