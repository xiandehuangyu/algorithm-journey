// 给一排房子涂颜色，有的已经涂好了，不能改。挨着的一样颜色的，算一段。正好要 target 段，最少花多少钱，做不到是 -1
// 对应原库：class132/Code04_PaintHouseIII.java
// 测试链接：https://leetcode.cn/problems/paint-house-iii/
//
// 输入：第一行 m n target，有 m 间房子，n 种颜色；第二行 m 个数，涂好的颜色，0 是没有涂；接着 m 行，每行 n 个数，涂每种颜色要多少钱
// 输出：最少花多少钱
// 样例输入：
// 5 2 3
// 0 0 0 0 0
// 1 10
// 10 1
// 10 1
// 1 10
// 5 1
// 样例输出：
// 9

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minCost(vector<int>& houses, vector<vector<int>>& cost, int m, int n, int target) {
    const int INF = 1e9;  // 做不到
    // f[i][j][v]：前 i 间，一共 j 段，第 i 间是颜色 v，最少花多少。颜色从 1 开始
    vector f(m + 1, vector(target + 1, vector<int>(n + 1, INF)));
    f[0][0][0] = 0;  // 第 1 间的左边，当作有一间颜色 0 的，和谁都不一样
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= target; j++) {
            auto &p = f[i - 1][j - 1], &q = f[i][j];
            // 和左边那间不一样，就多了一段。要的是 p 里面，除了 v 以外最小的
            int best = p[0];  // 从左往右走，best 是 v 左边最小的
            for (int v = 1; v <= n; v++) {
                q[v] = best;
                best = min(best, p[v]);
            }
            best = INF;  // 从右往左走，best 是 v 右边最小的
            for (int v = n; v >= 1; v--) {
                q[v] = min(q[v], best);
                best = min(best, p[v]);
            }
            for (int v = 1; v <= n; v++) {
                q[v] = min(q[v], f[i - 1][j][v]);  // 和左边那间一样，还是 j 段
                if (houses[i - 1] == 0) q[v] += cost[i - 1][v - 1];
                else if (houses[i - 1] != v) q[v] = INF;  // 涂好了，只能是它自己的颜色，不用再花钱
            }
        }
    int ans = *min_element(f[m][target].begin(), f[m][target].end());
    return ans >= INF ? -1 : ans;
}
// ===== 提交区结束 =====

int main() {
    int m, n, target;
    cin >> m >> n >> target;
    vector<int> houses(m);
    for (int& x : houses) cin >> x;
    vector<vector<int>> cost(m, vector<int>(n));
    for (auto& a : cost)
        for (int& x : a) cin >> x;
    cout << minCost(houses, cost, m, n, target) << "\n";
    return 0;
}
