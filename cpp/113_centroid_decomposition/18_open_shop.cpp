// n 个人住在一棵树上，每个点住一个，边有长度，每个人有年龄。
// 问 m 次：年龄在 l 到 r 之间的人，都走到 u，一共要走多远？
// 对应原库：class185/Code05_OpenStore1.java、class185/Code05_OpenStore2.java
// 测试链接：https://www.luogu.com.cn/problem/P3241
//
// 输入：第一行 n m A（n 最大 15 万，m 最大 20 万，A 最大 10^9）；第二行 n 个年龄，都比 A 小；
//       后面 n - 1 行，每行 x y w（w 最大 1000）；再 m 行，每行 u a b。
//       l 和 r 是 (a + 上一次的答案) % A 和 (b + 上一次的答案) % A，小的是 l，大的是 r。第一次，上一次的答案当成 0
// 输出：每次问一行
// 样例输入：
// 10 10 10
// 0 0 7 2 1 4 7 7 7 9
// 1 2 270
// 2 3 217
// 1 4 326
// 2 5 361
// 4 6 116
// 3 7 38
// 1 8 800
// 6 9 210
// 7 10 278
// 8 9 8
// 2 8 0
// 9 3 1
// 8 0 8
// 4 2 7
// 9 7 3
// 4 7 0
// 2 2 7
// 3 2 1
// 2 3 4
// 样例输出：
// 1603
// 957
// 7161
// 9466
// 3232
// 5223
// 1879
// 1669
// 1282
// 0

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 150005, LOG = 19;

int n, m, A, age[N];
int siz[N], fa[N], q[N];
bool del[N];
vector<pair<int, int>> g[N];
int up[N], lev[N], dis[LOG][N];
vector<int> ages[N];         // c 这一块里的人，年龄从小到大
vector<ll> all[N], part[N];  // 最前面的 i 个人，全都走到 c，一共多远；全都走到 up[c]，一共多远

int walk(int s, int k) {
    int len = 0;
    q[len++] = s, fa[s] = 0, dis[k][s] = 0;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (auto [v, w] : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, dis[k][v] = dis[k][u] + w;
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s, int k) {
    int len = walk(s, k);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

void build(int s, int p, int k) {
    int c = centroid(s, k);
    up[c] = p, lev[c] = k;
    int len = walk(c, k);
    ages[c].reserve(len), all[c].reserve(len + 1), part[c].reserve(len + 1);  // 正好这么大，不多占地方
    all[c].push_back(0), part[c].push_back(0);
    del[c] = true;
    for (auto [v, w] : g[c])
        if (!del[v]) build(v, c, k + 1);
}

ll ask(int x, int l, int r) {
    ll res = 0, cnt = 0, sum = 0;  // cnt 和 sum：下面那一块里，年龄合适的有几个，都走到 c 一共多远
    for (int c = x; c; c = up[c]) {
        ll d = dis[lev[c]][x];
        int i = lower_bound(ages[c].begin(), ages[c].end(), l) - ages[c].begin();
        int j = upper_bound(ages[c].begin(), ages[c].end(), r) - ages[c].begin();
        res += all[c][j] - all[c][i] + (j - i) * d;  // 这一块里的，都先走到 c，再走到 x
        res -= sum + cnt * d;                        // 和 x 在同一边的，不用走到 c，减掉
        cnt = j - i, sum = part[c][j] - part[c][i];
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> A;
    for (int i = 1; i <= n; i++) cin >> age[i];
    for (int i = 1; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    build(1, 0, 1);
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    sort(p.begin(), p.end(), [](int x, int y) { return age[x] < age[y]; });
    // 从年轻的开始，一个一个地写进本子。所以每个本子里，本来就是排好的，不用每个再排一次
    for (int u : p)
        for (int c = u; c; c = up[c]) {
            ages[c].push_back(age[u]);
            all[c].push_back(all[c].back() + dis[lev[c]][u]);
            // 最上面的重心没有上一层，放 0 就行
            part[c].push_back(part[c].back() + (up[c] ? dis[lev[c] - 1][u] : 0));
        }
    ll last = 0;
    while (m--) {
        int u, a, b;
        cin >> u >> a >> b;
        int l = (a + last) % A, r = (b + last) % A;
        if (l > r) swap(l, r);
        last = ask(u, l, r);
        cout << last << "\n";
    }
    return 0;
}
