// 0 到 n 里，二进制没有两个 1 挨着的，有几个
// 对应原库：class085/Code03_IntegersWithoutConsecutiveOnes.java
// 测试链接：https://leetcode.cn/problems/non-negative-integers-without-consecutive-ones/
//
// 输入：一个数 n
// 输出：有几个
// 样例输入：
// 5
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区1开始 =====
// 写法 1：数位 dp，只是换成了二进制
int dp[31][2];

int f(int i, int prev, int n, bool limit) {  // 从高位到低位，看第 i 位，prev 是前一位
    if (i < 0) return 1;
    if (!limit && dp[i][prev] != -1) return dp[i][prev];
    int up = limit ? n >> i & 1 : 1, ans = 0;
    for (int d = 0; d <= up; d++)
        if (!(prev && d)) ans += f(i - 1, d, n, limit && d == up);
    // 不用管最前面的 0：0 不会让两个 1 挨着，记不记都一样
    if (!limit) dp[i][prev] = ans;
    return ans;
}

int findIntegers(int n) {
    memset(dp, -1, sizeof(dp));
    return f(30, 0, n, true);
}
// ===== 提交区1结束 =====

// ===== 提交区2开始 =====
// 写法 2：直接算。提交时把 findIntegers2 改名为 findIntegers
int findIntegers2(int n) {
    int cnt[31] = {1, 2};  // cnt[k]：k 位随便选，没有两个 1 挨着的，有几种
    // 第一位选 0，后面 k - 1 位随便；第一位选 1，第二位只能是 0，后面 k - 2 位随便
    for (int k = 2; k <= 30; k++) cnt[k] = cnt[k - 1] + cnt[k - 2];
    int ans = 0;
    for (int i = 30; i >= 0; i--) {
        if (!(n >> i & 1)) continue;
        ans += cnt[i];                    // 前面和 n 一样，这一位选 0，后面 i 位随便
        if (n >> (i + 1) & 1) return ans;  // 这一位也和 n 一样，就有两个 1 挨着了
    }
    return ans + 1;  // n 自己
}
// ===== 提交区2结束 =====

int main() {
    int n;
    cin >> n;
    int ans = findIntegers(n);
    assert(ans == findIntegers2(n));  // 两种写法应该一样
    cout << ans << "\n";
    return 0;
}
