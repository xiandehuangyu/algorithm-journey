// n 个不同的数，能组成 2^n 个集合。从里面选至少一个集合，要求它们共同有的数，正好是 k 个。有几种选法？
// 打印除以 10^9 + 7 的余数
// 对应原库：class145/Code02_SetCounting.java
// 测试链接：https://www.luogu.com.cn/problem/P10596
//
// 输入：n k（n 最大 10^6，k 从 0 到 n）
// 输出：几种选法
// 样例输入：
// 3 2
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;
const int N = 1000005;

ll fac[N], inv[N];
ll g[N];  // g[i]：先挑 i 个数，一定是共同有的，别的不管，有几种
int n, k;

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
    cin >> n >> k;
    fac[0] = 1;
    for (int i = 1; i <= n; i++) fac[i] = fac[i - 1] * i % MOD;
    inv[n] = power(fac[n], MOD - 2);
    for (int i = n; i >= 1; i--) inv[i - 1] = inv[i] * i % MOD;

    // 挑好 i 个以后，剩下 n - i 个数可有可无，这样的集合有 2^(n-i) 个
    // 每个集合选或者不选，有 2^(2^(n-i)) 种，减去一个集合都不选的 1 种
    // 指数太大，不能直接算。可是 i 每小 1，指数就变成两倍，也就是把结果平方
    ll x = 2;
    for (int i = n; i >= 0; i--) {
        g[i] = C(n, i) * (x - 1 + MOD) % MOD;
        x = x * x % MOD;
    }
    // 二项式反演：正好 k 个 = g[k] - C(k + 1, k) × g[k + 1] + C(k + 2, k) × g[k + 2] - ……
    ll ans = 0;
    for (int i = k; i <= n; i++) {
        ll cur = C(i, k) * g[i] % MOD;
        ans += (i - k) % 2 == 0 ? cur : MOD - cur;
    }
    cout << ans % MOD << "\n";
    return 0;
}
