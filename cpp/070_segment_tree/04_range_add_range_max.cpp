// 数组有 n 个数。两种操作：把第 x 个到第 y 个都加上 v；问第 x 个到第 y 个里最大的数
// 对应原库：class110/Code03_SegmentTreeAddQueryMax.java
// 没有测试链接，原库是用对数器检查的
//
// 输入：第一行 n 和 m；第二行 n 个数；下面 m 行：1 x y v 是加，2 x y 是问最大的
// 输出：每次问，输出一行
// 样例输入：
// 8 4
// 5 3 7 2 6 1 8 4
// 2 1 8
// 1 1 6 2
// 2 3 8
// 2 4 6
// 样例输出：
// 8
// 9
// 8

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;
int n, m;
ll a[N], mx[N << 2], tag[N << 2];

void up(int i) {
    mx[i] = max(mx[i << 1], mx[i << 1 | 1]);
}

// 整段都加上 v，最大的那个还是它，只是多了 v。和这一段有几个数没有关系，所以不用传 len
void lazy(int i, ll v) {
    mx[i] += v;
    tag[i] += v;
}

void down(int i) {
    if (tag[i] == 0) return;
    lazy(i << 1, tag[i]);
    lazy(i << 1 | 1, tag[i]);
    tag[i] = 0;
}

void build(int i, int l, int r) {
    if (l == r) {
        mx[i] = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i);
}

void add(int i, int l, int r, int x, int y, ll v) {
    if (x <= l && r <= y) {
        lazy(i, v);
        return;
    }
    int mid = (l + r) >> 1;
    down(i);
    if (x <= mid) add(i << 1, l, mid, x, y, v);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, v);
    up(i);
}

ll query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return mx[i];
    int mid = (l + r) >> 1;
    down(i);
    ll ans = LLONG_MIN;  // 数可能是负的，不能从 0 开始比
    if (x <= mid) ans = max(ans, query(i << 1, l, mid, x, y));
    if (y > mid) ans = max(ans, query(i << 1 | 1, mid + 1, r, x, y));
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
            add(1, 1, n, x, y, v);
        } else {
            cout << query(1, 1, n, x, y) << "\n";
        }
    }
    return 0;
}
