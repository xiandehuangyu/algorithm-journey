// n 个 1、m 个 0 排成一排。从左边开始数，数到哪里，1 都不能比 0 少。有多少种？打印除以 20100403 的余数
// 对应原库：class147/Code06_GenerateString.java
// 测试链接：https://www.luogu.com.cn/problem/P1641
//
// 输入：n m（m 不比 n 大，都最大 10^6）
// 输出：有多少种，除以 20100403 的余数
// 样例输入：
// 2 2
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 20100403;  // 是质数，而且比 n + m 大，所以可以用逆元
const int N = 2000000;

ll fac[N + 1], inv[N + 1];  // 阶乘，阶乘的逆元

ll power(ll x, ll p) {
    ll ans = 1;
    for (; p > 0; p >>= 1) {
        if (p & 1) ans = ans * x % MOD;
        x = x * x % MOD;
    }
    return ans;
}

ll C(int x, int y) {
    if (y < 0 || y > x) return 0;
    return fac[x] * inv[y] % MOD * inv[x - y] % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    fac[0] = 1;
    for (int i = 1; i <= N; i++) fac[i] = fac[i - 1] * i % MOD;
    inv[N] = power(fac[N], MOD - 2);
    for (int i = N; i >= 1; i--) inv[i - 1] = inv[i] * i % MOD;
    // 随便排的，减去不行的。
    // 不行的，在第一次"0 多了 1 个"的位置后面，0 和 1 全部对换，就变成 m - 1 个 1、n + 1 个 0，随便排
    cout << (C(n + m, m) - C(n + m, m - 1) + MOD) % MOD << "\n";
    return 0;
}
