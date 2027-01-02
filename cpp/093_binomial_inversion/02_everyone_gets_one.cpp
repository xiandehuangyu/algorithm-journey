// m 种特产，第 j 种有 a[j] 个，一样的分不清。全部分给 n 个同学，每个人至少拿到一个，有几种分法？
// 打印除以 10^9 + 7 的余数
// 对应原库：class145/Code03_DistributeSpecialties.java
// 测试链接：https://www.luogu.com.cn/problem/P5505
//
// 输入：第一行 n m（最大 1000）；第二行 m 个数，每种有几个（最大 1000）
// 输出：几种分法
// 样例输入：
// 5 4
// 1 3 3 5
// 样例输出：
// 384835

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;
const int N = 2000;  // 最大用到 a[j] + 人数 - 1，不会超过 2000

ll fac[N + 1], inv[N + 1];  // 阶乘，阶乘的逆元
int n, m;
int a[1005];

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

// x 个一样的东西，分给 p 个人，可以有人没有
ll share(int x, int p) {
    if (p == 0) return x == 0;  // 一个人都没有，只有没东西的时候，才算 1 种
    return C(x + p - 1, p - 1);
}

// 先挑 i 个人，一定什么都没有。每一种特产，随便分给剩下的 n - i 个人
ll pick(int i) {
    ll ans = C(n, i);
    for (int j = 1; j <= m; j++) ans = ans * share(a[j], n - i) % MOD;
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    fac[0] = 1;
    for (int i = 1; i <= N; i++) fac[i] = fac[i - 1] * i % MOD;
    inv[N] = power(fac[N], MOD - 2);
    for (int i = N; i >= 1; i--) inv[i - 1] = inv[i] * i % MOD;

    cin >> n >> m;
    for (int j = 1; j <= m; j++) cin >> a[j];
    ll ans = 0;
    // 正好 0 个人没拿到：i 是双数的加，单数的减
    for (int i = 0; i <= n; i++) {
        ll g = pick(i);
        ans += i % 2 == 0 ? g : MOD - g;
    }
    cout << ans % MOD << "\n";
    return 0;
}
