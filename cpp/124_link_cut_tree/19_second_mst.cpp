// n 个点、m 条边的连通图，打印严格次小生成树的边权和：比最小生成树大的里面，最小的是多少
// 第 73 章练习里用树上倍增做过，这里排好序以后，加边的同时就把答案算出来
// 对应原库：class203/Code05_StrictSecondMinimum1.java、class203/Code05_StrictSecondMinimum2.java
// 对应原库：class203/Code05_StrictSecondMinimum3.java、class203/Code05_StrictSecondMinimum4.java
// 测试链接：https://www.luogu.com.cn/problem/P4180
//
// 输入：第一行 n（最大 10^5）、m（最大 3*10^5）；后面 m 行，每行一条边 x y z（z 从 0 到 10^9，可能 x 和 y 一样）
// 输出：严格次小生成树的边权和。保证有
// 样例输入：
// 5 6
// 1 2 1
// 1 3 2
// 2 4 3
// 3 5 4
// 3 4 3
// 4 5 6
// 样例输出：
// 11

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005, M = 300005, INF = INT_MAX;

int n, m;
int u[M], v[M];

// 第 e 条边当成 n+e 号点
int ch[N + M][2], fa[N + M], stk[N + M];
bool rev[N + M];
int w[N + M];              // 边的权值。原来的点是 -1，比所有的边都小
int m1[N + M], m2[N + M];  // 以 x 为头的这棵辅助树里，最大的权值；比它小的里面最大的。没有就是 -1

// 多看到一个权值 z
void take(int x, int z) {
    if (z > m1[x]) m2[x] = m1[x], m1[x] = z;
    else if (z < m1[x] && z > m2[x]) m2[x] = z;  // 和最大的一样，就不算
}

void up(int x) {
    m1[x] = w[x], m2[x] = -1;
    for (int s : ch[x]) take(x, m1[s]), take(x, m2[s]);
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    vector<array<int, 3>> a(m);
    for (auto &[z, x, y] : a) cin >> x >> y >> z;
    sort(a.begin(), a.end());
    for (int i = 0; i <= n; i++) w[i] = m1[i] = m2[i] = -1;
    ll sum = 0;
    int more = INF;  // 换一条边，最少多花多少
    for (int e = 1; e <= m; e++) {
        int z = w[n + e] = a[e - 1][0];
        u[e] = a[e - 1][1], v[e] = a[e - 1][2];
        if (u[e] == v[e]) continue;
        up(n + e);
        if (findRoot(u[e]) != findRoot(v[e])) {  // 还不通，它就是最小生成树上的边
            linkEdge(e);
            sum += z;
            continue;
        }
        split(u[e], v[e]);  // 通了，这条路以后也不会再变
        int p = m1[v[e]];
        if (p == z) p = m2[v[e]];  // 和最大的一样大，换了也不变，只好换第二大的
        if (p >= 0) more = min(more, z - p);
    }
    cout << sum + more << "\n";
    return 0;
}
