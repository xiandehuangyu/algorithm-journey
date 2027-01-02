// 一条直线上有 n 个村庄，最多选 k 个村庄建基站。在第 i 个村庄建，要花 c 块
// 离第 i 个村庄不超过 s 的地方有基站，它就有信号；没有信号，要赔 w 块。最少一共花多少
// 对应原库：class131/Code06_StationLocation.java
// 测试链接：https://www.luogu.com.cn/problem/P2605
//
// 输入：第一行 n k；第二行 n - 1 个数，第 2 个到第 n 个村庄离第 1 个有多远，越来越大；接着三行，每行 n 个数，是每个村庄的 c、s、w
// n 最大 2 万，k 最大 100，距离和 s 最大 10 亿，c 和 w 最大 1 万
// 输出：最少花多少
// 样例输入：
// 3 2
// 1 2
// 2 3 2
// 1 1 0
// 10 20 30
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 20005, INF = 1e9;
int n, k, d[N], c[N], s[N], w[N];
int lef[N];           // 第 i 个村庄，左边最远从第几个村庄开始，建了基站它就有信号
vector<int> miss[N];  // miss[i]：有的村庄，右边最远到第 i 个。再往右建，它就收不到了
int f[N];             // f[i]：最后一个基站建在第 i 个村庄，前 i 个村庄最少花多少
// 线段树，管着 j = 0 到 n。第 j 格是：上一个基站在 j，下一个在 i，i 左边的村庄最少花多少
int mn[N << 2], tag[N << 2];

void lazy(int i, int v) {
    mn[i] += v;
    tag[i] += v;
}

void down(int i) {
    if (tag[i] == 0) return;
    lazy(i << 1, tag[i]);
    lazy(i << 1 | 1, tag[i]);
    tag[i] = 0;
}

void build(int i, int l, int r) {
    tag[i] = 0;
    if (l == r) {
        mn[i] = f[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    mn[i] = min(mn[i << 1], mn[i << 1 | 1]);
}

void add(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) {
        lazy(i, v);
        return;
    }
    int mid = (l + r) >> 1;
    down(i);
    if (x <= mid) add(i << 1, l, mid, x, y, v);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, v);
    mn[i] = min(mn[i << 1], mn[i << 1 | 1]);
}

int query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return mn[i];
    int mid = (l + r) >> 1, v = INT_MAX;
    down(i);
    if (x <= mid) v = min(v, query(i << 1, l, mid, x, y));
    if (y > mid) v = min(v, query(i << 1 | 1, mid + 1, r, x, y));
    return v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    for (int i = 2; i <= n; i++) cin >> d[i];
    for (int i = 1; i <= n; i++) cin >> c[i];
    for (int i = 1; i <= n; i++) cin >> s[i];
    for (int i = 1; i <= n; i++) cin >> w[i];
    for (int i = 1; i <= n; i++) {
        lef[i] = lower_bound(d + 1, d + n + 1, d[i] - s[i]) - d;
        miss[upper_bound(d + 1, d + n + 1, d[i] + s[i]) - d - 1].push_back(i);
    }
    n++;  // 最右边多加一个村庄，在很远的地方，不花钱，规定最后一个基站建在这里
    // 一个基站都没有建的时候，只有 f[0] 是 0。第 0 个村庄也是假的，在左边很远的地方
    fill(f + 1, f + n + 1, INF);
    // 每一轮，最多可以多建一个。加上假的那个，一共 k + 1 轮
    for (int t = 1; t <= k + 1; t++) {
        build(1, 0, n);  // 用上一轮的 f
        for (int i = 1; i <= n; i++) {
            f[i] = query(1, 0, n, 0, i - 1) + c[i];
            // 下一个基站，要到 i 的右边去了。miss[i] 里的村庄，右边的基站再也管不到它们
            // 上一个基站如果也太远，在 lef[x] 的左边，就要赔钱
            for (int x : miss[i]) add(1, 0, n, 0, lef[x] - 1, w[x]);
        }
    }
    cout << f[n] << "\n";
    return 0;
}
