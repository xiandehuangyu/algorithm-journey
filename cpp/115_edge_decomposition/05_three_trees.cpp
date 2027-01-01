// 三棵树，都有 n 个点，每条边有长度，不会是负的。挑两个不一样的点 x 和 y，在三棵树上各有多远，加起来。最大是几？
// 对应原库：class187/Code05_Passage1.java、class187/Code05_Passage2.java
// 测试链接：https://www.luogu.com.cn/problem/P4220
//
// 输入：第一行 n（2 到 10 万）；后面 n - 1 行，每行 x y w，是第一棵树的一条边，长 w（最大 10^12）；
//       再 n - 1 行，是第二棵树的；再 n - 1 行，是第三棵树的
// 输出：最大的数
// 样例输入：
// 5
// 1 2 2
// 1 3 0
// 1 4 1
// 4 5 7
// 1 2 0
// 2 3 1
// 2 4 1
// 2 5 3
// 1 5 2
// 2 3 8
// 3 4 5
// 4 5 1
// 样例输出：
// 27

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 100005, M = 2600000, LOG = 17;

struct End {  // 一个点，挂在第三棵树上
    int x;
    ll up;  // 它到剪断的那条边有多远，再加上 d[1][x]
};

struct Node {   // 边分树上的一格，管着切出来的一块
    int ch[2];  // 剪断一条边以后的两半
    End a, b;   // 这一块里放进来的点，最远的两个
    ll len;     // 它们隔多远
};

int n, m;
vector<pair<int, ll>> g[3][N];  // 题目给的三棵树
int e[N * 2][3];
int to[N * 4], cnt = 2;
ll w[N * 4];
bool cut[N * 2];
int q[N * 2], fa[N * 2], from[N * 2], siz[N * 2];
ll dis[N * 2];
ll d[3][N];                     // 三棵树上，1 到每个点有多远
int dfn[N], at[N], mn[LOG][N];  // 第三棵树的最近公共祖先，第 114 章的题目 2
Node t[M];
int tot;
int root[N];  // root[u]：第二棵树上，u 的子树里的点，都放在这棵边分树里。一开始只有 u 自己
int now[N];   // 切的时候用：u 的那条路，写到哪一格了
ll ans;

void spread(int k) {  // 从 1 走遍第 k 棵树，算好 d[k]
    int len = 0;
    q[len++] = 1, fa[1] = 0;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        for (auto [v, c] : g[k][u])
            if (v != fa[u]) fa[v] = u, d[k][v] = d[k][u] + c, q[len++] = v;
    }
}

void build() {  // spread(2) 以后用，fa 是第三棵树的
    vector<int> st = {1};
    int k = 0;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        dfn[u] = ++k, at[k] = u, mn[0][k] = dfn[fa[u]];
        for (auto [v, c] : g[2][u])
            if (v != fa[u]) st.push_back(v);
    }
    for (int p = 1; (1 << p) <= n; p++)
        for (int i = 1; i + (1 << p) - 1 <= n; i++)
            mn[p][i] = min(mn[p - 1][i], mn[p - 1][i + (1 << (p - 1))]);
}

ll apart(End a, End b) {  // 把 a 和 b 挂到第三棵树上，隔多远。a 和 b 来自两棵边分树，一定不是同一个点
    int l = dfn[a.x], r = dfn[b.x];
    if (l > r) swap(l, r);
    l++;
    int p = __lg(r - l + 1);
    int c = at[min(mn[p][l], mn[p][r - (1 << p) + 1])];
    return a.up + b.up + d[2][a.x] + d[2][b.x] - d[2][c] * 2;
}

void link(int x, int y, ll c) {
    *find(e[x], e[x] + 3, 0) = cnt, to[cnt] = y, w[cnt++] = c;
    *find(e[y], e[y] + 3, 0) = cnt, to[cnt] = x, w[cnt++] = c;
}

void rebuild() {  // spread(0) 以后用，fa 和 q 都是第一棵树的
    m = n;
    for (int i = 0; i < n; i++) {
        int u = q[i], last = u, k = 0, kids = g[0][u].size() - (u != 1);
        for (auto [v, c] : g[0][u]) {
            if (v == fa[u]) continue;
            if (k > 0 && k < kids - 1) {
                link(last, ++m, 0);
                last = m;
            }
            link(last, v, c), k++;
        }
    }
}

int walk(int s, ll c) {
    int len = 0;
    q[len++] = s, fa[s] = 0, dis[s] = c;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (int j : e[u]) {
            int v = to[j];
            if (cut[j >> 1] || v == fa[u]) continue;
            fa[v] = u, from[v] = j, dis[v] = dis[u] + w[j];
            q[len++] = v;
        }
    }
    return len;
}

int pick(int s) {
    int len = walk(s, 0), best = 0, big = len;
    for (int i = len - 1; i > 0; i--) {
        int u = q[i], x = max(siz[u], len - siz[u]);
        if (x < big) big = x, best = from[u];
        siz[fa[u]] += siz[u];
    }
    return best;
}

void solve(int s) {
    int i = pick(s);
    if (!i) return;
    cut[i >> 1] = true;
    for (int k = 0; k < 2; k++) {
        int len = walk(to[i ^ k], k ? w[i] : 0);
        for (int j = 0; j < len; j++) {
            int u = q[j];
            if (u > n) continue;
            End x = {u, dis[u] + d[1][u]};
            t[++tot] = {{0, 0}, x, x, 0};  // u 在第 k 边，路往下多写一格
            t[now[u]].ch[k] = tot;
            now[u] = tot;
        }
    }
    solve(to[i]), solve(to[i ^ 1]);
}

// 把 y 并到 x 里。x 里挑一个，y 里挑一个，它们在第二棵树上的最近公共祖先是同一个点，c 是它的 d[1] 的 2 倍
int merge(int x, int y, ll c) {
    if (!x || !y) return x + y;
    for (int k = 0; k < 2; k++) {
        int l = t[x].ch[k], r = t[y].ch[!k];
        if (!l || !r) continue;
        for (End a : {t[l].a, t[l].b})
            for (End b : {t[r].a, t[r].b}) ans = max(ans, apart(a, b) - c);
    }
    Node best = t[x].len >= t[y].len ? t[x] : t[y];
    for (End a : {t[x].a, t[x].b})
        for (End b : {t[y].a, t[y].b}) {
            ll len = apart(a, b);
            if (len > best.len) best.a = a, best.b = b, best.len = len;
        }
    for (int k = 0; k < 2; k++) best.ch[k] = merge(t[x].ch[k], t[y].ch[k], c);
    t[x] = best;
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int k = 0; k < 3; k++)
        for (int i = 1; i < n; i++) {
            int x, y;
            ll c;
            cin >> x >> y >> c;
            g[k][x].push_back({y, c});
            g[k][y].push_back({x, c});
        }
    cut[0] = true;
    spread(1);  // 切的时候，要用 d[1]
    spread(2), build();
    spread(0), rebuild();
    for (int i = 1; i <= n; i++) t[++tot] = {{0, 0}, {i, 0}, {i, 0}, 0}, root[i] = now[i] = tot;
    solve(1);
    spread(1);                         // 切的时候，fa 和 q 都用过了，再走一遍
    for (int i = n - 1; i > 0; i--) {  // 从下往上，把每个点并到它的父亲那里
        int u = q[i], p = fa[u];
        root[p] = merge(root[p], root[u], d[1][p] * 2);
    }
    cout << ans << "\n";
    return 0;
}
