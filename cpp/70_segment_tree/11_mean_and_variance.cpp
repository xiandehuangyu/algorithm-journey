// 数组有 n 个小数。三种操作：第 x 个到第 y 个都加上 v；问这一段的平均数；问这一段的方差
// 对应原库：class112/Code04_MeanVariance1.java、class112/Code04_MeanVariance2.java、class112/Code04_DoubleString.java
// 测试链接：https://www.luogu.com.cn/problem/P1471
//
// 输入：第一行 n 和 m（最大都是 100000）；第二行 n 个小数；下面 m 行：1 x y v 是加，2 x y 问平均数，3 x y 问方差
// 输出：每次问，输出一行，保留 4 位小数
// 样例输入：
// 5 4
// 1 5 4 2 3
// 2 1 4
// 3 1 4
// 1 1 2 1.5
// 3 1 4
// 样例输出：
// 3.0000
// 2.5000
// 3.0625

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, m;
double a[N];
double s1[N << 2], s2[N << 2];  // 这一段的和；这一段每个数的平方，加起来的和
double tag[N << 2];

void up(int i) {
    s1[i] = s1[i << 1] + s1[i << 1 | 1];
    s2[i] = s2[i << 1] + s2[i << 1 | 1];
}

// (a + v) 的平方 = a 的平方 + 2v × a + v 的平方。每个数都这样，加起来就是下面的式子
void lazy(int i, int len, double v) {
    s2[i] += 2 * v * s1[i] + v * v * len;  // 用的是没有加 v 之前的和，所以要先算 s2，再改 s1
    s1[i] += v * len;
    tag[i] += v;
}

void down(int i, int l, int r) {
    if (tag[i] == 0) return;
    int mid = (l + r) >> 1;
    lazy(i << 1, mid - l + 1, tag[i]);
    lazy(i << 1 | 1, r - mid, tag[i]);
    tag[i] = 0;
}

void build(int i, int l, int r) {
    if (l == r) {
        s1[i] = a[l];
        s2[i] = a[l] * a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i);
}

void add(int i, int l, int r, int x, int y, double v) {
    if (x <= l && r <= y) {
        lazy(i, r - l + 1, v);
        return;
    }
    int mid = (l + r) >> 1;
    down(i, l, r);
    if (x <= mid) add(i << 1, l, mid, x, y, v);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, v);
    up(i);
}

// 一次拿两个数：和，平方的和
pair<double, double> query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return {s1[i], s2[i]};
    int mid = (l + r) >> 1;
    down(i, l, r);
    pair<double, double> p, q;
    if (x <= mid) p = query(i << 1, l, mid, x, y);
    if (y > mid) q = query(i << 1 | 1, mid + 1, r, x, y);
    return {p.first + q.first, p.second + q.second};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];  // 输入里可能有 1e5 这样的写法，C++ 直接就能读
    build(1, 1, n);
    cout << fixed << setprecision(4);
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1) {
            double v;
            cin >> v;
            add(1, 1, n, x, y, v);
        } else {
            auto [sum, square] = query(1, 1, n, x, y);
            int len = y - x + 1;
            double mean = sum / len;
            if (op == 2) cout << mean << "\n";
            else cout << max(0.0, square / len - mean * mean) << "\n";  // 方差不会是负的。小数有误差，可能算出 -0.0000，所以和 0 比一下
        }
    }
    return 0;
}
