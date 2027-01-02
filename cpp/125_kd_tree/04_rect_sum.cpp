// 一个很大的棋盘，一开始每一格都是 0。一共 3 种操作
// 1 x y v：格子 (x, y) 加上 v
// 2 x1 y1 x2 y2：左下角是 (x1, y1)、右上角是 (x2, y2) 的矩形里，一共是多少
// 3：结束
// 除了操作的种类，每个数都要先异或上一次的答案（一开始是 0），才是真的数：问一次，答一次，不能先全读进来
// 这个文件的做法：点直接接到 K-D 树的最下面，哪里太歪了，就把哪里重新分一遍
// 对应原库：class205/Code04_SimpleProblem1.java、class205/Code04_SimpleProblem2.java
// 测试链接：https://www.luogu.com.cn/problem/P4148
//
// 输入：第一行是棋盘有多大（最大 500000）；后面每行一个操作，最多 200000 个。答案不超过 int
// 输出：每个 2 操作，打印一行答案
// 样例输入：
// 4
// 1 2 3 3
// 2 1 1 3 3
// 1 1 1 1
// 2 1 1 0 7
// 3
// 样例输出：
// 3
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, INF = 1e9;
const double ALPHA = 0.7;  // 有一边的点数，超过一共的 0.7 倍，就算太歪

int n, root;
int x[N][2], v[N];
int ls[N], rs[N];
int lo[N][2], hi[N][2];
int sz[N], sum[N];  // i 这一片有几个点，v 一共是多少
int a[N], k;        // 重新分的时候，把这一片的点收集到 a[1]～a[k]
int* bad;           // 太歪的地方在哪里，有好几处就记最上面的
int badD;           // 那一层，是按第几维分的
int L[2], R[2];     // 要问的矩形：左下角、右上角

void up(int i) {
    sz[i] = sz[ls[i]] + sz[rs[i]] + 1;
    sum[i] = sum[ls[i]] + sum[rs[i]] + v[i];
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

// 把第 j 个点，接到 i 这一片里。i 前面有 &，它就是父亲的 ls 或者 rs（或者 root）本身
void insert(int& i, int j, int d) {
    if (!i) {
        i = j;
        return;
    }
    insert(x[j][d] <= x[i][d] ? ls[i] : rs[i], j, !d);
    up(i);
    if (max(sz[ls[i]], sz[rs[i]]) > ALPHA * sz[i]) bad = &i, badD = d;  // 从下往上看，后记的更靠上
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
    *bad = build(1, k, badD);  // 原来这一层按哪一维分，还是按哪一维
    bad = nullptr;
}

// i 这一片的框，和矩形比：0 是碰不到，2 是整个在矩形里面，1 是只碰到一部分
int cover(int i) {
    int s = 2;
    for (int d = 0; d < 2; d++) {
        if (hi[i][d] < L[d] || R[d] < lo[i][d]) return 0;
        if (lo[i][d] < L[d] || R[d] < hi[i][d]) s = 1;
    }
    return s;
}

// 点 i 自己，在不在矩形里
bool in(int i) {
    return L[0] <= x[i][0] && x[i][0] <= R[0] && L[1] <= x[i][1] && x[i][1] <= R[1];
}

int ask(int i) {
    int c = cover(i);  // 0 号是空的，它的框和什么都碰不到，所以不用另外判断
    if (c == 0) return 0;
    if (c == 2) return sum[i];
    return (in(i) ? v[i] : 0) + ask(ls[i]) + ask(rs[i]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int d = 0; d < 2; d++) lo[0][d] = INF, hi[0][d] = -INF;
    int board, op, last = 0;
    cin >> board;  // 棋盘有多大，用不到
    while (cin >> op && op != 3) {
        if (op == 1) {
            int i = ++n;
            cin >> x[i][0] >> x[i][1] >> v[i];
            x[i][0] ^= last, x[i][1] ^= last, v[i] ^= last;
            up(i);
            insert(root, i, 0);
            rebuild();
        } else {
            cin >> L[0] >> L[1] >> R[0] >> R[1];
            for (int d = 0; d < 2; d++) L[d] ^= last, R[d] ^= last;
            last = ask(root);
            cout << last << "\n";
        }
    }
    return 0;
}
