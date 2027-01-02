// n 个星球，m 条航线，一直都是连通的。一共 2 种操作
// 0 u v：u、v 之间的航线没有了
// 1 u v：u、v 之间有几条关键航线（少了它，u 就到不了 v）
// 对应原库：class202/Code07_Flight1.java、class202/Code07_Flight2.java
// 测试链接：https://www.luogu.com.cn/problem/P2542
//
// 输入：第一行 n（最大 3*10^4）、m（最大 10^5）；后面 m 行，每行一条航线
//       再后面每行一个操作（最多 4*10^4 个），最后一行 -1 表示结束
// 输出：每个 1 操作，打印一行答案
// 样例输入：
// 5 5
// 1 2
// 1 3
// 3 4
// 4 5
// 4 2
// 1 1 5
// 0 4 2
// 1 5 1
// -1
// 样例输出：
// 1
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 30005;

int dsu[N];  // 并查集：在一个边双里的点，缩成一个点

int find(int x) {
    while (dsu[x] != x) x = dsu[x] = dsu[dsu[x]];
    return x;
}

int ch[N][2], fa[N], stk[N];
bool rev[N];
int sz[N];  // 以 x 为头的这棵辅助树里，有几个点（一个边双算一个点）

void up(int x) { sz[x] = sz[ch[x][0]] + 1 + sz[ch[x][1]]; }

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
        fa[x] = find(fa[x]);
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

void merge(int x, int r) {
    if (!x) return;
    dsu[x] = r;
    merge(ch[x][0], r);
    merge(ch[x][1], r);
}

void addEdge(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return;
    makeRoot(x);
    if (findRoot(y) != x) {
        fa[x] = y;
        return;
    }
    merge(ch[x][1], x);
    ch[x][1] = 0;
    up(x);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) dsu[i] = i, sz[i] = 1;
    set<pair<int, int>> e;
    while (m--) {
        int u, v;
        cin >> u >> v;
        e.insert(minmax(u, v));
    }
    vector<array<int, 3>> ops;
    int op, u, v;
    while (cin >> op && op != -1) {
        cin >> u >> v;
        ops.push_back({op, u, v});
        if (op == 0) e.erase(minmax(u, v));  // 后面会断的，先都不连
    }
    for (auto [x, y] : e) addEdge(x, y);  // 到最后还剩着的边
    vector<int> ans;
    reverse(ops.begin(), ops.end());  // 倒着做，断边就变成了加边
    for (auto [o, x, y] : ops) {
        if (o == 0) {
            addEdge(x, y);
        } else {
            x = find(x), y = find(y);
            split(x, y);
            ans.push_back(sz[y] - 1);  // 路上有几个边双，减 1 就是几条割边
        }
    }
    for (int i = (int)ans.size() - 1; i >= 0; i--) cout << ans[i] << "\n";
    return 0;
}
