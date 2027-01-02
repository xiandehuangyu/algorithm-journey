// 一棵 n 个点的树，每个点是黑的或者白的，开始都是黑的。一共 2 种操作
// 0 u：u 换一种颜色
// 1 u：离 u 最近的白点有多远（隔几条边），没有白点打印 -1
// 第 113 章练习里用点分树做过，这里用 LCT
// 对应原库：class204/Code04_QTREE5_1.java、class204/Code04_QTREE5_2.java
// 测试链接：https://www.luogu.com.cn/problem/SP2939
//
// 输入：第一行 n（最大 10^5）；后面 n-1 行，每行一条边；再一行 m（最大 10^5）；后面 m 行，每行一个操作
// 输出：每个 1 操作，打印一行答案
// 样例输入：
// 10
// 1 2
// 1 3
// 2 4
// 1 5
// 1 6
// 4 7
// 7 8
// 5 9
// 1 10
// 10
// 0 6
// 0 6
// 0 6
// 1 3
// 0 1
// 0 1
// 1 3
// 1 10
// 1 4
// 1 6
// 样例输出：
// 2
// 2
// 2
// 3
// 0

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, INF = 1000000000;

int n;
vector<int> nb[N];  // 每个点的邻居
bool white[N];

// 根是定死的，没有翻的标记
int ch[N][2], fa[N];
multiset<int> vir[N];        // 虚着挂在 x 下面的，每一棵最上面那个点，离最近的白点多远
int sz[N];                   // 以 x 为头的这一段，有几个点
int fromTop[N], fromBot[N];  // 这一段最上面的点、最下面的点，离最近的白点多远（虚着挂的白点也算）。没有就是 INF

void up(int x) {
    int l = ch[x][0], r = ch[x][1];
    sz[x] = sz[l] + 1 + sz[r];
    int own = white[x] ? 0 : INF;  // 从 x 出发，不走左边、右边，最近的多远
    if (!vir[x].empty()) own = min(own, *vir[x].begin() + 1);
    fromTop[x] = min(fromTop[l], sz[l] + min(own, fromTop[r] + 1));
    fromBot[x] = min(fromBot[r], sz[r] + min(own, fromBot[l] + 1));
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
        if (r) vir[x].insert(fromTop[r]);
        if (y) vir[x].erase(vir[x].find(fromTop[y]));
        ch[x][1] = y;
        up(x);
    }
}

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
    fromTop[0] = fromBot[0] = INF;
    vector<int> order = {1};
    for (int i = 0; i < n; i++) {
        int x = order[i];
        for (int y : nb[x]) {
            if (y == fa[x]) continue;
            fa[y] = x;
            vir[x].insert(INF);  // 开始都是黑的
            order.push_back(y);
        }
        up(x);
    }
    int m;
    cin >> m;
    while (m--) {
        int op, x;
        cin >> op >> x;
        access(x);
        splay(x);
        if (op == 0) {
            white[x] = !white[x];
            up(x);
        } else {
            // 这一段是根到 x，x 在最下面，整棵树都算进去了
            cout << (fromBot[x] >= INF ? -1 : fromBot[x]) << "\n";
        }
    }
    return 0;
}
