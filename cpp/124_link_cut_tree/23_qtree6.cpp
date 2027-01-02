// 一棵 n 个点的树，每个点是黑的或者白的，开始都是黑的。一共 2 种操作
// 0 u：有几个点 v，u 到 v 的路上所有的点（两头也算）颜色都一样
// 1 u：u 换一种颜色
// 对应原库：class204/Code02_QTREE6_1.java、class204/Code02_QTREE6_2.java
// 测试链接：https://www.luogu.com.cn/problem/SP16549
//
// 输入：第一行 n（最大 10^5）；后面 n-1 行，每行一条边；再一行 m（最大 10^5）；后面 m 行，每行一个操作
// 输出：每个 0 操作，打印一行答案
// 样例输入：
// 5
// 1 2
// 1 3
// 1 4
// 1 5
// 3
// 0 1
// 1 1
// 0 1
// 样例输出：
// 5
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n;
vector<int> nb[N];  // 每个点的邻居
int pa[N], col[N];  // 原来的树上，x 的父亲；x 是什么颜色

// 黑、白各一片森林。x 是什么颜色，就只在那一片里连着父亲
// 根是定死的，没有翻的标记
struct Forest {
    int ch[N][2], fa[N];
    int vir[N];  // 虚着挂在 x 下面的那些，一共有几个点
    int sz[N];   // 以 x 为头的这棵辅助树里的点，连同虚着挂在它们下面的，一共有几个

    void up(int x) { sz[x] = sz[ch[x][0]] + 1 + vir[x] + sz[ch[x][1]]; }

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

    void access(int x) {
        for (int y = 0; x; y = x, x = fa[x]) {
            splay(x);
            vir[x] += sz[ch[x][1]] - sz[y];  // 右边断开，变成虚着挂的；y 接上，不再是虚着挂的
            ch[x][1] = y;
            up(x);
        }
    }

    // x 现在是根，接到父亲下面
    void link(int x) {
        splay(x);
        access(pa[x]);
        splay(pa[x]);
        fa[x] = pa[x];
        vir[pa[x]] += sz[x];
        up(pa[x]);
    }

    // x 和父亲断开
    void cut(int x) {
        access(x);
        splay(x);
        fa[ch[x][0]] = 0;
        ch[x][0] = 0;
        up(x);
    }

    // x 这一块有几个点
    int ask(int x) {
        access(x);
        splay(x);
        while (ch[x][0]) x = ch[x][0];
        splay(x);  // 最上面这个点没有连父亲，所以它不是这种颜色，不能算。右边才是 x 那一块
        return sz[ch[x][1]];
    }
} t[2];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        nb[a].push_back(b);
        nb[b].push_back(a);
    }
    for (int i = 1; i <= n + 1; i++) t[0].sz[i] = t[1].sz[i] = 1;
    pa[1] = n + 1;  // 给 1 号点也加一个父亲，这样每个点都有父亲，不用单独判断
    vector<int> order = {1};
    for (int i = 0; i < n; i++) {
        int x = order[i];
        t[0].link(x);
        for (int y : nb[x])
            if (y != pa[x]) pa[y] = x, order.push_back(y);
    }
    int m;
    cin >> m;
    while (m--) {
        int op, x;
        cin >> op >> x;
        if (op == 0) {
            cout << t[col[x]].ask(x) << "\n";
        } else {
            t[col[x]].cut(x);
            col[x] ^= 1;
            t[col[x]].link(x);
        }
    }
    return 0;
}
