// n 个红的、n 个黑的排成一排。从左边开始数，数到哪里，红的都不能比黑的少。有多少种？打印除以 100 的余数
// 对应原库：class147/Code03_RedMore.java
// 测试链接：https://www.luogu.com.cn/problem/P1722
//
// 输入：n（最大 100）
// 输出：有多少种，除以 100 的余数
// 样例输入：
// 2
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int MOD = 100;
int n;
int f[105];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    // 红的是进栈，黑的是出栈，就是上一题
    f[0] = 1;
    for (int i = 1; i <= n; i++)
        // 100 不是质数，很多数没有逆元，不能除。这里只有加和乘，除以几的余数都可以
        for (int j = 0; j < i; j++) f[i] = (f[i] + f[j] * f[i - 1 - j]) % MOD;
    cout << f[n] << "\n";
    return 0;
}
