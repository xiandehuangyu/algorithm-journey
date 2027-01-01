// 两棵树，都有 n 个点，都把 1 当成根，每条边有长度，可能是负的。
// d1(x) 是第一棵树上，根到 x 有多远；d2(x) 是第二棵树上的。p1、p2 是 x 和 y 在两棵树上的最近公共祖先。
// 挑两个点 x 和 y，可以是同一个，让 d1(x) + d1(y) - d1(p1) - d2(p2) 最大。最大是几？
// 对应原库：class187/Code04_ViolentWriting1.java、class187/Code04_ViolentWriting2.java
// 测试链接：https://www.luogu.com.cn/problem/P4565
//
// 输入：第一行 n（最大 366666）；后面 n - 1 行，每行 x y w，是第一棵树的一条边，
//       长 w（最大差不多 20 亿，可能是负的）；再 n - 1 行，是第二棵树的
// 输出：最大的数
// 样例输入：
// 6
// 1 2 2
// 1 3 0
// 2 4 1
// 2 5 -7
// 3 6 0
// 1 2 -1
// 2 3 -1
// 2 5 3
// 2 6 -2
// 3 4 8
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 366670, M = 10000000;
const ll INF = 1e18;

struct Node {   // 边分树上的一格，管着切出来的一块
    int ch[2];  // 剪断一条边以后的两半
    ll far;     // 这一块里放进来的点，到上面剪断的那条边有多远，再加上 d1，最大是几
};

int n, m;
vector<pair<int, int>> g[2][N];  // 题目给的两棵树
int e[N * 2][3];
int to[N * 4], w[N * 4], cnt = 2;
bool cut[N * 2];
int q[N * 2], fa[N * 2], from[N * 2], siz[N * 2];
ll dis[N * 2];
ll d[2][N];  // 两棵树上，根到每个点有多远
Node t[M];
int tot;
int root[N];  // root[u]：第二棵树上，u 的子树里的点，都放在这棵边分树里。一开始只有 u 自己
int now[N];   // 切的时候用：u 的那条路，写到哪一格了
ll ans;       // 两个都挑 1，就是 0，所以答案不会比 0 小

void spread(int k) {  // 从 1 走遍第 k 棵树，算好 d[k]
    int len = 0;
    q[len++] = 1, fa[1] = 0;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        for (auto [v, c] : g[k][u])
            if (v != fa[u]) fa[v] = u, d[k][v] = d[k][u] + c, q[len++] = v;
    }
}

void link(int x, int y, int c) {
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

int walk(int s, int c) {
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
            t[++tot] = {{0, 0}, dis[u] + d[0][u]};  // u 在第 k 边，路往下多写一格
            t[now[u]].ch[k] = tot;
            now[u] = tot;
        }
    }
    solve(to[i]), solve(to[i ^ 1]);
}

// 把 b 并到 a 里。a 里挑一个，b 里挑一个，它们在第二棵树上的最近公共祖先是同一个点，c 是它的 d2 的 2 倍
int merge(int a, int b, ll c) {
    if (!a || !b) return a + b;
    // 一个在这一边，一个在那一边，第一次就是在这里被切开的。空的那一格是 0 号，far 是负的无穷大
    for (int k = 0; k < 2; k++) ans = max(ans, t[t[a].ch[k]].far + t[t[b].ch[!k]].far - c);
    t[a].far = max(t[a].far, t[b].far);
    for (int k = 0; k < 2; k++) t[a].ch[k] = merge(t[a].ch[k], t[b].ch[k], c);
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int k = 0; k < 2; k++)
        for (int i = 1; i < n; i++) {
            int x, y, c;
            cin >> x >> y >> c;
            g[k][x].push_back({y, c});
            g[k][y].push_back({x, c});
        }
    cut[0] = true, t[0].far = -INF;
    spread(0), rebuild();
    for (int i = 1; i <= n; i++) t[++tot] = {{0, 0}, 0}, root[i] = now[i] = tot;
    solve(1);
    spread(1);
    for (int i = 1; i <= n; i++) ans = max(ans, (d[0][i] - d[1][i]) * 2);  // x 和 y 是同一个点
    // 从下往上，把每个点并到它的父亲那里
    for (int i = n - 1; i > 0; i--) {
        int u = q[i], p = fa[u];
        root[p] = merge(root[p], root[u], d[1][p] * 2);
    }
    cout << ans / 2 << "\n";
    return 0;
}
