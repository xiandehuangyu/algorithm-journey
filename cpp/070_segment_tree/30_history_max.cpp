// 数组 A 有 n 个数，B 一开始和 A 一样。每次操作完，B 的每个数都变成 max(B, A)，也就是记着 A 到过的最大的数
// 五种操作：A 的一段都加上 v；A 的一段里比 v 大的都变成 v；求 A 一段的和；问 A 一段里最大的数；问 B 一段里最大的数
// 对应原库：class114/Code05_MaximumMinimumHistory1.java、class114/Code05_MaximumMinimumHistory2.java
// 测试链接：https://www.luogu.com.cn/problem/P6242
//
// 输入：第一行 n 和 m（最大都是 500000）；第二行 n 个数；下面 m 行：1 x y v 是加上，2 x y v 是变小，3 x y 是求和，4 x y 是问 A 最大的，5 x y 是问 B 最大的
// 输出：每次问，输出一行
// 样例输入：
// 8 6
// 5 3 7 2 6 1 8 4
// 1 1 4 3
// 2 1 8 5
// 1 2 6 -4
// 5 1 4
// 4 1 4
// 3 1 8
// 样例输出：
// 10
// 5
// 15

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 500005;
const ll INF = 1e18;
int n, m, a[N];

// 和 29 比，多了三个数：hi、ph、qh
struct Node {
    ll sum, mx, se;
    int cnt;
    ll p, q;    // 欠孩子的：最大的那几个，一共要加 p；其他的，一共要加 q
    ll ph, qh;  // 欠着的这段时间里，加起来最多到过多少：最大的那几个是 ph，其他的是 qh
    ll hi;      // 这一段里，到过的最大的数
} t[N << 2];

void up(int i) {
    const Node &x = t[i << 1], &y = t[i << 1 | 1];
    Node& c = t[i];
    c.sum = x.sum + y.sum;
    c.mx = max(x.mx, y.mx);
    c.cnt = (x.mx == c.mx ? x.cnt : 0) + (y.mx == c.mx ? y.cnt : 0);
    c.se = max(x.mx == c.mx ? x.se : x.mx, y.mx == c.mx ? y.se : y.mx);
    c.hi = max(x.hi, y.hi);
}

// 最大的那几个加 p，路上最多到过 ph；其他的加 q，路上最多到过 qh
void lazy(int i, int len, ll p, ll q, ll ph, ll qh) {
    Node& c = t[i];
    // 前三行用的都是加之前的 mx、p、q，所以要放在前面
    c.hi = max(c.hi, c.mx + ph);  // 只看最大的那几个就够了，其他的数到过的，不会超过以前的 hi
    c.ph = max(c.ph, c.p + ph);   // 先前已经欠了 p，这一次在它上面又多到过 ph
    c.qh = max(c.qh, c.q + qh);
    c.sum += p * c.cnt + q * (len - c.cnt);
    c.mx += p;
    c.se += q;
    c.p += p;
    c.q += q;
}

void down(int i, int l, int r) {
    int L = i << 1, R = i << 1 | 1, mid = (l + r) >> 1;
    Node& c = t[i];
    ll mx = max(t[L].mx, t[R].mx);
    bool inL = t[L].mx == mx, inR = t[R].mx == mx;
    lazy(L, mid - l + 1, inL ? c.p : c.q, c.q, inL ? c.ph : c.qh, c.qh);
    lazy(R, r - mid, inR ? c.p : c.q, c.q, inR ? c.ph : c.qh, c.qh);
    c.p = c.q = c.ph = c.qh = 0;
}

void build(int i, int l, int r) {
    if (l == r) {
        t[i] = {a[l], a[l], -INF, 1, 0, 0, 0, 0, a[l]};
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i);
}

void add(int i, int l, int r, int x, int y, ll v) {
    if (x <= l && r <= y) {
        lazy(i, r - l + 1, v, v, v, v);
        return;
    }
    int mid = (l + r) >> 1;
    down(i, l, r);
    if (x <= mid) add(i << 1, l, mid, x, y, v);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, v);
    up(i);
}

void change(int i, int l, int r, int x, int y, ll v) {
    if (v >= t[i].mx) return;
    if (x <= l && r <= y && v > t[i].se) {
        ll d = v - t[i].mx;
        lazy(i, r - l + 1, d, 0, d, 0);
        return;
    }
    int mid = (l + r) >> 1;
    down(i, l, r);
    if (x <= mid) change(i << 1, l, mid, x, y, v);
    if (y > mid) change(i << 1 | 1, mid + 1, r, x, y, v);
    up(i);
}

// 三种问法走的路一样，一次全部拿回来：和，最大的，历史最大的
struct Ans {
    ll sum, mx, hi;
};

Ans query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return {t[i].sum, t[i].mx, t[i].hi};
    int mid = (l + r) >> 1;
    down(i, l, r);
    Ans p = {0, -INF, -INF}, q = p;
    if (x <= mid) p = query(i << 1, l, mid, x, y);
    if (y > mid) q = query(i << 1 | 1, mid + 1, r, x, y);
    return {p.sum + q.sum, max(p.mx, q.mx), max(p.hi, q.hi)};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    build(1, 1, n);
    while (m--) {
        int op, x, y, v;
        cin >> op >> x >> y;
        if (op <= 2) {
            cin >> v;
            if (op == 1) add(1, 1, n, x, y, v);
            else change(1, 1, n, x, y, v);
        } else {
            Ans c = query(1, 1, n, x, y);
            cout << (op == 3 ? c.sum : op == 4 ? c.mx : c.hi) << "\n";
        }
    }
    return 0;
}
