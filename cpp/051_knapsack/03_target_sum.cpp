// 给每个数前面加上 + 或者 -，加起来正好是 target，有多少种加法
// 对应原库：class073/Code03_TargetSum.java
// 测试链接：https://leetcode.cn/problems/target-sum/
//
// 输入：第一行 n target，第二行 n 个数（都不是负数）
// 输出：两种写法的答案（应该一样）
// 样例输入：
// 5 3
// 1 1 1 1 1
// 样例输出：
// 5 5

#include <bits/stdc++.h>
using namespace std;

// 写法 1：直接按题意来
// ===== 提交区1开始 =====
int findTargetSumWays(vector<int>& nums, int target) {
    int sum = accumulate(nums.begin(), nums.end(), 0);
    if (target > sum || target < -sum) return 0;
    // 和可能是负数，不能当下标，所以整体加上 sum：dp[j + sum] 才是和为 j 的方法数
    vector<int> dp(2 * sum + 1);
    dp[sum] = 1;  // 一个数都没有，和是 0，1 种
    for (int x : nums) {
        vector<int> nxt(2 * sum + 1);
        for (int j = 0; j <= 2 * sum; j++) {
            if (j - x >= 0) nxt[j] += dp[j - x];        // 前面加 +
            if (j + x <= 2 * sum) nxt[j] += dp[j + x];  // 前面加 -
        }
        dp = nxt;
    }
    return dp[target + sum];
}
// ===== 提交区1结束 =====

// 写法 2：变成 01 背包。提交时把 findTargetSumWays2 改名为 findTargetSumWays
// ===== 提交区2开始 =====
int findTargetSumWays2(vector<int>& nums, int target) {
    int sum = accumulate(nums.begin(), nums.end(), 0);
    // 加 + 的和是 p，加 - 的和是 sum - p，p - (sum - p) = target，所以 p = (target + sum) / 2
    if (target > sum || target < -sum || (target + sum) % 2 != 0) return 0;
    int p = (target + sum) / 2;
    vector<int> dp(p + 1);  // dp[j]：选一些数，和正好是 j，有几种
    dp[0] = 1;
    for (int x : nums)
        for (int j = p; j >= x; j--) dp[j] += dp[j - x];
    return dp[p];
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, target;
    cin >> n >> target;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    cout << findTargetSumWays(nums, target) << " " << findTargetSumWays2(nums, target) << "\n";
    return 0;
}
