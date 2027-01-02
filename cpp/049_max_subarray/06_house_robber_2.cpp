// 数围成一圈，第一个和最后一个也算相邻。选一些数，不能选相邻的，加起来最大是多少（打家劫舍 II）
// 对应原库：class070/Code04_HouseRobberII.java
// 测试链接：https://leetcode.cn/problems/house-robber-ii/
//
// 输入：第一行 n，第二行 n 个数（都不是负数）
// 输出：最大的和
// 样例输入：
// 4
// 1 2 3 1
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 只看下标 l 到 r，不围成圈，最大是多少。l > r 时循环不执行，返回 0，正好是对的
int best(vector<int>& nums, int l, int r) {
    int a = 0, b = 0;
    for (int i = l; i <= r; i++) {
        int c = max(b, a + nums[i]);
        a = b;
        b = c;
    }
    return b;
}

int rob(vector<int>& nums) {
    int n = nums.size();
    // 不选第 0 个：剩下的 1 到 n - 1 不再是一圈，因为断开了。
    // 选第 0 个：1 和 n - 1 都不能选，剩下 2 到 n - 2
    return max(best(nums, 1, n - 1), nums[0] + best(nums, 2, n - 2));
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    cout << rob(nums) << "\n";
    return 0;
}
