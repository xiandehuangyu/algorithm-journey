// 有 n 块巧克力，第 i 块有牛奶 x、可可 y，好吃的程度是 h
// 来了 m 个人，每个人有 a、b、c：a * x + b * y < c 的巧克力，才不嫌甜。能吃的那些，h 一共是多少？
// 对应原库：class205/Code03_ChocolateKingdom1.java、class205/Code03_ChocolateKingdom2.java
// 测试链接：https://www.luogu.com.cn/problem/P4475
//
// 输入：第一行 n m（最大 50000）；后面 n 行，每行 x y h；后面 m 行，每行 a b c。a、b、x、y 在 -10^9 到 10^9 之间
// 输出：m 行，每行一个和
// 样例输入：
// 3 3
// 1 2 5
// 3 1 4
// 2 2 1
// 2 1 6
// 1 3 5
// 1 3 7
// 样例输出：
// 5
// 0
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;
const long long INF = 4e18;

int n, m;
long long x[N][2], h[N];
int ls[N], rs[N];
long long lo[N][2], hi[N][2];
long long sum[N];  // i 这一片，h 一共是多少
int a[N];
long long w[2], c;  // 现在这个人的 a、b、c：w[0] 是 a，w[1] 是 b

void up(int i) {
    sum[i] = h[i] + sum[ls[i]] + sum[rs[i]];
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

// i 这一片里，不嫌甜的，h 一共是多少
long long ask(int i) {
    if (!i) return 0;
    long long mn = 0, mx = 0;  // 这一片，最不甜也有多甜，最甜也就多甜
    for (int d = 0; d < 2; d++) {
        long long p = w[d] * lo[i][d], q = w[d] * hi[i][d];
        mn += min(p, q);  // w 是负数的时候，坐标大的反而小，所以两头都要算
        mx += max(p, q);
    }
    if (mn >= c) return 0;
    if (mx < c) return sum[i];
    bool ok = w[0] * x[i][0] + w[1] * x[i][1] < c;
    return (ok ? h[i] : 0) + ask(ls[i]) + ask(rs[i]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> x[i][0] >> x[i][1] >> h[i];
        a[i] = i;
    }
    for (int d = 0; d < 2; d++) lo[0][d] = INF, hi[0][d] = -INF;
    int root = build(1, n, 0);
    while (m--) {
        cin >> w[0] >> w[1] >> c;
        cout << ask(root) << "\n";
    }
    return 0;
}
