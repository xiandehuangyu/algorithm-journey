// 有 n 个元素，每个有 a、b、c 三个数。f(i) 是：除了 i 自己，三个数都不超过 i 的元素有几个
// 问 f(i) 等于 0、1、2……n-1 的，各有几个
// 第 108 章用 CDQ 分治做过。这里：a 先排好，从小到大放进 K-D 树，b 和 c 交给 K-D 树来问
// 对应原库：class205/Code07_3DPartialOrder1.java、class205/Code07_3DPartialOrder2.java
// 测试链接：https://www.luogu.com.cn/problem/P3810
//
// 输入：第一行 n k（n 最大 10^5，k 最大 2*10^5）；后面 n 行，每行 a b c，都在 1 到 k 之间
// 输出：n 行，第 d+1 行是 f(i) 等于 d 的有几个
// 样例输入：
// 10 3
// 3 3 3
// 2 3 3
// 2 3 1
// 3 1 1
// 3 1 2
// 1 3 1
// 1 1 2
// 1 2 2
// 1 3 2
// 1 2 1
// 样例输出：
// 3
// 1
// 3
// 0
// 1
// 0
// 1
// 0
// 0
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, INF = 1e9;
const double ALPHA = 0.7;

int n, root;
array<int, 3> e[N];  // 一个元素的 a、b、c
int x[N][2];         // 放在平面上：横坐标是 b，纵坐标是 c
int ls[N], rs[N], sz[N];
int lo[N][2], hi[N][2];
int a[N], k;
int* bad;
int badD;
int R[2];    // 要问的矩形，右上角在哪里。左边和下面都没有限制
int cnt[N];  // cnt[d]：f(i) 等于 d 的有几个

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

// i 这一片里，b 和 c 都不超过 R 的有几个
int ask(int i) {
    if (lo[i][0] > R[0] || lo[i][1] > R[1]) return 0;        // 最小的都超过了
    if (hi[i][0] <= R[0] && hi[i][1] <= R[1]) return sz[i];  // 最大的都没有超过
    return (x[i][0] <= R[0] && x[i][1] <= R[1]) + ask(ls[i]) + ask(rs[i]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int V;
    cin >> n >> V;  // V 是最大的数，用不到
    for (int i = 1; i <= n; i++) cin >> e[i][0] >> e[i][1] >> e[i][2];
    sort(e + 1, e + n + 1);
    for (int d = 0; d < 2; d++) lo[0][d] = INF, hi[0][d] = -INF;
    for (int l = 1, r; l <= n; l = r + 1) {
        // a 一样的是 l～r，互相都要算，所以要全都放进去了，再来问
        for (r = l; r <= n && e[r][0] == e[l][0]; r++) {
            x[r][0] = e[r][1], x[r][1] = e[r][2];
            up(r);
            insert(root, r, 0);
            rebuild();
        }
        r--;
        for (int i = l; i <= r; i++) {
            R[0] = e[i][1], R[1] = e[i][2];
            cnt[ask(root) - 1]++;  // 自己也在里面，要减掉
        }
    }
    for (int d = 0; d < n; d++) cout << cnt[d] << "\n";
    return 0;
}
