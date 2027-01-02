// n 个点、m 条边的连通图，选一棵生成树，让最大的边减最小的边，差尽量小，打印这个差
// 对应原库：class203/Code02_MinimumDifference1.java、class203/Code02_MinimumDifference2.java
// 测试链接：https://www.luogu.com.cn/problem/P4234
//
// 输入：第一行 n（最大 5*10^4）、m（最大 2*10^5）；后面 m 行，每行一条边 u v w（w 最大 10^4，可能 u 和 v 一样）
// 输出：最小的差
// 样例输入：
// 4 6
// 1 2 10
// 1 3 100
// 1 4 90
// 2 3 20
// 2 4 80
// 3 4 40
// 样例输出：
// 20

#include <bits/stdc++.h>
using namespace std;

const int N = 50005, M = 200005, INF = INT_MAX;

int n, m;
int u[M], v[M], w[M];  // 从小到大排好的边，所以编号小的，边也小
bool on[M];            // 第 e 条边现在在不在树上

// 第 e 条边当成 n+e 号点
int ch[N + M][2], fa[N + M], stk[N + M];
bool rev[N + M];
int mn[N + M];  // 以 x 为头的这棵辅助树里，最小的边是几号点。没有边就是 INF

void up(int x) { mn[x] = min({x > n ? x : INF, mn[ch[x][0]], mn[ch[x][1]]}); }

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    vector<array<int, 3>> a(m);
    for (auto &[z, x, y] : a) cin >> x >> y >> z;
    sort(a.begin(), a.end());
    for (int e = 1; e <= m; e++) w[e] = a[e - 1][0], u[e] = a[e - 1][1], v[e] = a[e - 1][2];
    mn[0] = INF;
    for (int i = 1; i <= n + m; i++) up(i);
    int ans = INF, cnt = 0, low = 1;  // 树上有几条边；树上最小的是第几条
    for (int e = 1; e <= m; e++) {
        if (u[e] == v[e]) continue;
        if (findRoot(u[e]) == findRoot(v[e])) {  // 有一个环，把环上最小的换掉
            split(u[e], v[e]);
            int p = mn[v[e]] - n;
            cutEdge(p);
            on[p] = false;
            cnt--;
        }
        linkEdge(e);
        on[e] = true;
        cnt++;
        while (!on[low]) low++;  // 换掉的不会再回来，所以只往后走
        if (cnt == n - 1) ans = min(ans, w[e] - w[low]);
    }
    cout << ans << "\n";
    return 0;
}
