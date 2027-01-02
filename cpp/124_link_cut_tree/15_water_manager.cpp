// n 个点、m 条水管的图，每条水管有一个准备时间，一直都是连通的。一共 2 种操作
// 1 u v：挑一条 u 到 v 的路，让路上时间最长的那条水管，时间尽量短，打印这个时间
// 2 u v：u、v 之间的水管坏了，不能再用
// 对应原库：class203/Code01_WaterManager1.java、class203/Code01_WaterManager2.java
// 测试链接：https://www.luogu.com.cn/problem/P4172
//
// 输入：第一行 n（最大 1000）、m、q（最大都是 10^5）；后面 m 行，每行一条水管 u v t；再后面 q 行，每行一个操作
// 输出：每个 1 操作，打印一行答案
// 样例输入：
// 4 4 3
// 1 2 2
// 2 3 3
// 3 4 2
// 1 4 2
// 1 1 4
// 2 1 4
// 1 1 4
// 样例输出：
// 2
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 1005, M = 100005;

int n, m, q;
int u[M], v[M];  // 第 e 条水管，连着哪两个点

// 1～n 是原来的点；第 e 条水管当成 n+e 号点，时间就放在这个点上
int ch[N + M][2], fa[N + M], stk[N + M];
bool rev[N + M];
int w[N + M];   // 水管的时间。原来的点没有时间，是 0
int mx[N + M];  // 以 x 为头的这棵辅助树里，时间最长的是几号点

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

// 加一条边，一直保持最小生成树
void addEdge(int e) {
    if (findRoot(u[e]) == findRoot(v[e])) {  // 已经通了，再加就有一个环，环上最大的那条不要
        split(u[e], v[e]);
        int p = mx[v[e]];
        if (w[p] <= w[n + e]) return;  // 最大的就是新来的，不加了
        cutEdge(p - n);
    }
    linkEdge(e);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> q;
    map<pair<int, int>, int> id;  // 两个点之间是第几条水管
    for (int e = 1; e <= m; e++) {
        cin >> u[e] >> v[e] >> w[n + e];
        id[minmax(u[e], v[e])] = e;
        up(n + e);
    }
    for (int i = 1; i <= n; i++) up(i);
    vector<array<int, 3>> op(q);
    vector<bool> bad(m + 1);
    for (auto &[k, x, y] : op) {
        cin >> k >> x >> y;
        if (k == 2) bad[id[minmax(x, y)]] = true;
    }
    for (int e = 1; e <= m; e++)
        if (!bad[e]) addEdge(e);  // 到最后还好着的
    vector<int> ans;
    reverse(op.begin(), op.end());  // 倒着做，坏一条就变成了加一条
    for (auto [k, x, y] : op) {
        if (k == 2) {
            addEdge(id[minmax(x, y)]);
        } else {
            split(x, y);
            ans.push_back(w[mx[y]]);
        }
    }
    for (int i = (int)ans.size() - 1; i >= 0; i--) cout << ans[i] << "\n";
    return 0;
}
