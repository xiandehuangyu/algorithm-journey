// 选一些数，不能选相邻的，加起来最大是多少（打家劫舍）
// 对应原库：class070/Code02_HouseRobber.java
// 测试链接：https://leetcode.cn/problems/house-robber/
//
// 输入：第一行 n，第二行 n 个数（都不是负数）
// 输出：两种写法的答案（应该一样）
// 样例输入：
// 5
// 2 7 9 3 1
// 样例输出：
// 12 12

#include <bits/stdc++.h>
using namespace std;

// 写法 1：完整的表
// ===== 提交区1开始 =====
int rob(vector<int>& nums) {
    int n = nums.size();
    vector<int> dp(n + 1);  // dp[i]：前 i 个里面选，最大是多少。dp[0] = 0
    dp[1] = nums[0];
    // 第 i 个（下标 i - 1）不选，是 dp[i - 1]；选，前一个就不能选，是 dp[i - 2] 加上它
    for (int i = 2; i <= n; i++) dp[i] = max(dp[i - 1], dp[i - 2] + nums[i - 1]);
    return dp[n];
}
// ===== 提交区1结束 =====

// 写法 2：只用到前两个，留两个变量。提交时把 rob2 改名为 rob
// ===== 提交区2开始 =====
int rob2(vector<int>& nums) {
    int a = 0, b = 0;  // 相当于 dp[i - 2]、dp[i - 1]。一开始都是 0，表示前面什么都没有
    for (int x : nums) {
        int c = max(b, a + x);
        a = b;
        b = c;
    }
    return b;
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    cout << rob(nums) << " " << rob2(nums) << "\n";
    return 0;
}
