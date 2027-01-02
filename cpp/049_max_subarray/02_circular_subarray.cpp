// 数组围成一圈，最后一个的下一个是第一个。找出连续的、非空的一段（每个数最多用一次），加起来最大
// 对应原库：class070/Code03_MaximumSumCircularSubarray.java
// 测试链接：https://leetcode.cn/problems/maximum-sum-circular-subarray/
//
// 输入：第一行 n，第二行 n 个数
// 输出：最大的和
// 样例输入：
// 3
// 5 -3 5
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maxSubarraySumCircular(vector<int>& nums) {
    int all = nums[0];
    int maxPre = nums[0], maxSum = nums[0];  // 不绕圈，最大的一段
    int minPre = nums[0], minSum = nums[0];  // 不绕圈，最小的一段
    for (int i = 1; i < (int)nums.size(); i++) {
        int x = nums[i];
        all += x;
        maxPre = max(x, maxPre + x);
        maxSum = max(maxSum, maxPre);
        minPre = min(x, minPre + x);
        minSum = min(minSum, minPre);
    }
    // 全是负数：最小的一段就是整个数组，去掉以后什么都不剩，题目不允许
    if (maxSum < 0) return maxSum;
    return max(maxSum, all - minSum);  // 绕圈的一段，等于去掉中间不绕圈的一段
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    cout << maxSubarraySumCircular(nums) << "\n";
    return 0;
}
