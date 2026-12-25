// 把 nums 的每个数，分成两个数 x[i] + y[i] = nums[i]，都不能是负数。
// x 从左到右不能变小，y 从左到右不能变大。有几种分法？打印除以 10^9 + 7 的余数
// 对应原库：class144/Code04_SplitWays1.java、class144/Code04_SplitWays2.java（原来的题，x 和 y 都至少是 1，数组有 10^7 那么长，办法一样）
// 测试链接：https://leetcode.cn/problems/find-the-count-of-monotonic-pairs-ii/
//
// 输入：第一行 n（最大 2000）；第二行 n 个数（1 到 1000）
// 输出：几种分法
// 样例输入：
// 3
// 2 3 2
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
const int MOD = 1000000007;

long long power(long long x, long long p) {
    long long ans = 1;
    for (; p > 0; p >>= 1) {
        if (p & 1) ans = ans * x % MOD;
        x = x * x % MOD;
    }
    return ans;
}

int countOfPairs(vector<int>& nums) {
    int n = nums.size();
    // y 不能变大，所以 nums 变大多少，x 就至少要变大多少
    // x 最后不能超过最后一个数。一定要变大的都减掉，剩下 left 颗糖，可以随便分
    int left = nums[n - 1];
    for (int i = 1; i < n; i++) left -= max(0, nums[i] - nums[i - 1]);
    if (left < 0) return 0;
    // 分给 n 个位置，也可以不用完，所以是 n + 1 份：C(left + n, n)
    // 只算一个组合数，不用阶乘表：上面是 (left + 1) × (left + 2) × …… × (left + n)，下面是 n 的阶乘
    long long up = 1, down = 1;
    for (int i = 1; i <= n; i++) {
        up = up * (left + i) % MOD;
        down = down * i % MOD;
    }
    return up * power(down, MOD - 2) % MOD;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    cout << countOfPairs(nums) << "\n";
    return 0;
}
