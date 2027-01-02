// 数组有 n 个数。四种操作：一段都加上 v；一段里比 v 大的都变成 v；问一段里最大的数；求一段的和
// 对应原库：class114/Code04_SegmentTreeAddSetminQueryMaxSum.java
// 没有测试链接，原库是用对数器检查的
//
// 输入：第一行 n 和 m；第二行 n 个数；下面 m 行：1 x y v 是加上，2 x y v 是变小，3 x y 是问最大的，4 x y 是求和
// 输出：每次问，输出一行
// 样例输入：
// 8 5
// 5 3 7 2 6 1 8 4
// 2 1 8 6
// 1 3 6 2
// 4 1 8
// 2 4 7 5
// 4 4 7
// 样例输出：
// 41
// 17

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 500005;
const ll INF = 1e18;
int n, m;
ll a[N];

// 一段里的数分成两种：最大的那几个，和其他的。两种加的数可以不一样，所以账也要分开记
struct Node {
    ll sum, mx, se;  // 和；最大的数；第二大的数，没有就是 -INF
    int cnt;         // 最大的数有几个
    ll p, q;         // 欠孩子的：最大的那几个要加 p，其他的要加 q
} t[N << 2];

void up(int i) {
    const Node &x = t[i << 1], &y = t[i << 1 | 1];
    Node& c = t[i];
    c.sum = x.sum + y.sum;
    c.mx = max(x.mx, y.mx);
    c.cnt = (x.mx == c.mx ? x.cnt : 0) + (y.mx == c.mx ? y.cnt : 0);
    c.se = max(x.mx == c.mx ? x.se : x.mx, y.mx == c.mx ? y.se : y.mx);
}

// 这一段里，最大的那几个都加 p，其他的都加 q
void lazy(int i, int len, ll p, ll q) {
    Node& c = t[i];
    c.sum += p * c.cnt + q * (len - c.cnt);
    c.mx += p;
    c.se += q;  // 没有第二大的时候是 -INF，加了也还是非常小，不影响
    c.p += p;
    c.q += q;
}

void down(int i, int l, int r) {
    int L = i << 1, R = i << 1 | 1, mid = (l + r) >> 1;
    ll p = t[i].p, q = t[i].q;
    // 整段最大的数在哪个孩子里？要用两个孩子的来比。t[i].mx 已经加过了，孩子还没有加，不能和它比
    ll mx = max(t[L].mx, t[R].mx);
    bool inL = t[L].mx == mx, inR = t[R].mx == mx;
    lazy(L, mid - l + 1, inL ? p : q, q);  // 不在这个孩子里，那它所有的数，都是"其他的"
    lazy(R, r - mid, inR ? p : q, q);
    t[i].p = t[i].q = 0;
}

void build(int i, int l, int r) {
    if (l == r) {
        t[i] = {a[l], a[l], -INF, 1, 0, 0};
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i);
}

void add(int i, int l, int r, int x, int y, ll v) {
    if (x <= l && r <= y) {
        lazy(i, r - l + 1, v, v);  // 两种都加 v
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
        lazy(i, r - l + 1, v - t[i].mx, 0);  // 最大的变成 v，就是加上 v - mx；其他的不动
        return;
    }
    int mid = (l + r) >> 1;
    down(i, l, r);
    if (x <= mid) change(i << 1, l, mid, x, y, v);
    if (y > mid) change(i << 1 | 1, mid + 1, r, x, y, v);
    up(i);
}

ll queryMax(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[i].mx;
    int mid = (l + r) >> 1;
    down(i, l, r);
    ll ans = -INF;
    if (x <= mid) ans = max(ans, queryMax(i << 1, l, mid, x, y));
    if (y > mid) ans = max(ans, queryMax(i << 1 | 1, mid + 1, r, x, y));
    return ans;
}

ll querySum(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[i].sum;
    int mid = (l + r) >> 1;
    down(i, l, r);
    ll ans = 0;
    if (x <= mid) ans += querySum(i << 1, l, mid, x, y);
    if (y > mid) ans += querySum(i << 1 | 1, mid + 1, r, x, y);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    build(1, 1, n);
    while (m--) {
        int op, x, y;
        ll v;
        cin >> op >> x >> y;
        if (op <= 2) cin >> v;
        if (op == 1) add(1, 1, n, x, y, v);
        else if (op == 2) change(1, 1, n, x, y, v);
        else if (op == 3) cout << queryMax(1, 1, n, x, y) << "\n";
        else cout << querySum(1, 1, n, x, y) << "\n";
    }
    return 0;
}
