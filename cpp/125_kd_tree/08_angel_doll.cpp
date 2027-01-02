// 平面上先有 n 个点，再做 m 次操作
// 1 x y：多一个点 (x, y)
// 2 x y：离 (x, y) 最近的点有多远？距离是横着差多少，加上竖着差多少
// 第 108 章用 CDQ 分治做过，要先把操作全都读进来。这里来一个就做一个，用 K-D 树
// 对应原库：class205/Code06_AngelDoll1.java、class205/Code06_AngelDoll2.java
// 测试链接：https://www.luogu.com.cn/problem/P4169
//
// 输入：第一行 n m（最大 300000）；后面 n 行，每行一个点；再 m 行，每行一个操作。坐标 0 到 10^6
// 输出：每个 2 操作，打印一行答案
// 样例输入：
// 2 3
// 1 1
// 2 3
// 2 1 2
// 1 3 3
// 2 4 2
// 样例输出：
// 1
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 600005, INF = 1e9;
const double ALPHA = 0.7;

int n, m, root;
int x[N][2];
int ls[N], rs[N], sz[N];
int lo[N][2], hi[N][2];
int a[N], k;
int* bad;
int badD;
int p[2], ans;  // 问的点，和现在最近的有多远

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

// p 到 i 这一片，再近也有这么远
int atLeast(int i) {
    if (!i) return INF;
    int s = 0;
    for (int d = 0; d < 2; d++) s += max({lo[i][d] - p[d], p[d] - hi[i][d], 0});
    return s;
}

void ask(int i) {
    ans = min(ans, abs(p[0] - x[i][0]) + abs(p[1] - x[i][1]));
    int l = ls[i], r = rs[i], dl = atLeast(l), dr = atLeast(r);
    if (dl > dr) swap(l, r), swap(dl, dr);
    if (dl < ans) ask(l);
    if (dr < ans) ask(r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> x[i][0] >> x[i][1];
        a[i] = i;
    }
    for (int d = 0; d < 2; d++) lo[0][d] = INF, hi[0][d] = -INF;
    root = build(1, n, 0);  // 一开始就有的，一次分好，比一个一个地加省事
    while (m--) {
        int op;
        cin >> op >> p[0] >> p[1];
        if (op == 1) {
            int i = ++n;
            x[i][0] = p[0], x[i][1] = p[1];
            up(i);
            insert(root, i, 0);
            rebuild();
        } else {
            ans = INF;
            ask(root);
            cout << ans << "\n";
        }
    }
    return 0;
}
