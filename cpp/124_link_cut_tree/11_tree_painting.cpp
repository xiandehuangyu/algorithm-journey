// 一棵 n 个点的树，1 号点是根，开始每个点的颜色都不一样。一共 3 种操作
// 1 x：根到 x 的路上，所有点都染成一种从来没有用过的新颜色
// 2 x y：x 到 y 的路上，有几种不一样的颜色
// 3 x：在 x 的子树里挑一个点，让根到这个点的路上颜色最多，最多是几种
// 对应原库：class202/Code04_TreeDyeing1.java、class202/Code04_TreeDyeing2.java
// 测试链接：https://www.luogu.com.cn/problem/P3703
//
// 输入：第一行 n、m（最大都是 10^5）；后面 n-1 行，每行一条边；再后面 m 行，每行一个操作
// 输出：每个 2、3 操作，打印一行答案
// 样例输入：
// 5 6
// 1 2
// 2 3
// 3 4
// 3 5
// 2 4 5
// 3 3
// 1 4
// 2 4 5
// 1 5
// 2 4 5
// 样例输出：
// 3
// 4
// 2
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m;
vector<int> nb[N];  // 每个点的邻居

// 原来的树：树链剖分，给每个点编号，一棵子树的编号是连着的
int pa[N], dep[N], siz[N], son[N], top[N], dfn[N], at[N];

void prepare() {
    vector<int> order = {1};
    dep[1] = 1;
    for (int i = 0; i < n; i++) {
        int u = order[i];
        for (int v : nb[u])
            if (v != pa[u]) pa[v] = u, dep[v] = dep[u] + 1, order.push_back(v);
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], f = pa[u];
        siz[u]++;
        siz[f] += siz[u];
        if (siz[u] > siz[son[f]]) son[f] = u;
    }
    top[1] = dfn[1] = 1;
    for (int u : order) {
        at[dfn[u]] = u;
        int next = dfn[u] + 1;
        if (son[u]) top[son[u]] = top[u], dfn[son[u]] = next, next += siz[son[u]];
        for (int v : nb[u])
            if (v != pa[u] && v != son[u]) top[v] = v, dfn[v] = next, next += siz[v];
    }
}

int lca(int x, int y) {
    while (top[x] != top[y]) {
        if (dep[top[x]] < dep[top[y]]) swap(x, y);
        x = pa[top[x]];
    }
    return dep[x] < dep[y] ? x : y;
}

// 线段树：第 i 格放的是，根到编号 i 的点，路上有几种颜色。整段加，问最大
int mx[N << 2], add[N << 2];  // add 不往下放，问的时候一路加上

void build(int i, int l, int r) {
    if (l == r) {
        mx[i] = dep[at[l]];  // 开始颜色都不一样，有几个点就有几种
        return;
    }
    int mid = (l + r) / 2;
    build(i * 2, l, mid);
    build(i * 2 + 1, mid + 1, r);
    mx[i] = max(mx[i * 2], mx[i * 2 + 1]);
}

void change(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) {
        mx[i] += v;
        add[i] += v;
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) change(i * 2, l, mid, x, y, v);
    if (y > mid) change(i * 2 + 1, mid + 1, r, x, y, v);
    mx[i] = max(mx[i * 2], mx[i * 2 + 1]) + add[i];
}

int ask(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return mx[i];
    int mid = (l + r) / 2, ans = 0;
    if (x <= mid) ans = max(ans, ask(i * 2, l, mid, x, y));
    if (y > mid) ans = max(ans, ask(i * 2 + 1, mid + 1, r, x, y));
    return ans + add[i];
}

void subtree(int x, int v) { change(1, 1, n, dfn[x], dfn[x] + siz[x] - 1, v); }  // x 的子树都加 v
int kinds(int x) { return ask(1, 1, n, dfn[x], dfn[x]); }                        // 根到 x 有几种颜色

// LCT：一条实链，就是颜色一样的一段。根是定死的，没有翻的标记
int ch[N][2], fa[N];
int head[N];  // 以 x 为头的这棵辅助树里，最浅的点是谁

void up(int x) { head[x] = ch[x][0] ? head[ch[x][0]] : x; }

int side(int x) { return ch[fa[x]][1] == x; }
bool isTop(int x) { return ch[fa[x]][0] != x && ch[fa[x]][1] != x; }

void attach(int f, int k, int x) {
    ch[f][k] = x;
    if (x) fa[x] = f;
}

void rotate(int x) {
    int f = fa[x], g = fa[f], k = side(x);
    if (!isTop(f)) ch[g][side(f)] = x;
    fa[x] = g;
    attach(f, k, ch[x][!k]);
    attach(x, !k, f);
    up(f);
    up(x);
}

void splay(int x) {
    while (!isTop(x)) {
        int f = fa[x];
        if (!isTop(f)) rotate(side(x) == side(f) ? f : x);
        rotate(x);
    }
}

// 打通，就是染色：根到 x 变成一条实链，也就是一种颜色
void access(int x) {
    for (int y = 0; x; y = x, x = fa[x]) {
        splay(x);
        int r = ch[x][1];
        if (r) subtree(head[r], 1);   // 下面这一段和 x 断开，颜色不一样了，往下的点都多一种
        if (y) subtree(head[y], -1);  // 这一段和 x 接上，颜色一样了，往下的点都少一种
        ch[x][1] = y;
        up(x);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        nb[a].push_back(b);
        nb[b].push_back(a);
    }
    prepare();
    build(1, 1, n);
    for (int i = 1; i <= n; i++) {
        fa[i] = pa[i];  // 开始每个点自己一种颜色，自己是一条链
        head[i] = i;
    }
    while (m--) {
        int op, x, y;
        cin >> op >> x;
        if (op == 1) {
            access(x);
        } else if (op == 2) {
            cin >> y;
            cout << kinds(x) + kinds(y) - 2 * kinds(lca(x, y)) + 1 << "\n";
        } else {
            cout << ask(1, 1, n, dfn[x], dfn[x] + siz[x] - 1) << "\n";
        }
    }
    return 0;
}
