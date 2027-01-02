// 1 到 n 里，每一位数字都不一样的，有几个
// 对应原库：class084/Code04_CountSpecialIntegers.java
// 测试链接：https://leetcode.cn/problems/count-special-integers/
//
// 输入：一个数 n
// 输出：有几个
// 样例输入：
// 135
// 样例输出：
// 110

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区1开始 =====
// 写法 1：数位 dp，用一个整数记住哪些数字用过了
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

int countSpecialNumbers(int n) {
    num = to_string(n);
    memset(dp, -1, sizeof(dp));
    return f(0, 0, true, true);
}
// ===== 提交区1结束 =====

// ===== 提交区2开始 =====
// 写法 2：直接用乘法算。提交时把 countSpecialNumbers2 改名为 countSpecialNumbers
int arrange(int m, int k) {  // 从 m 个数字里，选 k 个排成一排：m × (m - 1) × ...，一共 k 个
    int ans = 1;
    for (int i = 0; i < k; i++) ans *= m - i;
    return ans;
}

int countSpecialNumbers2(int n) {
    string s = to_string(n);
    int len = s.size(), ans = 0, used = 0;
    // 位数比 n 少的：第一位有 9 种，后面从剩下的 9 个数字里选
    for (int k = 1; k < len; k++) ans += 9 * arrange(9, k - 1);
    // 位数一样多的：前面都和 n 一样，从第 i 位开始比 n 小
    for (int i = 0; i < len; i++) {
        for (int d = i == 0; d < s[i] - '0'; d++)
            if (!(used >> d & 1)) ans += arrange(10 - i - 1, len - i - 1);
        if (used >> (s[i] - '0') & 1) return ans;  // 和 n 一样，就重复了
        used |= 1 << (s[i] - '0');
    }
    return ans + 1;  // n 自己
}
// ===== 提交区2结束 =====

int main() {
    int n;
    cin >> n;
    int ans = countSpecialNumbers(n);
    assert(ans == countSpecialNumbers2(n));  // 两种写法应该一样
    cout << ans << "\n";
    return 0;
}
