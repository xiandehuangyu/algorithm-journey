// 一张 n 行 m 列的表。两种操作：把一个格子改成 v；求一个矩形里所有数的和
// 对应原库：class108/Code04_TwoDimensionSingleAddIntervalQuery.java
// 测试链接：https://leetcode.cn/problems/range-sum-query-2d-mutable/ （会员题）
//
// 输入：第一行 n、m、q；下面 n 行是表；下面 q 行：1 x y v 是改，2 a b c d 是求左上角 (a, b)、右下角 (c, d) 的和。从 0 开始数
// 输出：每次求和，输出一行
// 样例输入：
// 3 4 3
// 1 2 3 4
// 5 6 7 8
// 9 1 2 3
// 2 1 1 2 2
// 1 1 1 0
// 2 0 0 2 1
// 样例输出：
// 16
// 18

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
class NumMatrix {
    int n, m;
    vector<vector<int>> a, t;  // a 是现在的表；t[x][y] 管着一个矩形：往上 x & -x 行，往左 y & -y 列

    // 第 x 行第 y 列加上 v，从 1 开始数
    void add(int x, int y, int v) {
        for (int i = x; i <= n; i += i & -i)
            for (int j = y; j <= m; j += j & -j) t[i][j] += v;  // 行和列各跳各的
    }

    // 从左上角到第 x 行第 y 列，整个矩形的和
    int sum(int x, int y) {
        int s = 0;
        for (int i = x; i > 0; i -= i & -i)
            for (int j = y; j > 0; j -= j & -j) s += t[i][j];
        return s;
    }

public:
    NumMatrix(vector<vector<int>>& g) {
        n = g.size(), m = g[0].size();
        a.assign(n, vector<int>(m));
        t.assign(n + 1, vector<int>(m + 1));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) update(i, j, g[i][j]);
    }

    // 题目是"改成 v"，树状数组只会"加上"，所以加上差了多少
    void update(int x, int y, int v) {
        add(x + 1, y + 1, v - a[x][y]);
        a[x][y] = v;
    }

    // 二维前缀和：整个的，减去上面的，减去左边的，左上角减了两次，要加回来
    int sumRegion(int x1, int y1, int x2, int y2) {
        return sum(x2 + 1, y2 + 1) - sum(x1, y2 + 1) - sum(x2 + 1, y1) + sum(x1, y1);
    }
};
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    vector<vector<int>> g(n, vector<int>(m));
    for (auto& row : g)
        for (int& x : row) cin >> x;
    NumMatrix a(g);
    while (q--) {
        int op, x, y, c, d;
        cin >> op >> x >> y >> c;
        if (op == 1) {
            a.update(x, y, c);
        } else {
            cin >> d;
            cout << a.sumRegion(x, y, c, d) << "\n";
        }
    }
    return 0;
}
