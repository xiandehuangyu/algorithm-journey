// 一棵 n 个点的树，每个点是黑的或者白的，还有一个权值。一共 3 种操作
// 0 u：有一些点 v，u 到 v 的路上所有的点颜色都一样，这些点里权值最大是多少
// 1 u：u 换一种颜色
// 2 u w：u 的权值改成 w
// 对应原库：class204/Code03_QTREE7_1.java、class204/Code03_QTREE7_2.java
// 测试链接：https://www.luogu.com.cn/problem/SP16580
//
// 输入：第一行 n（最大 10^5）；后面 n-1 行，每行一条边；再一行 n 个数，每个点的颜色；再一行 n 个数，每个点的权值
//       再一行 m（最大 10^5）；后面 m 行，每行一个操作（权值可能是负的，绝对值最大 10^9）
// 输出：每个 0 操作，打印一行答案
// 样例输入：
// 5
// 1 2
// 1 3
// 1 4
// 1 5
// 0 1 1 1 1
// 1 2 3 4 5
// 3
// 0 1
// 1 1
// 0 1
// 样例输出：
// 1
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, LOW = INT_MIN;

int n;
vector<int> nb[N];  // 每个点的邻居
int pa[N], col[N], w[N];

struct Forest {
    int ch[N][2], fa[N];
    multiset<int> vir[N];  // 虚着挂在 x 下面的，每一棵的最大值。最大值减不掉，只能全都留着
    int mx[N];             // 以 x 为头的这棵辅助树里的点，连同虚着挂在它们下面的，最大的权值

    void up(int x) {
        mx[x] = max({mx[ch[x][0]], w[x], mx[ch[x][1]]});
        if (!vir[x].empty()) mx[x] = max(mx[x], *vir[x].rbegin());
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
        while (!isTop(x)) {
            int f = fa[x];
            if (!isTop(f)) rotate(side(x) == side(f) ? f : x);
            rotate(x);
        }
    }

    void access(int x) {
        for (int y = 0; x; y = x, x = fa[x]) {
            splay(x);
            int r = ch[x][1];
            if (r) vir[x].insert(mx[r]);              // 断开了，变成虚着挂的
            if (y) vir[x].erase(vir[x].find(mx[y]));  // 接上了，不再是虚着挂的。只拿掉一个
            ch[x][1] = y;
            up(x);
        }
    }

    void link(int x) {
        splay(x);
        access(pa[x]);
        splay(pa[x]);
        fa[x] = pa[x];
        vir[pa[x]].insert(mx[x]);
        up(pa[x]);
    }

    void cut(int x) {
        access(x);
        splay(x);
        fa[ch[x][0]] = 0;
        ch[x][0] = 0;
        up(x);
    }

    int ask(int x) {
        access(x);
        splay(x);
        while (ch[x][0]) x = ch[x][0];
        splay(x);
        return mx[ch[x][1]];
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
    for (int i = 1; i <= n; i++) cin >> col[i];
    for (int i = 1; i <= n; i++) cin >> w[i];
    w[n + 1] = LOW;
    for (int c = 0; c < 2; c++) {
        t[c].mx[0] = LOW;
        for (int i = 1; i <= n + 1; i++) t[c].mx[i] = w[i];
    }
    pa[1] = n + 1;
    vector<int> order = {1};
    for (int i = 0; i < n; i++) {
        int x = order[i];
        t[col[x]].link(x);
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
        } else if (op == 1) {
            t[col[x]].cut(x);
            col[x] ^= 1;
            t[col[x]].link(x);
        } else {
            for (int c = 0; c < 2; c++) {  // 两片森林里都有它，都要先提到最上面
                t[c].access(x);
                t[c].splay(x);
            }
            cin >> w[x];
            t[0].up(x);
            t[1].up(x);
        }
    }
    return 0;
}
