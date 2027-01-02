// 一个仙人掌，边有长短，两个点之间可能有两条边。q 次问：给 k 个点，挑两个，走最短的路，最远隔多远？
// 可以挑同一个点，那就是 0
// 对应原库：class200/Code07_MaximumOfShortestPath1.java、class200/Code07_MaximumOfShortestPath2.java
// 测试链接：https://uoj.ac/problem/87
//
// 输入：第一行 n（最大 30 万）、m；后面 m 行，每行 u v w，是一条长 w 的边
//       再一行 q；后面 q 行，每行先是 k，再是 k 个点。所有的 k 加起来最大 30 万
// 输出：q 行，每行一个数
// 样例输入：
// 9 10
// 1 2 2
// 2 3 1
// 3 4 3
// 4 5 1
// 5 1 4
// 2 8 5
// 4 6 1
// 6 7 2
// 7 4 4
// 7 9 2
// 3
// 4 8 5 9 6
// 2 6 7
// 1 5
// 样例输出：
// 14
// 2
// 0

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 300005;

int n, m, q;
struct Edge {
    int v, w, id;
};
vector<Edge> g[N];
int fa[N], w[N], dfn[N], cur[N];
int from[N];  // 从父亲走到 x，走的是第几条边
vector<int> order;
int on[N], cnt;
ll pos[N], all[N];  // 顺着环走到 x，多远；一圈多长

void find_rings() {
    vector<int> path = {1};
    order = {1};
    dfn[1] = 1;
    while (!path.empty()) {
        int u = path.back();
        if (cur[u] == (int)g[u].size()) {
            path.pop_back();
            continue;
        }
        Edge e = g[u][cur[u]++];
        int v = e.v;
        if (!dfn[v]) {
            fa[v] = u, w[v] = e.w, from[v] = e.id;
            order.push_back(v);
            dfn[v] = order.size();
            path.push_back(v);
        } else if (e.id != from[u] && dfn[v] < dfn[u]) {  // 两个点之间可能有两条边，所以看边的编号
            ll d = e.w;
            cnt++;
            for (int x = u; x != v; x = fa[x]) on[x] = cnt, pos[x] = d, d += w[x];
            all[cnt] = d;
        }
    }
}

int up[N * 2], dep[N * 2], sz[N * 2], son[N * 2], top[N * 2];
ll dist[N * 2];
int id[N * 2], nxt[N * 2];  // 圆方树上的 dfn；下面的点，该排到几号了
vector<int> seq;

void build() {  // 和题目 6 一样，多了最后的编号
    for (int x : order) {
        int p = fa[x];
        if (on[x]) {
            p = n + on[x];
            if (!up[p]) up[p] = fa[x], dist[p] = dist[fa[x]], seq.push_back(p);
            dist[x] = dist[p] + min(pos[x], all[on[x]] - pos[x]);
        } else {
            dist[x] = dist[p] + w[x];
        }
        up[x] = p;
        seq.push_back(x);
    }
    for (int i = (int)seq.size() - 1; i >= 0; i--) {
        int x = seq[i], p = up[x];
        sz[x]++, sz[p] += sz[x];
        if (sz[x] > sz[son[p]]) son[p] = x;
    }
    nxt[0] = 1;
    for (int x : seq) {
        int p = up[x];
        dep[x] = dep[p] + 1;
        top[x] = p && x == son[p] ? top[p] : x;
        // 一棵子树连着排。同一个环上的点，在 seq 里是从上往下的，所以编号也是顺着环排的
        id[x] = nxt[p], nxt[p] += sz[x];
        nxt[x] = id[x] + 1;
    }
}

int lca(int a, int b) {
    while (top[a] != top[b]) {
        if (dep[top[a]] < dep[top[b]]) swap(a, b);
        a = up[top[a]];
    }
    return dep[a] < dep[b] ? a : b;
}

int below(int x, int p) {  // p 在 x 的上面。从 x 往上走，走到 p 之前，最后一个点是谁
    int last = 0;
    while (top[x] != top[p]) last = top[x], x = up[last];
    return x == p ? last : son[p];
}

int t[N * 2], len, par[N * 2];  // 虚树上的点，按编号从小到大；在虚树上，上面是谁
ll h[N * 2];                    // 从 x 往下走，最远的关键点有多远
vector<pair<ll, ll>> c[N];      // 每个环上，下面有关键点的那些点：在环上的位置，往下最远多远
int que[N * 2];
ll ans;

bool before(int a, int b) { return id[a] < id[b]; }

void make_tree() {  // 和第 111 章一样
    sort(t + 1, t + len + 1, before);
    int k = len;
    for (int i = 1; i < k; i++) t[++len] = lca(t[i], t[i + 1]);
    sort(t + 1, t + len + 1, before);
    len = unique(t + 1, t + len + 1) - t - 1;
    for (int i = 2; i <= len; i++) par[t[i]] = lca(t[i - 1], t[i]);
}

void around(int p) {  // 绕着环走一圈，和题目 5 一样，只是环上只留下有用的点
    auto &b = c[p - n];
    ll L = all[p - n];
    int k = b.size(), l = 0, r = 0;
    for (int i = 0; i < k; i++) {
        h[p] = max(h[p], b[i].second + min(b[i].first, L - b[i].first));  // 从环最上面的点，走短的那一边
        b.push_back({b[i].first + L, b[i].second});                       // 抄第二遍
    }
    for (int i = 0; i < 2 * k; i++) {
        while (l < r && (b[i].first - b[que[l]].first) * 2 > L) l++;
        if (l < r) ans = max(ans, b[i].second + b[i].first + b[que[l]].second - b[que[l]].first);
        while (l < r && b[que[r - 1]].second - b[que[r - 1]].first <= b[i].second - b[i].first) r--;
        que[r++] = i;
    }
    b.clear();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int u, v, l;
        cin >> u >> v >> l;
        g[u].push_back({v, l, i});
        g[v].push_back({u, l, i});
    }
    find_rings();
    build();
    cin >> q;
    while (q--) {
        cin >> len;
        for (int i = 1; i <= len; i++) cin >> t[i];
        make_tree();
        ans = 0;
        for (int i = len; i >= 1; i--) {  // 编号大的先算，就是从下往上
            int x = t[i], p = par[x];
            if (x > n) around(x);  // 环上的点都收集好了
            if (i > 1 && p <= n) {
                ll d = dist[x] - dist[p] + h[x];
                ans = max(ans, h[p] + d);
                h[p] = max(h[p], d);
            } else if (i > 1) {  // 上面是方点：要知道是从环上的哪个点走进去的
                int a = below(x, p);
                c[p - n].push_back({pos[a], dist[x] - dist[a] + h[x]});
            }
            h[x] = 0;  // 用完就清空，下一次还要用
        }
        cout << ans << "\n";
    }
    return 0;
}
