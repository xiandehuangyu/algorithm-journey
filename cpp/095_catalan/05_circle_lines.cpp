// 圆上有 2n 个点，两个两个地连起来，每个点正好连一条线，线不能相交。有多少种连法？打印除以 10^8 + 7 的余数
// 对应原库：class147/Code02_CircleLine.java
// 测试链接：https://www.luogu.com.cn/problem/P1976
//
// 输入：n（最大 2999）
// 输出：有多少种，除以 10^8 + 7 的余数
// 样例输入：
// 24
// 样例输出：
// 4057031

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e8 + 7;  // 看清楚，不是 10^9 + 7。它也是质数
const int N = 6000;      // 要用到 C(2n, n)

ll fac[N + 1], inv[N + 1];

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
    int n;
    cin >> n;
    fac[0] = 1;
    for (int i = 1; i <= N; i++) fac[i] = fac[i - 1] * i % MOD;
    inv[N] = power(fac[N], MOD - 2);
    for (int i = N; i >= 1; i--) inv[i - 1] = inv[i] * i % MOD;
    // 第 1 个点连出去的线，把别的点分成两边，和二叉树是一样的式子，所以是第 n 个卡特兰数
    cout << (C(2 * n, n) - C(2 * n, n - 1) + MOD) % MOD << "\n";
    return 0;
}
