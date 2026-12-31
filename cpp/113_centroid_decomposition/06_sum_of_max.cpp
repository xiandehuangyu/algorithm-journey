// 一棵有 n 个点的树，边上有数。所有 L 条边到 R 条边的路，每条路取上面最大的数，一共加起来是多少？
// 从 x 走到 y，和从 y 走到 x，算两条路。
// 对应原库：class183/Code06_Maschera1.java、class183/Code06_Maschera2.java
// 测试链接：https://www.luogu.com.cn/problem/P5351
//
// 输入：第一行 n L R（n 最大 10 万，1 <= L <= R <= n - 1）；后面 n - 1 行，每行 x y w，w 在 1 到 10 万之间
// 输出：加起来是多少
// 样例输入：
// 5 2 3
// 1 2 2
// 2 3 2
// 3 4 4
// 4 5 5
// 样例输出：
// 40

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 100005;

int n, L, R;
ll ans;
int siz[N], fa[N], q[N];
int mx[N], dep[N];  // 从 c 走过来，路上最大的数，走了几条边
bool del[N];
vector<pair<int, int>> g[N];
int tr[N];  // 树状数组，下标是走了几条边，里面是有几个点

void add(int e, int x) {
    for (int i = e + 1; i <= n; i += i & -i) tr[i] += x;
}

int count(int e) {  // 不超过 e 条边的，有几个点。e 是负数，就是 0 个
    int res = 0;
    for (int i = e + 1; i > 0; i -= i & -i) res += tr[i];
    return res;
}

int walk(int s, int p, int m, int e) {
    int len = 0;
    q[len++] = s, fa[s] = p, mx[s] = m, dep[s] = e;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (auto [v, w] : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, mx[v] = max(mx[u], w), dep[v] = dep[u] + 1;
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s) {
    int len = walk(s, 0, 0, 0);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

// 从 s 走下去的点里，随便挑两个，边数加起来在 L 到 R 之间的，两边最大的数，全都加起来
ll total(int s, int p, int m, int e) {
    int len = walk(s, p, m, e);
    vector<pair<int, int>> a;  // 最大的数，几条边
    for (int i = 0; i < len; i++) a.push_back({mx[q[i]], dep[q[i]]});
    sort(a.begin(), a.end());
    ll res = 0;
    for (auto [x, y] : a) {
        // 从小到大放，所以前面放过的都不比 x 大。x 和前面的配，最大的一定是 x，数一数有几个就行
        res += (ll)x * (count(R - y) - count(L - y - 1));
        add(y, 1);
    }
    for (auto [x, y] : a) add(y, -1);  // 放过谁，就拿走谁
    return res;
}

void solve(int s) {
    int c = centroid(s);
    del[c] = true;
    ans += total(c, 0, 0, 0);
    for (auto [v, w] : g[c]) {
        if (del[v]) continue;
        ans -= total(v, c, w, 1);
        solve(v);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> L >> R;
    for (int i = 1; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    solve(1);
    cout << ans * 2 << "\n";
    return 0;
}
