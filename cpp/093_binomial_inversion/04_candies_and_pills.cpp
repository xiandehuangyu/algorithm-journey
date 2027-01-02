// n 个糖果，n 个药片，每个都有一个能量，都不一样。两两配对，要求"糖果大的"比"药片大的"正好多 k 对，有几种配法？
// 打印除以 10^9 + 9 的余数
// 对应原库：class145/Code04_NothingFear.java
// 测试链接：https://www.luogu.com.cn/problem/P4859
//
// 输入：第一行 n k（n 最大 2000，k 从 0 到 n）；第二行 n 个糖果；第三行 n 个药片（能量最大 10^9）
// 输出：几种配法
// 样例输入：
// 4 2
// 5 35 15 45
// 40 20 10 30
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 9;  // 注意，是 9，不是 7
const int N = 2005;

ll fac[N], inv[N];
int n, k;
int a[N], b[N];
ll dp[N];  // dp[j]：看过的糖果里，挑了 j 个，都配上了比它小的药片，有几种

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
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];
    // 糖果大的 x 对，药片大的 n - x 对，x - (n - x) = k，所以 x = (n + k) / 2，除不尽就是 0 种
    if ((n + k) % 2 != 0) {
        cout << 0 << "\n";
        return 0;
    }
    k = (n + k) / 2;  // 从这里开始，k 是糖果大的正好几对

    fac[0] = 1;
    for (int i = 1; i <= n; i++) fac[i] = fac[i - 1] * i % MOD;
    inv[n] = power(fac[n], MOD - 2);
    for (int i = n; i >= 1; i--) inv[i - 1] = inv[i] * i % MOD;

    // 从小到大看糖果：前面挑过的糖果更小，它们用掉的药片，一定也比现在这个糖果小
    // 所以现在能选的药片 = 比它小的药片 - 已经挑了几个
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n + 1);
    dp[0] = 1;
    for (int i = 1, small = 0; i <= n; i++) {
        while (small < n && b[small + 1] < a[i]) small++;  // small：比 a[i] 小的药片有几个
        // 从大到小，这样 dp[j - 1] 还是前 i - 1 个糖果的
        for (int j = min(i, small); j >= 1; j--) dp[j] = (dp[j] + dp[j - 1] * (small - j + 1)) % MOD;
    }
    // 先挑 i 对，剩下的 n - i 对随便配：dp[i] × (n - i)!。再反演
    ll ans = 0;
    for (int i = k; i <= n; i++) {
        ll cur = C(i, k) * dp[i] % MOD * fac[n - i] % MOD;
        ans += (i - k) % 2 == 0 ? cur : MOD - cur;
    }
    cout << ans % MOD << "\n";
    return 0;
}
