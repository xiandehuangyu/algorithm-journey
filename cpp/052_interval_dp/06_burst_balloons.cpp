// 每次戳破一个气球，得到 它左边的 * 它 * 它右边的（没有就当成 1），戳破以后两边的靠在一起。全部戳破，最多得到多少
// 对应原库：class076/Code05_BurstBalloons.java
// 测试链接：https://leetcode.cn/problems/burst-balloons/
//
// 输入：第一行 n，第二行 n 个数
// 输出：最多得到多少
// 样例输入：
// 4
// 3 1 5 8
// 样例输出：
// 167

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maxCoins(vector<int>& nums) {
    int n = nums.size();
    vector<int> a(n + 2, 1);  // 两头各补一个 1
    for (int i = 0; i < n; i++) a[i + 1] = nums[i];
    // dp[l][r]：把第 l 到第 r 个都戳破，这时 l - 1 和 r + 1 都还在，最多得到多少
    vector<vector<int>> dp(n + 2, vector<int>(n + 2));
    for (int l = n; l >= 1; l--)
        for (int r = l; r <= n; r++)
            for (int k = l; k <= r; k++)  // 最后戳破的是 k。这时别的都没了，它的左右是 l - 1 和 r + 1
                dp[l][r] = max(dp[l][r], dp[l][k - 1] + dp[k + 1][r] + a[l - 1] * a[k] * a[r + 1]);
    return dp[1][n];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    cout << maxCoins(nums) << "\n";
    return 0;
}
