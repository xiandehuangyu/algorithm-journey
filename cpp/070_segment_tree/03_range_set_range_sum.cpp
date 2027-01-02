// 数组有 n 个数。两种操作：把第 x 个到第 y 个都改成 v；求第 x 个到第 y 个的和
// 对应原库：class110/Code02_SegmentTreeUpdateQuerySum.java
// 没有测试链接，原库是用对数器检查的
//
// 输入：第一行 n 和 m；第二行 n 个数；下面 m 行：1 x y v 是改成 v，2 x y 是求和
// 输出：每次求和，输出一行
// 样例输入：
// 8 4
// 5 3 7 2 6 1 8 4
// 1 1 6 2
// 1 4 5 0
// 2 3 6
// 2 1 8
// 样例输出：
// 4
// 20

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;
int n, m;
ll a[N], sum[N << 2];
ll to[N << 2];     // 欠孩子的账：整段都要改成 to
bool has[N << 2];  // 有没有欠。to 是 0 的时候，可能是没有欠，也可能是真的要改成 0，所以要另外记

void up(int i) {
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
}

// 整段都改成 v
void lazy(int i, int len, ll v) {
    sum[i] = v * len;
    to[i] = v;  // 不是加上去，是盖掉：以前欠的不用还了，反正都要改成 v
    has[i] = true;
}

void down(int i, int l, int r) {
    if (!has[i]) return;
    int mid = (l + r) >> 1;
    lazy(i << 1, mid - l + 1, to[i]);
    lazy(i << 1 | 1, r - mid, to[i]);
    has[i] = false;
}

void build(int i, int l, int r) {
    if (l == r) {
        sum[i] = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i);
}

// 和 02 的 add 一个字都不差，只是里面的 lazy 换了
void change(int i, int l, int r, int x, int y, ll v) {
    if (x <= l && r <= y) {
        lazy(i, r - l + 1, v);
        return;
    }
    int mid = (l + r) >> 1;
    down(i, l, r);
    if (x <= mid) change(i << 1, l, mid, x, y, v);
    if (y > mid) change(i << 1 | 1, mid + 1, r, x, y, v);
    up(i);
}

ll query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return sum[i];
    int mid = (l + r) >> 1;
    down(i, l, r);
    ll ans = 0;
    if (x <= mid) ans += query(i << 1, l, mid, x, y);
    if (y > mid) ans += query(i << 1 | 1, mid + 1, r, x, y);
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
        cin >> op >> x >> y;
        if (op == 1) {
            ll v;
            cin >> v;
            change(1, 1, n, x, y, v);
        } else {
            cout << query(1, 1, n, x, y) << "\n";
        }
    }
    return 0;
}
