// 全是正数的数组，移除最短的一段连续的数（可以不移除，但是不能全部移除），让剩下的数的和能被 p 整除
// 对应原库：class046/Code06_MakeSumDivisibleByP.java
// 测试链接：https://leetcode.cn/problems/make-sum-divisible-by-p/
//
// 输入：第一行 n p；第二行 n 个整数（1 <= n <= 1e5，1 <= p, 每个数 <= 1e9）
// 输出：移除的长度，做不到就是 -1
// 样例输入：
// 4 6
// 3 1 4 2
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minSubarray(vector<int>& nums, int p) {
    int n = nums.size();
    long long total = 0;  // 最大 1e14，要用 long long
    for (int x : nums) total += x;
    int need = total % p;  // 多出来的余数。移除的那一段，除以 p 的余数必须正好是它
    if (need == 0) return 0;
    unordered_map<int, int> last;  // 每个余数，最晚出现的位置
    last[0] = 0;
    int ans = n, cur = 0;
    for (int i = 1; i <= n; i++) {
        cur = ((long long)cur + nums[i - 1]) % p;
        // 要求 (cur - 前面的余数) % p == need，所以前面的余数是 (cur - need) % p。
        // cur - need 可能是负数，加上 p 再取余
        auto it = last.find((cur - need + p) % p);
        if (it != last.end()) ans = min(ans, i - it->second);
        last[cur] = i;  // 直接覆盖。这次要最短的，左边越靠右越好，所以留最晚的
    }
    return ans == n ? -1 : ans;  // 不允许全部移除
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, p;
    cin >> n >> p;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << minSubarray(a, p) << "\n";
    return 0;
}
