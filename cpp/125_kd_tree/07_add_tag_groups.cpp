// 题目和 06 一样：加点，一块一起加，问一块里一共是多少，问一次答一次
// 这个文件换一种做法：存很多棵 K-D 树，每棵都正好有 1、2、4、8……个点，两棵一样大就合成一棵
// 对应原库：class205/Code05_KdtLazyTag3.java、class205/Code05_KdtLazyTag4.java
// 测试链接：https://www.luogu.com.cn/problem/P14312
//
// 输入：第一行 k m（k 是 2，m 最大 150000；k 是 3，m 最大 100000）；后面 m 行，每行一个操作。坐标 1 到 10^18
// 输出：每个 3 操作，打印一行答案
// 样例输入：
// 2 10
// 1 1 4 2
// 3 1 5 5 5
// 1 4 2 5
// 1 2 4 2
// 2 1 3 3 4 2
// 3 2 4 5 4
// 3 5 6 0 7
// 1 7 4 7
// 3 7 7 6 1
// 3 5 6 0 0
// 样例输出：
// 0
// 4
// 5
// 4
// 13

#include <bits/stdc++.h>
using namespace std;

const int N = 150005;
const long long INF = 2e18;

int K, n;
int root[20];  // root[p]：正好有 2^p 个点的那棵树，0 表示现在没有
long long x[N][3], v[N];
int ls[N], rs[N];
long long lo[N][3], hi[N][3];
int sz[N];
long long sum[N], tag[N];
int a[N];
long long L[3], R[3];

void up(int i) {
    sz[i] = sz[ls[i]] + sz[rs[i]] + 1;
    sum[i] = sum[ls[i]] + sum[rs[i]] + v[i];
    for (int d = 0; d < K; d++) {
        lo[i][d] = min(x[i][d], min(lo[ls[i]][d], lo[rs[i]][d]));
        hi[i][d] = max(x[i][d], max(hi[ls[i]][d], hi[rs[i]][d]));
    }
}

void give(int i, long long t) {
    v[i] += t;
    sum[i] += t * sz[i];
    tag[i] += t;
}

void down(int i) {
    if (!tag[i]) return;
    give(ls[i], tag[i]);
    give(rs[i], tag[i]);
    tag[i] = 0;
}

int build(int l, int r, int d) {
    if (l > r) return 0;
    int mid = (l + r) / 2;
    nth_element(a + l, a + mid, a + r + 1, [d](int i, int j) { return x[i][d] < x[j][d]; });
    int i = a[mid];
    ls[i] = build(l, mid - 1, (d + 1) % K);
    rs[i] = build(mid + 1, r, (d + 1) % K);
    up(i);
    return i;
}

// 这棵树要拆了，欠着的全都还清
void clean(int i) {
    if (!i) return;
    down(i);
    clean(ls[i]);
    clean(rs[i]);
}

void addPoint() {
    a[n] = n;
    int p = 0;
    while (root[p]) {
        clean(root[p]);
        root[p++] = 0;
    }
    root[p] = build(n - (1 << p) + 1, n, 0);
}

int cover(int i) {
    int s = 2;
    for (int d = 0; d < K; d++) {
        if (hi[i][d] < L[d] || R[d] < lo[i][d]) return 0;
        if (lo[i][d] < L[d] || R[d] < hi[i][d]) s = 1;
    }
    return s;
}

bool in(int i) {
    for (int d = 0; d < K; d++)
        if (x[i][d] < L[d] || R[d] < x[i][d]) return false;
    return true;
}

void add(int i, long long t) {
    int c = cover(i);
    if (c == 0) return;
    if (c == 2) {
        give(i, t);
        return;
    }
    down(i);
    if (in(i)) v[i] += t;
    add(ls[i], t);
    add(rs[i], t);
    up(i);
}

long long ask(int i) {
    int c = cover(i);
    if (c == 0) return 0;
    if (c == 2) return sum[i];
    down(i);
    return (in(i) ? v[i] : 0) + ask(ls[i]) + ask(rs[i]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m;
    cin >> K >> m;
    for (int d = 0; d < K; d++) lo[0][d] = INF, hi[0][d] = -INF;
    long long last = 0;
    auto read = [&]() {
        long long t;
        cin >> t;
        return t ^ last;
    };
    while (m--) {
        int op;
        cin >> op;
        if (op == 1) {
            int i = ++n;
            for (int d = 0; d < K; d++) x[i][d] = read();
            v[i] = read();
            addPoint();
        } else {
            for (int d = 0; d < K; d++) L[d] = read();
            for (int d = 0; d < K; d++) R[d] = read();
            if (op == 2) {
                long long t = read();
                for (int i : root) add(i, t);
            } else {
                last = 0;
                for (int i : root) last += ask(i);
                cout << last << "\n";
            }
        }
    }
    return 0;
}
