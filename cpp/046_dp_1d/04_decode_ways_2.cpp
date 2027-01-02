// 和上一题一样，但是字符串里还可能有 *，它可以是 1 到 9 里的任何一个（不能是 0）。一共有多少种办法，对 10^9 + 7 取余
// 对应原库：class066/Code04_DecodeWaysII.java
// 测试链接：https://leetcode.cn/problems/decode-ways-ii/
//
// 输入：一行，一个由数字和 * 组成的字符串（长度 1 到 10^5）
// 输出：一共有多少种办法，对 10^9 + 7 取余
// 样例输入：
// 2*
// 样例输出：
// 15

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 单独一个字符，能变成多少种字母
int one(char c) {
    if (c == '0') return 0;
    return c == '*' ? 9 : 1;
}

// 两个字符合在一起，能变成多少种字母。合起来是 10 到 26，所以前面一个只能当 1 或者 2，分开数，再加起来。
// 把 a 是 *、b 是 * 的四种情况写在一起，比一种一种地写 if 短，也不容易漏
int two(char a, char b) {
    int ans = 0;
    if (a == '1' || a == '*') ans += b == '*' ? 9 : 1;                   // 10 到 19，后面是什么都行
    if (a == '2' || a == '*') ans += b == '*' ? 6 : (b <= '6' ? 1 : 0);  // 20 到 26，后面最大是 6
    return ans;
}

int numDecodings(string s) {
    const long long MOD = 1000000007;
    int n = s.size();
    long long a = 1, b = 0;  // a 是 dp[i + 1]，b 是 dp[i + 2]，和上一题一样
    for (int i = n - 1; i >= 0; i--) {
        long long c = one(s[i]) * a;                  // 每一种字母，后面都有 a 种办法，所以是乘
        if (i + 1 < n) c += two(s[i], s[i + 1]) * b;  // 9 * 10^9 + 15 * 10^9，long long 放得下
        b = a, a = c % MOD;
    }
    return a;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    cout << numDecodings(s) << "\n";
    return 0;
}
