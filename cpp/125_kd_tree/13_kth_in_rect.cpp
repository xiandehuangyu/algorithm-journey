// 平面上一开始没有点。一共 2 种操作
// 1 x y v：在 (x, y) 放一个点，它的数是 v
// 2 x1 y1 x2 y2 k：左下角是 (x1, y1)、右上角是 (x2, y2) 的矩形里，第 k 大的数是几？
//   不够 k 个，打印 NAIVE!ORZzyz.
// 除了操作的种类，每个数都要先异或上一次的答案（一开始是 0，不够 k 个也当成 0），才是真的数
// 外面一棵线段树，管 v 有多大；每一格里一棵 K-D 树，管点在哪里
// 对应原库：class206/Code04_LaoshanBaihua1.java、class206/Code04_LaoshanBaihua2.java
// 测试链接：https://www.luogu.com.cn/problem/P4848
//
// 输入：第一行 n q，坐标在 1 到 n 之间，n 最大 500000，q 最大 10^5；后面 q 行，每行一个操作。v 最大 10^9
// 输出：每个 2 操作，打印一行答案
// 样例输入：
// 10 7
// 1 1 1 1
// 1 2 2 3
// 1 4 1 2
// 1 3 4 4
// 2 1 1 4 1 3
// 2 2 2 3 5 4
// 2 2 1 4 4 2
// 样例输出：
// NAIVE!ORZzyz.
// NAIVE!ORZzyz.
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 3100005, INF = 1e9, V = 1e9;
const double ALPHA = 0.7;

int cells = 1, son[N][2], root[N];  // 线段树的第 s 格：左右两格是谁，它的 K-D 树的头是谁。第 1 格管全部
int n, x[N][2];                     // K-D 树上的第 n 个点。一个点在好几棵树里，每棵都要放一个
int ls[N], rs[N], sz[N];
int lo[N][2], hi[N][2];
int a[100005], k;
int* bad;
int badD;
int L[2], R[2];

void up(int i) {
    sz[i] = sz[ls[i]] + sz[rs[i]] + 1;
    for (int d = 0; d < 2; d++) {
        lo[i][d] = min(x[i][d], min(lo[ls[i]][d], lo[rs[i]][d]));
        hi[i][d] = max(x[i][d], max(hi[ls[i]][d], hi[rs[i]][d]));
    }
}

int build(int l, int r, int d) {
    if (l > r) return 0;
    int mid = (l + r) / 2;
    nth_element(a + l, a + mid, a + r + 1, [d](int i, int j) { return x[i][d] < x[j][d]; });
    int i = a[mid];
    ls[i] = build(l, mid - 1, !d);
    rs[i] = build(mid + 1, r, !d);
    up(i);
    return i;
}

void insert(int& i, int j, int d) {
    if (!i) {
        i = j;
        return;
    }
    insert(x[j][d] <= x[i][d] ? ls[i] : rs[i], j, !d);
    up(i);
    if (max(sz[ls[i]], sz[rs[i]]) > ALPHA * sz[i]) bad = &i, badD = d;
}

void collect(int i) {
    if (!i) return;
    a[++k] = i;
    collect(ls[i]);
    collect(rs[i]);
}

void rebuild() {
    if (!bad) return;
    k = 0;
    collect(*bad);
    *bad = build(1, k, badD);
    bad = nullptr;
}

// 把点 (px, py) 放进第 s 格的 K-D 树
void put(int s, int px, int py) {
    x[++n][0] = px, x[n][1] = py;
    up(n);
    insert(root[s], n, 0);
    rebuild();
}

void add(int px, int py, int v) {
    put(1, px, py);
    for (int s = 1, l = 1, r = V; l < r;) {
        int mid = (l + r) / 2;
        int& t = son[s][v > mid];
        if (!t) t = ++cells;
        s = t;
        if (v > mid) l = mid + 1, put(s, px, py);  // 找第 k 大，只会去问右边的格子有几个，所以左边的不用放
        else r = mid;
    }
}

int cover(int i) {
    int s = 2;
    for (int d = 0; d < 2; d++) {
        if (hi[i][d] < L[d] || R[d] < lo[i][d]) return 0;
        if (lo[i][d] < L[d] || R[d] < hi[i][d]) s = 1;
    }
    return s;
}

bool in(int i) {
    return L[0] <= x[i][0] && x[i][0] <= R[0] && L[1] <= x[i][1] && x[i][1] <= R[1];
}

// i 这一片，在矩形里的有几个
int ask(int i) {
    int c = cover(i);
    if (c == 0) return 0;
    if (c == 2) return sz[i];
    return in(i) + ask(ls[i]) + ask(rs[i]);
}

// 矩形里第 q 大的数，不够 q 个就是 0
int kth(int q) {
    if (ask(root[1]) < q) return 0;
    int s = 1, l = 1, r = V;
    while (l < r) {
        int mid = (l + r) / 2, c = ask(root[son[s][1]]);  // 右边大的那一半，有几个
        if (c >= q) s = son[s][1], l = mid + 1;
        else q -= c, s = son[s][0], r = mid;
    }
    return l;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int d = 0; d < 2; d++) lo[0][d] = INF, hi[0][d] = -INF;
    int board, m, last = 0;
    cin >> board >> m;  // 坐标最大是几，用不到
    while (m--) {
        int op, v;
        cin >> op;
        if (op == 1) {
            int px, py;
            cin >> px >> py >> v;
            add(px ^ last, py ^ last, v ^ last);
        } else {
            cin >> L[0] >> L[1] >> R[0] >> R[1] >> v;
            for (int d = 0; d < 2; d++) L[d] ^= last, R[d] ^= last;
            last = kth(v ^ last);
            if (last) cout << last << "\n";
            else cout << "NAIVE!ORZzyz.\n";
        }
    }
    return 0;
}
