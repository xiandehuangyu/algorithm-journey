// 全是正数的数组，求和 >= target 的最短子数组的长度，没有就是 0
// 对应原库：class049/Code01_MinimumSizeSubarraySum.java
// 测试链接：https://leetcode.cn/problems/minimum-size-subarray-sum/
//
// 输入：第一行 n target；第二行 n 个正整数（1 <= n <= 1e5，1 <= target <= 1e9，每个数 <= 1e4）
// 输出：最短的长度
// 样例输入：
// 6 7
// 2 3 1 2 4 3
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minSubArrayLen(int target, vector<int>& nums) {
    int n = nums.size(), ans = INT_MAX;
    // 窗口是 [l, r]，sum 是窗口里所有数的和，最大 1e9，int 够用
    for (int l = 0, r = 0, sum = 0; r < n; r++) {
        sum += nums[r];
        // 去掉最左边的数，如果还够，就去掉。
        // l 不需要退回去：都是正数，r 变大之后，窗口只会更富余，之前能去掉的，现在仍然能去掉。
        // l 不会超过 r：窗口只剩一个数时，去掉它，和是 0，一定小于 target
        while (sum - nums[l] >= target) sum -= nums[l++];
        if (sum >= target) ans = min(ans, r - l + 1);
    }
    return ans == INT_MAX ? 0 : ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, t;
    cin >> n >> t;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << minSubArrayLen(t, a) << "\n";
    return 0;
}
