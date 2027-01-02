// 1 到 n 里，至少有两位数字一样的，有几个
// 对应原库：class084/Code04_NumbersWithRepeatedDigits.java
// 测试链接：https://leetcode.cn/problems/numbers-with-repeated-digits/
//
// 输入：一个数 n
// 输出：有几个
// 样例输入：
// 100
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
string num;
int dp[10][1 << 10];  // dp[i][used]：已经开始选了，而且不受限制，用过的数字是 used，从第 i 位开始，有几种

int f(int i, int used, bool limit, bool lead) {
    if (i == (int)num.size()) return !lead;
    if (!limit && !lead && dp[i][used] != -1) return dp[i][used];
    int up = limit ? num[i] - '0' : 9, ans = 0;
    for (int d = 0; d <= up; d++) {
        if (lead && d == 0) ans += f(i + 1, 0, false, true);  // 最前面的 0 不算数字，不要记到 used 里
        else if (!(used >> d & 1)) ans += f(i + 1, used | 1 << d, limit && d == up, false);
    }
    if (!limit && !lead) dp[i][used] = ans;
    return ans;
}

int numDupDigitsAtMostN(int n) {
    num = to_string(n);
    memset(dp, -1, sizeof(dp));
    return n - f(0, 0, true, true);  // 全部的，减去每一位都不一样的
}
// ===== 提交区结束 =====

int main() {
    int n;
    cin >> n;
    cout << numDupDigitsAtMostN(n) << "\n";
    return 0;
}
