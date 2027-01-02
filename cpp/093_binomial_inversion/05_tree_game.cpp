// 一棵树，n 个点，根是 1，一半的点是甲的，一半是乙的。每一局，两个人各选一个自己没选过的点：
// 一个点在另一个点的子树里，这一局就分出了胜负，不然是平局。一共 n/2 局，所有的点都选完。
// 对 k = 0 到 n/2，正好有 k 局分出胜负的，有几种选法（只看谁和谁配成一对）？打印除以 998244353 的余数
// 对应原库：class145/Code05_Game1.java、class145/Code05_Game2.java
// 测试链接：https://www.luogu.com.cn/problem/P6478
//
// 输入：第一行 n（最大 5000，双数）；第二行 n 个 0 或者 1，0 是甲的点，1 是乙的点；接着 n - 1 行，每行一条边
// 输出：n/2 + 1 行，k = 0 到 n/2 的答案
// 样例输入：
// 8
// 10010011
// 1 2
// 1 3
// 2 4
// 2 5
// 5 6
// 3 7
// 3 8
// 样例输出：
// 0
// 10
// 10
// 4
// 0

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 998244353;
const int N = 5005;

ll fac[N], inv[N];
int n, m;
string s;
vector<int> e[N];
int fa[N];
int cnt[N][2];     // cnt[u][0]、cnt[u][1]：u 的子树里，甲、乙各有几个点
vector<ll> dp[N];  // dp[u][i]：u 的子树里，先挑 i 对，每一对都分出胜负，有几种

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

// 把孩子 v 合到 u 里：u 这边挑 i 对，v 那边挑 j 对，一共 i + j 对。空的就不用乘了
void join(int u, int v) {
    vector<ll> c(dp[u].size() + dp[v].size() - 1);
    for (int i = 0; i < (int)dp[u].size(); i++)
        for (int j = 0; j < (int)dp[v].size(); j++) c[i + j] = (c[i + j] + dp[u][i] * dp[v][j]) % MOD;
    dp[u] = c;
    dp[v].clear();
    dp[v].shrink_to_fit();  // 用完就还回去，省空间
    cnt[u][0] += cnt[v][0];
    cnt[u][1] += cnt[v][1];
}

// 孩子都合完了，再看 u 自己要不要当上面的那个点
void useSelf(int u) {
    int me = s[u - 1] - '0';
    int num = cnt[u][1 - me];  // 子树里，对手有几个点
    int most = min(cnt[u][0], cnt[u][1]);
    dp[u].resize(most + 1);  // 最多挑这么多对
    // 已经挑了 i - 1 对，每一对都用掉了对手的一个点，所以还剩 num - (i - 1) 个可以选
    for (int i = most; i >= 1; i--) dp[u][i] = (dp[u][i] + dp[u][i - 1] * (num - i + 1)) % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> s;
    m = n / 2;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    // 一层一层地排好，倒过来做，孩子一定在父亲前面
    vector<int> q = {1};
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (int v : e[u])
            if (v != fa[u]) {
                fa[v] = u;
                q.push_back(v);
            }
    }
    for (int u = 1; u <= n; u++) {
        dp[u] = {1};
        cnt[u][s[u - 1] - '0'] = 1;
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = q[i];
        useSelf(u);  // 轮到 u 的时候，它的孩子都已经合进来了
        if (fa[u] != 0) join(fa[u], u);
    }

    fac[0] = 1;
    for (int i = 1; i <= m; i++) fac[i] = fac[i - 1] * i % MOD;
    inv[m] = power(fac[m], MOD - 2);
    for (int i = m; i >= 1; i--) inv[i - 1] = inv[i] * i % MOD;
    for (int k = 0; k <= m; k++) {
        ll ans = 0;
        for (int i = k; i <= m; i++) {
            ll cur = C(i, k) * dp[1][i] % MOD * fac[m - i] % MOD;  // 剩下的 m - i 对，随便配
            ans += (i - k) % 2 == 0 ? cur : MOD - cur;
        }
        cout << ans % MOD << "\n";
    }
    return 0;
}
