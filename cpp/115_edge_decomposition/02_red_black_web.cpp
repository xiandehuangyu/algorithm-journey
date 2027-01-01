// 一棵有 n 个点的树，每条边有一个数，还有颜色，红的或者黑的。
// 一条路上，多的那种颜色，不超过少的那种的 2 倍，就是好的路。好的路得分是：路上的数全都乘起来。
// 所有好的路，得分再全都乘起来，对 10^9 + 7 取余数。从 x 到 y 和从 y 到 x 算一条。一条好的路也没有，就是 1。
// 对应原库：class187/Code02_Cobweb1.java、class187/Code02_Cobweb2.java
// 测试链接：https://www.luogu.com.cn/problem/CF833D
//
// 输入：第一行 n（2 到 10 万）；后面 n - 1 行，每行 x y w c：
//       一条边，上面的数是 w（1 到 10^9 + 6），c 是 0 就是红的，1 就是黑的
// 输出：答案
// 样例输入：
// 5
// 1 2 9 0
// 2 3 5 1
// 2 4 5 0
// 2 5 5 1
// 样例输出：
// 1265625

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 100005, MOD = 1e9 + 7;

struct Edge {
    int v, w, c;
};

struct Way {  // 从剪断的边，走到一个点
    int key;  // 一种颜色算 2，另一种算 -1，加起来
    ll mul;   // 路上的数乘起来
};

int n, m;
vector<Edge> g[N];
int e[N * 2][3];
int to[N * 4], w[N * 4], c[N * 4], cnt = 2;
bool cut[N * 2];
int q[N * 2], fa[N * 2], from[N * 2], siz[N * 2];
int num[2][N * 2];  // num[0][u]：走到 u，路上有几条红的。num[1][u]：几条黑的
ll mul[N * 2];
ll all = 1, bad = 1;  // 所有的路乘起来；坏的路乘起来

ll power(ll x, ll k) {
    ll res = 1;
    for (; k; k >>= 1, x = x * x % MOD)
        if (k & 1) res = res * x % MOD;
    return res;
}

void link(int a, int b, int x, int y) {
    *find(e[a], e[a] + 3, 0) = cnt, to[cnt] = b, w[cnt] = x, c[cnt++] = y;
    *find(e[b], e[b] + 3, 0) = cnt, to[cnt] = a, w[cnt] = x, c[cnt++] = y;
}

void rebuild() {
    int len = 0;
    q[len++] = 1, m = n;
    for (int i = 0; i < len; i++) {
        int u = q[i], last = u, k = 0, kids = g[u].size() - (u != 1);
        for (auto [v, x, y] : g[u]) {
            if (v == fa[u]) continue;
            fa[v] = u, q[len++] = v;
            if (k > 0 && k < kids - 1) {
                link(last, ++m, 1, 2);  // 和替身中间的边，乘 1，颜色是 2：不是红的，也不是黑的
                last = m;
            }
            link(last, v, x, y), k++;
        }
    }
    for (int i = len - 1; i > 0; i--) {  // 顺便算好所有的路：每条边，有几条路要走过它
        int u = q[i];
        siz[u]++, siz[fa[u]] += siz[u];
        for (auto [v, x, y] : g[u])
            if (v == fa[u]) all = all * power(x, (ll)siz[u] * (n - siz[u])) % MOD;
    }
}

int walk(int s, int i) {  // 从 s 走遍这一块。i 不是 0，就先走过第 i 条边
    int len = 0;
    q[len++] = s, fa[s] = 0, mul[s] = i ? w[i] : 1;
    num[0][s] = i && c[i] == 0, num[1][s] = i && c[i] == 1;
    for (int p = 0; p < len; p++) {
        int u = q[p];
        siz[u] = 1;
        for (int j : e[u]) {
            int v = to[j];
            if (cut[j >> 1] || v == fa[u]) continue;
            fa[v] = u, from[v] = j, mul[v] = mul[u] * w[j] % MOD;
            for (int t = 0; t < 2; t++) num[t][v] = num[t][u] + (c[j] == t);
            q[len++] = v;
        }
    }
    return len;
}

int pick(int s) {
    int len = walk(s, 0), best = 0, big = len;
    for (int i = len - 1; i > 0; i--) {
        int u = q[i], now = max(siz[u], len - siz[u]);
        if (now < big) big = now, best = from[u];
        siz[fa[u]] += siz[u];
    }
    return best;
}

// a 里挑一个，b 里挑一个，key 加起来小于 0 的，就是坏的，全都乘到 bad 里
void match(vector<Way>& a, vector<Way>& b) {
    auto small = [](const Way& x, const Way& y) { return x.key < y.key; };
    sort(a.begin(), a.end(), small);
    sort(b.begin(), b.end(), small);
    vector<ll> pre(a.size() + 1, 1);  // pre[k]：a 里最小的 k 个，乘起来
    for (size_t k = 0; k < a.size(); k++) pre[k + 1] = pre[k] * a[k].mul % MOD;
    size_t k = a.size();
    for (auto& x : b) {  // x.key 越来越大，a 里能配的只会越来越少
        while (k && a[k - 1].key + x.key >= 0) k--;
        bad = bad * pre[k] % MOD * power(x.mul, k) % MOD;  // x 配了 k 次，自己也要乘 k 次
    }
}

void solve(int s) {
    int i = pick(s);
    if (!i) return;
    cut[i >> 1] = true;
    vector<Way> side[2][2];  // side[t][k]：第 k 边，颜色 t 算 2，另一种算 -1
    for (int k = 0; k < 2; k++) {
        int len = walk(to[i ^ k], k ? i : 0);
        for (int j = 0; j < len; j++) {
            int u = q[j];
            if (u > n) continue;  // 路的两头，要是真的点
            for (int t = 0; t < 2; t++) side[t][k].push_back({num[t][u] * 2 - num[!t][u], mul[u]});
        }
    }
    for (int t = 0; t < 2; t++) match(side[t][0], side[t][1]);
    solve(to[i]), solve(to[i ^ 1]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y, a, b;
        cin >> x >> y >> a >> b;
        g[x].push_back({y, a, b});
        g[y].push_back({x, a, b});
    }
    cut[0] = true;
    rebuild();
    solve(1);
    cout << all * power(bad, MOD - 2) % MOD << "\n";  // 除以 bad，就是乘上它的逆元
    return 0;
}
