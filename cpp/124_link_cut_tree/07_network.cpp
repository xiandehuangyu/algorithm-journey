// n 个点，每个点有一个权值；m 条边，每条边有一种颜色。随便什么时候，都要满足两条：
// （1）一个点连出去的边里，同一种颜色最多两条；（2）只看一种颜色的边，没有环
// 0 x y：点 x 的权值改成 y
// 1 u v w：u、v 之间的边，颜色改成 w。没有这条边，打印 No such edge.
//   改了会违反（1），打印 Error 1. ；会违反（2），打印 Error 2. ；这两种都不改。能改就打印 Success.
// 2 c u v：只走颜色 c 的边，u 到 v 的路上，最大的权值是多少。走不到打印 -1
// 对应原库：class201/Code07_Network1.java、class201/Code07_Network2.java
// 测试链接：https://www.luogu.com.cn/problem/P2173
//
// 输入：第一行 n（最大 10^4）、m（最大 10^5）、C（最大 10，颜色是 0～C-1）、k（最大 10^5）
//       后面 n 行，每行一个权值；再后面 m 行，每行 u v w；最后 k 行，每行一个操作
// 输出：1、2 两种操作，每个打印一行
// 样例输入：
// 4 5 2 7
// 1
// 2
// 3
// 4
// 1 2 0
// 1 3 1
// 2 3 0
// 2 4 1
// 3 4 0
// 2 0 1 4
// 1 1 2 1
// 1 4 3 1
// 2 0 1 4
// 1 2 3 1
// 0 2 5
// 2 1 1 4
// 样例输出：
// 4
// Success.
// Error 2.
// -1
// Error 1.
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;  // 每种颜色都有自己的 n 个点：颜色 c 的点 x，编号是 c * n + x

int ch[N][2], fa[N], stk[N];
bool rev[N];
int val[N], mx[N];  // 权值；以 x 为头的这棵辅助树里，最大的权值
int deg[N];         // 这个点连出去几条这种颜色的边

void up(int x) { mx[x] = max({mx[ch[x][0]], val[x], mx[ch[x][1]]}); }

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
    deg[x]++;
    deg[y]++;
}

void cut(int x, int y) {
    split(x, y);
    ch[y][0] = fa[x] = 0;
    up(y);
    deg[x]--;
    deg[y]--;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, C, k;
    cin >> n >> m >> C >> k;
    for (int i = 1; i <= n; i++) {
        int v;
        cin >> v;
        for (int c = 0; c < C; c++) val[c * n + i] = mx[c * n + i] = v;
    }
    map<pair<int, int>, int> color;  // 每条边现在是什么颜色。没有这条边，就不在里面
    while (m--) {
        int u, v, w;
        cin >> u >> v >> w;
        color[minmax(u, v)] = w;
        link(w * n + u, w * n + v);
    }
    while (k--) {
        int op;
        cin >> op;
        if (op == 0) {
            int x, y;
            cin >> x >> y;
            for (int c = 0; c < C; c++) {  // 每种颜色里都有这个点，都要改
                splay(c * n + x);
                val[c * n + x] = y;
                up(c * n + x);
            }
        } else if (op == 1) {
            int u, v, w;
            cin >> u >> v >> w;
            auto it = color.find(minmax(u, v));
            if (it == color.end()) {
                cout << "No such edge.\n";
                continue;
            }
            int a = w * n + u, b = w * n + v;
            if (it->second == w) {
                cout << "Success.\n";  // 本来就是这个颜色，什么也不用动。要先看这个，不然会当成 Error
            } else if (deg[a] == 2 || deg[b] == 2) {
                cout << "Error 1.\n";
            } else if (findRoot(a) == findRoot(b)) {
                cout << "Error 2.\n";  // 本来就通，再连一条就有环了
            } else {
                cut(it->second * n + u, it->second * n + v);
                link(a, b);
                it->second = w;
                cout << "Success.\n";
            }
        } else {
            int c, u, v;
            cin >> c >> u >> v;
            int a = c * n + u, b = c * n + v;
            if (findRoot(a) != findRoot(b)) {
                cout << "-1\n";
            } else {
                split(a, b);
                cout << mx[b] << "\n";
            }
        }
    }
    return 0;
}
