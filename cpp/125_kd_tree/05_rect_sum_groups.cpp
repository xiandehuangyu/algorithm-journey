// 题目和 04 一样：格子加上一个数，问矩形里一共是多少，问一次答一次
// 这个文件换一种做法：存很多棵 K-D 树，每棵都正好有 1、2、4、8……个点，两棵一样大就合成一棵
// 对应原库：class205/Code04_SimpleProblem3.java、class205/Code04_SimpleProblem4.java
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

int n;
int root[20];  // root[p]：正好有 2^p 个点的那棵树，0 表示现在没有
int x[N][2], v[N];
int ls[N], rs[N];
int lo[N][2], hi[N][2];
int sum[N];
int a[N];  // 一棵树的点，在 a 里总是连着的一段：后来的树，在更后面
int L[2], R[2];

void up(int i) {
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

// 第 n 个点来了。它先自己当一棵，有一样大的就合起来，一直合到没有一样大的
void add() {
    a[n] = n;
    int p = 0;
    while (root[p]) root[p++] = 0;            // 1、2、4……都在，就都拿掉：加上新来的，正好凑成 2^p 个
    root[p] = build(n - (1 << p) + 1, n, 0);  // 拿掉的那几棵，就是 a 里最后的 2^p 个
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

int ask(int i) {
    int c = cover(i);
    if (c == 0) return 0;
    if (c == 2) return sum[i];
    return (in(i) ? v[i] : 0) + ask(ls[i]) + ask(rs[i]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int d = 0; d < 2; d++) lo[0][d] = INF, hi[0][d] = -INF;
    int board, op, last = 0;
    cin >> board;
    while (cin >> op && op != 3) {
        if (op == 1) {
            int i = ++n;
            cin >> x[i][0] >> x[i][1] >> v[i];
            x[i][0] ^= last, x[i][1] ^= last, v[i] ^= last;
            add();
        } else {
            cin >> L[0] >> L[1] >> R[0] >> R[1];
            for (int d = 0; d < 2; d++) L[d] ^= last, R[d] ^= last;
            last = 0;
            for (int i : root) last += ask(i);  // 每棵树都问一遍，加起来
            cout << last << "\n";
        }
    }
    return 0;
}
