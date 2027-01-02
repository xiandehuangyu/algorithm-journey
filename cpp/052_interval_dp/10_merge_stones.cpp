// 一排石头，每次必须把连续的 k 堆合成一堆，花的钱是这 k 堆的总数。合成一堆，最少花多少，做不到就是 -1
// 对应原库：class077/Code05_MinimumCostToMergeStones.java
// 测试链接：https://leetcode.cn/problems/minimum-cost-to-merge-stones/
//
// 输入：第一行 n k，第二行 n 个数
// 输出：最少花多少，做不到输出 -1
// 样例输入：
// 5 3
// 3 5 1 2 6
// 样例输出：
// 25

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int mergeStones(vector<int>& stones, int k) {
    int n = stones.size();
    if ((n - 1) % (k - 1) != 0) return -1;  // 每合一次少 k - 1 堆，最后要剩 1 堆
    vector<int> sum(n + 1);
    for (int i = 0; i < n; i++) sum[i + 1] = sum[i] + stones[i];
    // dp[l][r]：把 l 到 r 合到不能再合，最少花多少。最后剩几堆，是固定的
    vector<vector<int>> dp(n, vector<int>(n));
    for (int l = n - 1; l >= 0; l--)
        for (int r = l + 1; r < n; r++) {
            dp[l][r] = INT_MAX;
            // 最后剩下的几堆里，第一堆是 l 到 m 合成的。能合成一堆，长度减 1 必须是 k - 1 的倍数，所以每次跳 k - 1
            for (int m = l; m < r; m += k - 1) dp[l][r] = min(dp[l][r], dp[l][m] + dp[m + 1][r]);
            if ((r - l) % (k - 1) == 0) dp[l][r] += sum[r + 1] - sum[l];  // 正好剩 k 堆，再合一次
        }
    return dp[0][n - 1];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> stones(n);
    for (int& x : stones) cin >> x;
    cout << mergeStones(stones, k) << "\n";
    return 0;
}
