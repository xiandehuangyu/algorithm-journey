// n 个点，n-1 条一直都在的边，连成一棵树；还有 m 条边，每条只在第 l 天到第 r 天才有
// 一共 32766 天，打印每一天的最小生成树的边权和，再加 1
// 对应原库：class203/Code06_ChangingRoads1.java、class203/Code06_ChangingRoads2.java
// 测试链接：https://www.luogu.com.cn/problem/P4319
//
// 输入：第一行 n（最大 5*10^4）；后面 n-1 行，每行 u v w；再一行 m（最大 1.5*10^5）；后面 m 行，每行 u v w l r
// 输出：32766 行（样例太长，只放了前 3 行，后面 32763 行都是 13）
// 样例输入：
// 4
// 1 3 3
// 3 4 4
// 2 4 5
// 3
// 1 2 1 1 2
// 2 3 8 2 3
// 3 4 2 1 1
// 样例输出：
// 7
// 9
// 13

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 50005, M = 200005, D = 32766;

int n, m;
int u[M], v[M];

// 第 e 条边当成 n+e 号点
int ch[N + M][2], fa[N + M], stk[N + M];
bool rev[N + M];
int w[N + M];   // 边的权值。原来的点是 0
int mx[N + M];  // 以 x 为头的这棵辅助树里，权值最大的是几号点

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

ll sum;                      // 现在这棵最小生成树，边权一共多少
vector<pair<int, bool>> st;  // 每动一条边，记下是哪一条，是接上的还是拿掉的

// 动一条边：yes 是接上，no 是拿掉
void move(int e, bool yes) {
    if (yes) linkEdge(e), sum += w[n + e];
    else cutEdge(e), sum -= w[n + e];
}

void addEdge(int e) {
    if (findRoot(u[e]) == findRoot(v[e])) {
        split(u[e], v[e]);
        int p = mx[v[e]];
        if (w[p] <= w[n + e]) return;
        move(p - n, false);
        st.push_back({p - n, false});
    }
    move(e, true);
    st.push_back({e, true});
}

// 线段树分治，和第 106 章一样：一条边在哪些天里都有，就挂到管着这些天的格子上
vector<int> g[D << 2];
ll ans[D + 5];

void add(int i, int l, int r, int x, int y, int e) {
    if (x <= l && r <= y) {
        g[i].push_back(e);
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) add(i << 1, l, mid, x, y, e);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, e);
}

void go(int i, int l, int r) {
    int old = st.size();
    for (int e : g[i]) addEdge(e);
    if (l == r) {
        ans[l] = sum;
    } else {
        int mid = (l + r) >> 1;
        go(i << 1, l, mid);
        go(i << 1 | 1, mid + 1, r);
    }
    while ((int)st.size() > old) {  // 要走出去了，倒着退：接上的拿掉，拿掉的接回来
        auto [e, yes] = st.back();
        st.pop_back();
        move(e, !yes);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int e = 1; e < n; e++) {
        cin >> u[e] >> v[e] >> w[n + e];
        add(1, 1, D, 1, D, e);
    }
    cin >> m;
    for (int e = n; e < n + m; e++) {
        int l, r;
        cin >> u[e] >> v[e] >> w[n + e] >> l >> r;
        add(1, 1, D, l, r, e);
    }
    for (int i = 1; i < n + n + m; i++) up(i);
    go(1, 1, D);
    for (int i = 1; i <= D; i++) cout << ans[i] + 1 << "\n";
    return 0;
}
