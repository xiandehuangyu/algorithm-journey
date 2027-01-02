// n 个点，开始没有边。每条边有温度 t（都不一样）和长度 l，一共 3 种操作
// find id u v t l：多了一条边，编号是 id
// move u v：从 u 到 v，把路上的温度从小到大排好，要字典序最大的那条路，打印这条路的长度。到不了打印 -1
//（最冷的那条边尽量暖和，一样的话，第二冷的尽量暖和，……）
// change id l：编号是 id 的边，长度变成 l
// 对应原库：class203/Code04_Warmth1.java、class203/Code04_Warmth2.java
// 测试链接：https://www.luogu.com.cn/problem/P6664
//
// 输入：第一行 n（最大 10^5）、m（最大 3*10^5）；后面 m 行，每行一个操作。点从 0 开始编号，id 从 0 到 m-1
// 输出：每个 move，打印一行答案
// 样例输入：
// 8 19
// find 0 0 2 7 2
// find 1 2 4 4 4
// find 2 4 6 10 1
// find 3 6 7 8 6
// move 2 7
// move 1 6
// find 4 2 5 3 4
// move 0 5
// change 0 12
// find 5 4 5 5 10
// find 6 2 3 6 9
// move 3 5
// find 7 0 1 12 1
// move 1 6
// find 8 1 7 11 100
// move 1 6
// move 3 7
// move 5 6
// move 2 2
// 样例输出：
// 11
// -1
// 6
// 23
// 18
// 106
// 122
// 11
// 0

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, M = 300005, INF = INT_MAX;

int n, m;
int u[M], v[M];

// 第 e 条边当成 n+e 号点
int ch[N + M][2], fa[N + M], stk[N + M];
bool rev[N + M];
int t[N + M];                // 边的温度。原来的点是 INF，这样就不会当上最冷的
int len[N + M], sum[N + M];  // 边的长度；以 x 为头的这棵辅助树里，一共多长
int mn[N + M];               // 以 x 为头的这棵辅助树里，最冷的是几号点

void up(int x) {
    mn[x] = x;
    sum[x] = len[x];
    for (int s : ch[x]) {
        if (t[mn[s]] < t[mn[x]]) mn[x] = mn[s];
        sum[x] += sum[s];
    }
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

// 加一条边，一直保持最大生成树
void addEdge(int e) {
    if (findRoot(u[e]) == findRoot(v[e])) {  // 有一个环，环上最冷的不要
        split(u[e], v[e]);
        int p = mn[v[e]];
        if (t[p] >= t[n + e]) return;
        cutEdge(p - n);
    }
    linkEdge(e);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i <= n; i++) t[i] = INF, mn[i] = i;
    for (int i = 1; i <= m; i++) {
        string op;
        int e, x, y;
        cin >> op;
        if (op == "find") {
            cin >> e >> x >> y;
            e++, x++, y++;  // 都从 1 开始编号
            u[e] = x, v[e] = y;
            cin >> t[n + e] >> len[n + e];
            up(n + e);
            addEdge(e);
        } else if (op == "move") {
            cin >> x >> y;
            x++, y++;
            if (findRoot(x) != findRoot(y)) {
                cout << "-1\n";
            } else {
                split(x, y);
                cout << sum[y] << "\n";
            }
        } else {
            cin >> e >> x;
            e++;
            splay(n + e);  // 不在树上也没关系，它就自己一个点
            len[n + e] = x;
            up(n + e);
        }
    }
    return 0;
}
