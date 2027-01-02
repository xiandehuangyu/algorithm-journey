// 数组有 n 个正数。三种操作：求第 x 个到第 y 个的和；第 x 个到第 y 个，每个都对 v 取余；第 x 个数改成 v
// 对应原库：class111/Code04_QueryModUpdate.java
// 测试链接：https://www.luogu.com.cn/problem/CF438D
//
// 输入：第一行 n 和 m（最大都是 100000）；第二行 n 个数，最大 10^9；下面 m 行：1 x y 是求和，2 x y v 是取余，3 x v 是改
// 输出：每次求和，输出一行
// 样例输入：
// 8 5
// 5 3 7 2 16 1 8 4
// 2 1 6 6
// 1 1 8
// 3 6 9
// 2 5 8 5
// 1 5 8
// 样例输出：
// 28
// 15

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;
int n, m, a[N];
ll sum[N << 2];
int mx[N << 2];

void up(int i) {
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
    mx[i] = max(mx[i << 1], mx[i << 1 | 1]);
}

void build(int i, int l, int r) {
    if (l == r) {
        sum[i] = mx[i] = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i);
}

void mod(int i, int l, int r, int x, int y, int v) {
    if (mx[i] < v) return;  // 全都比 v 小，取余以后不变，不用进去
    if (l == r) {
        sum[i] = mx[i] = mx[i] % v;
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) mod(i << 1, l, mid, x, y, v);
    if (y > mid) mod(i << 1 | 1, mid + 1, r, x, y, v);
    up(i);
}

void change(int i, int l, int r, int x, int v) {
    if (l == r) {
        sum[i] = mx[i] = v;
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) change(i << 1, l, mid, x, v);
    else change(i << 1 | 1, mid + 1, r, x, v);
    up(i);
}

ll query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return sum[i];
    int mid = (l + r) >> 1;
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
        int op, x, y, v;
        cin >> op >> x >> y;
        if (op == 1) {
            cout << query(1, 1, n, x, y) << "\n";
        } else if (op == 2) {
            cin >> v;
            mod(1, 1, n, x, y, v);
        } else {
            change(1, 1, n, x, y);  // 第三种操作，y 就是要改成的数
        }
    }
    return 0;
}
