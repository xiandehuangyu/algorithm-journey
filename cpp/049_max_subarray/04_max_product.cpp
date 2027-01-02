// 找出连续的、非空的一段，乘起来最大
// 对应原库：class071/Code01_MaximumProductSubarray.java
// 测试链接：https://leetcode.cn/problems/maximum-product-subarray/
//
// 输入：第一行 n，第二行 n 个整数（保证答案不超过 int）
// 输出：最大的乘积
// 样例输入：
// 4
// 2 3 -2 4
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maxProduct(vector<int>& nums) {
    // hi、lo：必须以当前这个数结尾，最大的、最小的乘积。
    // 用 double：答案不超过 int，但是 lo 可能会小到 long long 都放不下，比如 9 个 10、一个 -10、再 9 个 10
    double hi = nums[0], lo = nums[0], ans = nums[0];
    for (int i = 1; i < (int)nums.size(); i++) {
        double x = nums[i], a = hi * x, b = lo * x;  // 先都算出来，再一起改，不然会用到已经改过的
        hi = max({x, a, b});
        lo = min({x, a, b});
        ans = max(ans, hi);
    }
    return (int)ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    cout << maxProduct(nums) << "\n";
    return 0;
}
