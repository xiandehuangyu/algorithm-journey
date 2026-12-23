// 只有 0 和 1 的网格，找出四条边全是 1 的最大正方形（里面是什么都行），输出它的面积，没有就是 0
// 对应原库：class048/Code02_LargestOneBorderedSquare.java
// 测试链接：https://leetcode.cn/problems/largest-1-bordered-square/
//
// 输入：第一行 n m；接下来 n 行，每行 m 个 0 或 1（1 <= n, m <= 100）
// 输出：面积
// 样例输入：
// 3 3
// 1 1 1
// 1 0 1
// 1 1 1
// 样例输出：
// 9

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// a..c 行、b..d 列的和（从 1 开始）。a > c 时没有格子，返回 0。边长是 1 和 2 的正方形，里面就是空的
int get(vector<vector<int>>& s, int a, int b, int c, int d) {
    if (a > c) return 0;
    return s[c][d] - s[a - 1][d] - s[c][b - 1] + s[a - 1][b - 1];
}

int largest1BorderedSquare(vector<vector<int>>& g) {
    int n = g.size(), m = g[0].size();
    vector<vector<int>> s(n + 1, vector<int>(m + 1));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + g[i - 1][j - 1];
    int best = 0;  // 已经找到的最大边长
    for (int a = 1; a <= n; a++) {
        for (int b = 1; b <= m; b++) {
            // 边长直接从 best + 1 开始试，不比已经找到的大，就没有必要看
            for (int k = best + 1; a + k - 1 <= n && b + k - 1 <= m; k++) {
                int c = a + k - 1, d = b + k - 1;
                // 边框上的和 = 整个正方形 - 里面的一圈
                int border = get(s, a, b, c, d) - get(s, a + 1, b + 1, c - 1, d - 1);
                // 边框一共有 4 * (k - 1) 个格子。k = 1 时只有 1 个格子，公式不成立，单独写
                if (border == (k == 1 ? 1 : 4 * (k - 1))) best = k;
            }
        }
    }
    return best * best;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n, vector<int>(m));
    for (auto& v : g)
        for (int& x : v) cin >> x;
    cout << largest1BorderedSquare(g) << "\n";
    return 0;
}
