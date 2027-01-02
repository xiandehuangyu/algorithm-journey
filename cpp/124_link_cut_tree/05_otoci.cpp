// n 座岛，每座岛有一些企鹅，开始一座桥也没有，一共 3 种操作
// bridge u v：u、v 已经通了，打印 no；不通，打印 yes，再连一座桥
// penguins u x：u 岛的企鹅变成 x 只
// excursion u v：u 到 v 的路上一共有几只企鹅。不通就打印 impossible
// 对应原库：class201/Code05_OTOCI1.java、class201/Code05_OTOCI2.java
// 测试链接：https://www.luogu.com.cn/problem/P4312
//
// 输入：第一行 n（最大 3*10^4）；第二行 n 个数，每座岛有几只；第三行 q（最大 3*10^5）；后面 q 行，每行一个操作
// 输出：每个 bridge、excursion，打印一行
// 样例输入：
// 6
// 1 2 3 4 5 6
// 10
// bridge 1 2
// bridge 2 3
// bridge 4 5
// excursion 1 3
// excursion 1 5
// bridge 3 4
// excursion 1 5
// penguins 3 10
// excursion 1 3
// bridge 1 5
// 样例输出：
// yes
// yes
// yes
// 6
// impossible
// yes
// 15
// 13
// no

#include <bits/stdc++.h>
using namespace std;

const int N = 30005;

int ch[N][2], fa[N], stk[N];
bool rev[N];
int val[N], sum[N];  // 每座岛有几只；以 x 为头的这棵辅助树里，一共几只

void up(int x) { sum[x] = sum[ch[x][0]] + val[x] + sum[ch[x][1]]; }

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

void link(int x, int y) {
    makeRoot(x);
    fa[x] = y;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> val[i];
        sum[i] = val[i];
    }
    cin >> q;
    while (q--) {
        string op;
        int u, v;
        cin >> op >> u >> v;
        if (op == "penguins") {
            splay(u);
            val[u] = v;
            up(u);
            continue;
        }
        bool same = findRoot(u) == findRoot(v);  // 根一样，就是通的
        if (op == "bridge") {
            cout << (same ? "no" : "yes") << "\n";
            if (!same) link(u, v);
        } else if (!same) {
            cout << "impossible\n";
        } else {
            split(u, v);
            cout << sum[v] << "\n";
        }
    }
    return 0;
}
