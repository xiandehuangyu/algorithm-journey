// 数组有 n 个数。六种操作：一段都加上 v；一段里比 v 小的都变成 v；一段里比 v 大的都变成 v；求和；问最大的；问最小的
// 对应原库：class114/Code06_FakestPlayer1.java、class114/Code06_FakestPlayer2.java
// 测试链接：https://www.luogu.com.cn/problem/P10639
//
// 输入：第一行 n（最大 500000）；第二行 n 个数；第三行 m（最大 500000）；下面 m 行：前三种操作是 op x y v，后三种是 op x y，op 从 1 到 6，就是上面的顺序
// 输出：每次问，输出一行
// 样例输入：
// 8
// 5 3 7 2 6 1 8 4
// 6
// 2 1 6 3
// 3 3 8 6
// 1 1 4 -2
// 4 1 8
// 5 5 7
// 6 1 8
// 样例输出：
// 28
// 6
// 1

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 500005;
const ll INF = 1e18;
int n, m, a[N];

// 28 只记了最大的这一边，这里最小的那一边也要记，两边是对称的
struct Node {
    ll sum;
    ll mx, mx2, mn, mn2;  // 最大的，第二大的（没有就是 -INF）；最小的，第二小的（没有就是 INF）
    int cx, cn;           // 最大的有几个，最小的有几个
    ll tag;               // 欠孩子的：每个都要加 tag
} t[N << 2];

void up(int i) {
    const Node &p = t[i << 1], &q = t[i << 1 | 1];
    Node& c = t[i];
    c.sum = p.sum + q.sum;
    c.mx = max(p.mx, q.mx);
    c.cx = (p.mx == c.mx ? p.cx : 0) + (q.mx == c.mx ? q.cx : 0);
    c.mx2 = max(p.mx == c.mx ? p.mx2 : p.mx, q.mx == c.mx ? q.mx2 : q.mx);
    c.mn = min(p.mn, q.mn);
    c.cn = (p.mn == c.mn ? p.cn : 0) + (q.mn == c.mn ? q.cn : 0);
    c.mn2 = min(p.mn == c.mn ? p.mn2 : p.mn, q.mn == c.mn ? q.mn2 : q.mn);
}

void lazyAdd(int i, int len, ll v) {
    Node& c = t[i];
    c.sum += v * len;
    c.mx += v, c.mx2 += v, c.mn += v, c.mn2 += v;
    c.tag += v;
}

// 最大的那几个变成 v，v 比第二大的还大
void lazyMin(int i, ll v) {
    Node& c = t[i];
    if (v >= c.mx) return;
    c.sum -= (c.mx - v) * c.cx;
    if (c.mn == c.mx) c.mn = v;         // 这一段只有一种数，它也是最小的，要一起改
    else if (c.mn2 == c.mx) c.mn2 = v;  // 这一段只有两种数，它也是第二小的，要一起改
    c.mx = v;
}

// 最小的那几个变成 v，v 比第二小的还小。和上面对称
void lazyMax(int i, ll v) {
    Node& c = t[i];
    if (v <= c.mn) return;
    c.sum += (v - c.mn) * c.cn;
    if (c.mx == c.mn) c.mx = v;
    else if (c.mx2 == c.mn) c.mx2 = v;
    c.mn = v;
}

void down(int i, int l, int r) {
    int L = i << 1, R = i << 1 | 1, mid = (l + r) >> 1;
    if (t[i].tag) {
        lazyAdd(L, mid - l + 1, t[i].tag);
        lazyAdd(R, r - mid, t[i].tag);
        t[i].tag = 0;
    }
    // 加完以后，孩子里比 mx 大的，比 mn 小的，就是还不知道的
    for (int c : {L, R}) {
        lazyMin(c, t[i].mx);
        lazyMax(c, t[i].mn);
    }
}

void build(int i, int l, int r) {
    if (l == r) {
        t[i] = {a[l], a[l], -INF, a[l], INF, 1, 1, 0};
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i);
}

// op：1 是加上 v，2 是比 v 小的变成 v，3 是比 v 大的变成 v
void update(int i, int l, int r, int x, int y, int op, ll v) {
    if (op == 2 && v <= t[i].mn) return;  // 没有要变的
    if (op == 3 && v >= t[i].mx) return;
    if (x <= l && r <= y) {
        if (op == 1) return lazyAdd(i, r - l + 1, v);
        if (op == 2 && v < t[i].mn2) return lazyMax(i, v);  // 只有最小的那几个会变
        if (op == 3 && v > t[i].mx2) return lazyMin(i, v);  // 只有最大的那几个会变
    }
    int mid = (l + r) >> 1;
    down(i, l, r);
    if (x <= mid) update(i << 1, l, mid, x, y, op, v);
    if (y > mid) update(i << 1 | 1, mid + 1, r, x, y, op, v);
    up(i);
}

struct Ans {
    ll sum, mx, mn;
};

Ans query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return {t[i].sum, t[i].mx, t[i].mn};
    int mid = (l + r) >> 1;
    down(i, l, r);
    Ans p = {0, -INF, INF}, q = p;
    if (x <= mid) p = query(i << 1, l, mid, x, y);
    if (y > mid) q = query(i << 1 | 1, mid + 1, r, x, y);
    return {p.sum + q.sum, max(p.mx, q.mx), min(p.mn, q.mn)};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    build(1, 1, n);
    cin >> m;
    while (m--) {
        int op, x, y, v;
        cin >> op >> x >> y;
        if (op <= 3) {
            cin >> v;
            update(1, 1, n, x, y, op, v);
        } else {
            Ans c = query(1, 1, n, x, y);
            cout << (op == 4 ? c.sum : op == 5 ? c.mx : c.mn) << "\n";
        }
    }
    return 0;
}
