// (ax + by) 的 k 次方，展开以后，(x 的 n 次方) × (y 的 m 次方) 前面的数是几？打印它除以 10007 的余数
// 对应原库：class144/Code02_CalculateCoefficients.java
// 测试链接：https://www.luogu.com.cn/problem/P1313
//
// 输入：a b k n m（a、b 最大 10^6，k 最大 1000，n + m = k）
// 输出：前面的数，除以 10007 的余数
// 样例输入：
// 1 1 3 1 2
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int MOD = 10007;
int a, b, k, n, m;
int c[1005][1005];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> a >> b >> k >> n >> m;
    // k 不大，用杨辉三角。只有加法，一边加一边取余，不用逆元
    for (int i = 0; i <= k; i++) {
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i; j++) c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % MOD;
    }
    // k 个括号里，选 n 个出 ax，剩下 m 个出 by：有 C(k, n) 种，每种都是 (ax 的 n 次方) × (by 的 m 次方)
    int ans = c[k][n];
    a %= MOD;  // 先取余，下面乘起来才不会溢出
    b %= MOD;
    for (int i = 1; i <= n; i++) ans = ans * a % MOD;
    for (int i = 1; i <= m; i++) ans = ans * b % MOD;
    cout << ans << "\n";
    return 0;
}
