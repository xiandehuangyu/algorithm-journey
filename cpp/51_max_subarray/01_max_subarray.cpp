// 找出连续的、非空的一段，加起来最大。再求出这一段在哪里
// 对应原库：class070/Code01_MaximumSubarray.java
// 测试链接：https://leetcode.cn/problems/maximum-subarray/
//
// 输入：第一行 n，第二行 n 个数（可能是负数）
// 输出：最大的和、这一段的开头、结尾（下标从 0 开始，有好几段一样大时，哪一段都可以）
// 样例输入：
// 9
// -2 1 -3 4 -1 2 1 -5 4
// 样例输出：
// 6 3 6

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maxSubArray(vector<int>& nums) {
    // pre：必须以当前这个数结尾，最大的和。只用到前一个数的，所以一个变量就够了
    int pre = nums[0], ans = nums[0];
    for (int i = 1; i < (int)nums.size(); i++) {
        pre = max(nums[i], pre + nums[i]);  // 自己单独一段，或者接在前面的后面
        ans = max(ans, pre);                // 最大的那一段在哪里结尾，不知道，所以每个都要比
    }
    return ans;
}
// ===== 提交区结束 =====

// 不只要和，还要知道在哪里：多记一个开头 l，重新开始一段时，l 改成现在的位置
array<int, 3> locate(vector<int>& nums) {
    array<int, 3> best = {nums[0], 0, 0};
    int pre = nums[0], l = 0;
    for (int r = 1; r < (int)nums.size(); r++) {
        if (pre >= 0) pre += nums[r];  // 前面的和不是负数，接上不会变小
        else pre = nums[r], l = r;     // 前面是负数，接上只会变小，不要了
        if (pre > best[0]) best = {pre, l, r};
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    auto [sum, l, r] = locate(nums);
    assert(sum == maxSubArray(nums));
    cout << sum << " " << l << " " << r << "\n";
    return 0;
}
