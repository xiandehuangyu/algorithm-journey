// k 维空间（k 是 2 或者 3），一开始一个点都没有。一共 3 种操作
// 1 A v：加一个点 A，点上的数是 v
// 2 A B v：A 和 B 当两个角，框出一块，里面每个点的数都加上 v
// 3 A B：A 和 B 当两个角，框出一块，里面的数一共是多少
// A、B 都是 k 个数。除了操作的种类，每个数都要先异或上一次的答案（一开始是 0），才是真的数
// 这个文件的做法：点接到最下面，哪里太歪就重新分；一块一起加，用懒标记
// 对应原库：class205/Code05_KdtLazyTag1.java、class205/Code05_KdtLazyTag2.java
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
const double ALPHA = 0.7;

int K, n, root;
long long x[N][3], v[N];
int ls[N], rs[N];
long long lo[N][3], hi[N][3];
int sz[N];
long long sum[N];
long long tag[N];  // 欠着的：i 自己已经加过了，下面的每个点，都还要加 tag[i]
int a[N], cnt;     // 重新分的时候，把这一片的点收集到 a[1]～a[cnt]
int* bad;
int badD;
long long L[3], R[3];

void up(int i) {
    sz[i] = sz[ls[i]] + sz[rs[i]] + 1;
    sum[i] = sum[ls[i]] + sum[rs[i]] + v[i];
    for (int d = 0; d < K; d++) {
        lo[i][d] = min(x[i][d], min(lo[ls[i]][d], lo[rs[i]][d]));
        hi[i][d] = max(x[i][d], max(hi[ls[i]][d], hi[rs[i]][d]));
    }
}

// i 这一片，每个点都加 t。下面的先欠着
// 没有孩子的时候，加的是 0 号：它有 0 个点，所以 sum[0] 还是 0，不碍事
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
    ls[i] = build(l, mid - 1, (d + 1) % K);  // 一共 K 维，轮流来分
    rs[i] = build(mid + 1, r, (d + 1) % K);
    up(i);
    return i;
}

void insert(int& i, int j, int d) {
    if (!i) {
        i = j;
        return;
    }
    down(i);  // 新来的不该加以前欠着的，所以要先还给老的点
    insert(x[j][d] <= x[i][d] ? ls[i] : rs[i], j, (d + 1) % K);
    up(i);
    if (max(sz[ls[i]], sz[rs[i]]) > ALPHA * sz[i]) bad = &i, badD = d;
}

void collect(int i) {
    if (!i) return;
    down(i);  // 马上就要换一种分法了，下面的点会换到别人那里去，所以欠着的要先还清
    a[++cnt] = i;
    collect(ls[i]);
    collect(rs[i]);
}

void rebuild() {
    if (!bad) return;
    cnt = 0;
    collect(*bad);
    *bad = build(1, cnt, badD);
    bad = nullptr;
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
            up(i);
            insert(root, i, 0);
            rebuild();
        } else {
            for (int d = 0; d < K; d++) L[d] = read();
            for (int d = 0; d < K; d++) R[d] = read();
            if (op == 2) {
                add(root, read());
            } else {
                last = ask(root);
                cout << last << "\n";
            }
        }
    }
    return 0;
}
