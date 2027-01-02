// n 个点、m 条边的图，每条边有 a、b 两个数
// 从 1 走到 n，花的钱是：路上最大的 a，加上路上最大的 b。最少花多少，走不到打印 -1
// 对应原库：class203/Code03_MagicForest1.java、class203/Code03_MagicForest2.java
// 测试链接：https://www.luogu.com.cn/problem/P2387
//
// 输入：第一行 n（最大 5*10^4）、m（最大 10^5）；后面 m 行，每行一条边 x y a b
//       a、b 最大 5*10^4，可能有重边和自环
// 输出：最少花多少
// 样例输入：
// 4 5
// 1 2 19 1
// 2 3 8 12
// 2 4 12 15
// 1 3 17 8
// 3 4 1 17
// 样例输出：
// 32

#include <bits/stdc++.h>
using namespace std;

const int N = 50005, M = 100005, INF = INT_MAX;

int n, m;
int a[M], u[M], v[M];  // 按 a 从小到大排好的边

// 第 e 条边当成 n+e 号点
int ch[N + M][2], fa[N + M], stk[N + M];
bool rev[N + M];
int w[N + M];   // 放的是边的 b。原来的点是 0
int mx[N + M];  // 以 x 为头的这棵辅助树里，b 最大的是几号点

void up(int x) {
    mx[x] = x;
    for (int s : ch[x])
        if (w[mx[s]] > w[mx[x]]) mx[x] = mx[s];
}

void flip(int x) {
    swap(ch[x][0], ch[x][1]);
    rev[x] = !rev[x];
}

void down(int x) {
    if (!rev[x]) return;
    flip(ch[x][0]);
    flip(ch[x][1]);
    rev[x] = false;
}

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
    int y = x, top = 0;
    stk[top++] = y;
    while (!isTop(y)) stk[top++] = y = fa[y];
    while (top) down(stk[--top]);
    while (!isTop(x)) {
        int f = fa[x];
        if (!isTop(f)) rotate(side(x) == side(f) ? f : x);
        rotate(x);
    }
}

void access(int x) {
    for (int y = 0; x; y = x, x = fa[x]) {
        splay(x);
        ch[x][1] = y;
        up(x);
    }
}

void makeRoot(int x) {
    access(x);
    splay(x);
    flip(x);
}

int findRoot(int x) {
    access(x);
    splay(x);
    while (ch[x][0]) down(x = ch[x][0]);
    splay(x);
    return x;
}

void split(int x, int y) {
    makeRoot(x);
    access(y);
    splay(y);
}

// 把第 e 条边接上，变成 u[e]、n+e、v[e] 一串
void linkEdge(int e) {
    int x = n + e;
    makeRoot(u[e]);
    fa[u[e]] = x;
    fa[x] = v[e];
}

// 把第 e 条边拿掉
void cutEdge(int e) {
    int x = n + e;
    split(u[e], v[e]);  // 这条路上只有 3 个点，边在中间
    splay(x);           // 提上来，左边是一头，右边是另一头，都断开
    fa[ch[x][0]] = fa[ch[x][1]] = 0;
    ch[x][0] = ch[x][1] = 0;
    up(x);
}

// 加一条边，一直保持按 b 算的最小生成树
void addEdge(int e) {
    if (findRoot(u[e]) == findRoot(v[e])) {
        split(u[e], v[e]);
        int p = mx[v[e]];
        if (w[p] <= w[n + e]) return;
        cutEdge(p - n);
    }
    linkEdge(e);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    vector<array<int, 4>> es(m);
    for (auto &[c, d, x, y] : es) cin >> x >> y >> c >> d;
    sort(es.begin(), es.end());
    for (int e = 1; e <= m; e++) {
        auto [c, d, x, y] = es[e - 1];
        a[e] = c, w[n + e] = d, u[e] = x, v[e] = y;
    }
    for (int i = 1; i <= n + m; i++) up(i);
    int ans = INF;
    for (int e = 1; e <= m; e++) {
        if (u[e] == v[e]) continue;
        addEdge(e);
        if (findRoot(1) != findRoot(n)) continue;
        split(1, n);
        ans = min(ans, a[e] + w[mx[n]]);  // 只用 a 不超过 a[e] 的边，b 最小能到多少
    }
    cout << (ans == INF ? -1 : ans) << "\n";
    return 0;
}
