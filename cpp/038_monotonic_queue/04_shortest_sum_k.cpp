// 求和大于等于 k 的最短的子数组，长度是多少。没有就是 -1。数组里可以有负数
// 对应原库：class055/Code01_ShortestSubarrayWithSumAtLeastK.java
// 测试链接：https://leetcode.cn/problems/shortest-subarray-with-sum-at-least-k/
//
// 输入：第一行 n k；第二行 n 个整数（1 <= n <= 1e5，-1e5 <= 每个数 <= 1e5，1 <= k <= 1e9）
// 输出：最短的长度
// 样例输入：
// 3 3
// 2 -1 2
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int shortestSubarray(vector<int>& nums, int k) {
    int n = nums.size(), ans = INT_MAX;
    vector<long long> sum(n + 1);  // 前缀和最大是 1e5 * 1e5 = 1e10，要用 long long
    for (int i = 0; i < n; i++) sum[i + 1] = sum[i] + nums[i];
    vector<int> q(n + 1);  // 存的是前缀和的下标，从头到尾，对应的前缀和越来越大
    int h = 0, t = 0;
    for (int i = 0; i <= n; i++) {
        // 队头是最小的，先和它比。够了就更新答案，而且可以扔掉它：以后的 i 更靠右，再用它只会更长
        while (h < t && sum[i] - sum[q[h]] >= k) ans = min(ans, i - q[h++]);
        // 队尾不比 sum[i] 小，就没有用了：当左边界，i 更靠右（子数组更短），减掉的又更少（和更大）
        while (h < t && sum[q[t - 1]] >= sum[i]) t--;
        q[t++] = i;
    }
    return ans == INT_MAX ? -1 : ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << shortestSubarray(a, k) << "\n";
    return 0;
}
