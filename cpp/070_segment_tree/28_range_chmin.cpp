// 数组有 n 个数。三种操作：第 x 个到第 y 个，比 v 大的都变成 v；问一段里最大的数；求一段的和
// 对应原库：class114/Code03_SegmentTreeSetminQueryMaxSum1.java、class114/Code03_SegmentTreeSetminQueryMaxSum2.java
// 测试链接：https://acm.hdu.edu.cn/showproblem.php?pid=5306
//
// 输入：第一行 T，有 T 组。每组第一行 n 和 m（最大都是 1000000）；第二行 n 个数，都不是负数；下面 m 行：0 x y v 是变小，1 x y 是问最大的，2 x y 是求和
// 输出：每次问，输出一行
// 样例输入：
// 1
// 8 5
// 5 3 7 2 6 1 8 4
// 0 1 8 6
// 2 1 8
// 0 1 4 4
// 1 1 5
// 2 1 4
// 样例输出：
// 33
// 6
// 13

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 1000005;
int n, m, a[N];

struct Node {
    ll sum;
    int mx, se, cnt;  // 最大的数；第二大的数（比 mx 小，没有就是 -1）；最大的数有几个
} t[N << 2];

void up(int i) {
    const Node &p = t[i << 1], &q = t[i << 1 | 1];
    Node& c = t[i];
    c.sum = p.sum + q.sum;
    c.mx = max(p.mx, q.mx);
    c.cnt = (p.mx == c.mx ? p.cnt : 0) + (q.mx == c.mx ? q.cnt : 0);
    // 每个孩子派一个数出来比：自己最大的，如果就是整段最大的，那就派第二大的；不然就派最大的
    c.se = max(p.mx == c.mx ? p.se : p.mx, q.mx == c.mx ? q.se : q.mx);
}

// 这一段里最大的那几个，都变成 v。只有 v 比第二大的还大，才能这样算
void lazy(int i, int v) {
    if (v >= t[i].mx) return;
    t[i].sum -= (ll)(t[i].mx - v) * t[i].cnt;
    t[i].mx = v;
}

// 不用另外存账：孩子里比 mx 大的，就是还不知道的，把它们变成 mx
void down(int i) {
    lazy(i << 1, t[i].mx);
    lazy(i << 1 | 1, t[i].mx);
}

void build(int i, int l, int r) {
    if (l == r) {
        t[i] = {a[l], a[l], -1, 1};
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i);
}

void change(int i, int l, int r, int x, int y, int v) {
    if (v >= t[i].mx) return;  // 没有比 v 大的，什么也不会变
    if (x <= l && r <= y && v > t[i].se) {
        lazy(i, v);  // 只有最大的那几个会变，知道有几个，一下子就能算好
        return;
    }
    int mid = (l + r) >> 1;
    down(i);
    if (x <= mid) change(i << 1, l, mid, x, y, v);
    if (y > mid) change(i << 1 | 1, mid + 1, r, x, y, v);
    up(i);
}

int queryMax(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[i].mx;
    int mid = (l + r) >> 1, ans = 0;
    down(i);
    if (x <= mid) ans = max(ans, queryMax(i << 1, l, mid, x, y));
    if (y > mid) ans = max(ans, queryMax(i << 1 | 1, mid + 1, r, x, y));
    return ans;
}

ll querySum(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[i].sum;
    int mid = (l + r) >> 1;
    down(i);
    ll ans = 0;
    if (x <= mid) ans += querySum(i << 1, l, mid, x, y);
    if (y > mid) ans += querySum(i << 1 | 1, mid + 1, r, x, y);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) cin >> a[i];
        build(1, 1, n);
        while (m--) {
            int op, x, y, v;
            cin >> op >> x >> y;
            if (op == 0) {
                cin >> v;
                change(1, 1, n, x, y, v);
            } else if (op == 1) {
                cout << queryMax(1, 1, n, x, y) << "\n";
            } else {
                cout << querySum(1, 1, n, x, y) << "\n";
            }
        }
    }
    return 0;
}
