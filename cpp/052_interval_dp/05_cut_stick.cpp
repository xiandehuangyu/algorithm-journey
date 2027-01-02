// 一根长 n 的棍子，要在给定的几个位置切开，顺序可以自己定。每切一次，花的钱是正在切的这一段的长度。最少花多少
// 对应原库：class076/Code04_MinimumCostToCutAStick.java
// 测试链接：https://leetcode.cn/problems/minimum-cost-to-cut-a-stick/
//
// 输入：第一行 n m（长度、切几次），第二行 m 个位置
// 输出：最少花多少
// 样例输入：
// 7 4
// 1 3 4 5
// 样例输出：
// 16

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minCost(int n, vector<int>& cuts) {
    int m = cuts.size();
    vector<int> pos = cuts;
    pos.push_back(0);  // 两头也放进去，这样每一段的左右两端都能查到
    pos.push_back(n);
    sort(pos.begin(), pos.end());
    // dp[l][r]：第 l 到第 r 个切口都要切，最少花多少。这一段的左端是 pos[l - 1]，右端是 pos[r + 1]。
    // l > r 就是没有要切的，是 0
    vector<vector<int>> dp(m + 2, vector<int>(m + 2));
    for (int l = m; l >= 1; l--)
        for (int r = l; r <= m; r++) {
            int best = INT_MAX;
            for (int k = l; k <= r; k++) best = min(best, dp[l][k - 1] + dp[k + 1][r]);  // 第一刀切在 k
            dp[l][r] = best + pos[r + 1] - pos[l - 1];
        }
    return dp[1][m];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> cuts(m);
    for (int& x : cuts) cin >> x;
    cout << minCost(n, cuts) << "\n";
    return 0;
}
