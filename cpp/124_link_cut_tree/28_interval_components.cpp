// n 个点，m 条边排成一排。每次问：只留第 l 条到第 r 条边，图里有几个连通块。要答完一个，才知道下一个问什么
// 对应原库：class204/Code07_Fairyland1.java、class204/Code07_Fairyland2.java
// 测试链接：https://www.luogu.com.cn/problem/P5385
//
// 输入：第一行 n（最大 10^5）、m（最大 2*10^5）、q（最大 10^5）、t（0 或者 1）
//       后面 m 行，每行一条边（可能有重边和自环）；再后面 q 行，每行 l、r
//       t 是 1 的时候，真的 l 是 (l + 上一个答案) % m + 1，r 也一样。最后 l 比 r 大就交换
// 输出：每个问题打印一行答案
// 样例输入：
// 5 5 4 0
// 1 2
// 3 4
// 2 3
// 4 5
// 1 5
// 1 3
// 2 5
// 3 4
// 5 5
// 样例输出：
// 2
// 1
// 3
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, M = 200005, INF = INT_MAX;

int n, m;
int u[M], v[M];

// 第 e 条边当成 n+e 号点
int ch[N + M][2], fa[N + M], stk[N + M];
bool rev[N + M];
int mn[N + M];  // 以 x 为头的这棵辅助树里，编号最小的边是几号点。没有边就是 INF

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

void linkEdge(int e) {
    int x = n + e;
    makeRoot(u[e]);
    fa[u[e]] = x;
    fa[x] = v[e];
}

void cutEdge(int e) {
    int x = n + e;
    split(u[e], v[e]);
    splay(x);
    fa[ch[x][0]] = fa[ch[x][1]] = 0;
    ch[x][0] = ch[x][1] = 0;
    up(x);
}

// 可持久化线段树，和第 99 章一样。第 r 棵：加完前 r 条边以后，树上有哪些边
const int T = M * 2 * 19;
int root[M], ls[T], rs[T], cnt[T], tot;

// 第 x 条边的个数加 k，返回新的头
int add(int i, int l, int r, int x, int k) {
    int j = ++tot;
    ls[j] = ls[i], rs[j] = rs[i], cnt[j] = cnt[i] + k;
    if (l == r) return j;
    int mid = (l + r) / 2;
    if (x <= mid) ls[j] = add(ls[i], l, mid, x, k);
    else rs[j] = add(rs[i], mid + 1, r, x, k);
    return j;
}

// 编号不小于 x 的有几条
int ask(int i, int l, int r, int x) {
    if (i == 0 || x <= l) return cnt[i];
    int mid = (l + r) / 2;
    if (x > mid) return ask(rs[i], mid + 1, r, x);
    return ask(ls[i], l, mid, x) + cnt[rs[i]];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q, t, last = 0;
    cin >> n >> m >> q >> t;
    mn[0] = INF;
    for (int i = 1; i <= n + m; i++) up(i);
    for (int e = 1; e <= m; e++) {
        cin >> u[e] >> v[e];
        root[e] = root[e - 1];
        if (u[e] == v[e]) continue;
        if (findRoot(u[e]) == findRoot(v[e])) {  // 有一个环，把环上最早的换掉
            split(u[e], v[e]);
            int p = mn[v[e]] - n;
            cutEdge(p);
            root[e] = add(root[e], 1, m, p, -1);
        }
        linkEdge(e);
        root[e] = add(root[e], 1, m, e, 1);
    }
    while (q--) {
        int l, r;
        cin >> l >> r;
        if (t) {
            l = (l + last) % m + 1;
            r = (r + last) % m + 1;
        }
        if (l > r) swap(l, r);
        last = n - ask(root[r], 1, m, l);  // 森林里有几条边，连通块就比点少几个
        cout << last << "\n";
    }
    return 0;
}
