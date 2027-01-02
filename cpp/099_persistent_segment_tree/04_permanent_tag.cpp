// 数组有 n 个数。两种操作：把第 x 个到第 y 个都加上 k；求第 x 个到第 y 个的和。
// 第 70 章写过这道题。这次换一种写法：欠孩子的账，一直不还
// 对应原库：class157/Code04_TagPermanentization1.java、class157/Code04_TagPermanentization2.java
// 测试链接：https://www.luogu.com.cn/problem/P3372
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数；后面 m 行：1 x y k 是加，2 x y 是求和
// 输出：每次求和，打印一行，最大约 2 × 10^18
// 样例输入：
// 5 5
// 1 5 4 2 3
// 2 2 4
// 1 2 3 2
// 2 3 4
// 1 1 5 1
// 2 1 4
// 样例输出：
// 11
// 8
// 20

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;

int n, m;
ll a[N];
ll tag[N << 2];  // 这一段每个数都要加 tag。一直记在这里，不还给孩子
ll sum[N << 2];  // 这一段的和。自己和下面的 tag 都算进来了，只差上面的 tag 没有算

void build(int i, int l, int r) {
    if (l == r) {
        sum[i] = a[l];
        return;
    }
    int mid = (l + r) / 2;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
}

void add(int i, int l, int r, int x, int y, ll v) {
    sum[i] += v * (min(r, y) - max(l, x) + 1);  // 这一段里，有几个数要加 v，往下走以前就能算好
    if (x <= l && r <= y) {
        tag[i] += v;
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) add(i << 1, l, mid, x, y, v);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, v);
}

// up：从头走到这里，路上的 tag 加起来是几。这一段的每个数，都还要加 up
ll query(int i, int l, int r, int x, int y, ll up) {
    if (x <= l && r <= y) return sum[i] + up * (r - l + 1);
    up += tag[i];
    int mid = (l + r) / 2;
    ll ans = 0;
    if (x <= mid) ans += query(i << 1, l, mid, x, y, up);
    if (y > mid) ans += query(i << 1 | 1, mid + 1, r, x, y, up);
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
        ll k;
        cin >> op >> x >> y;
        if (op == 1) {
            cin >> k;
            add(1, 1, n, x, y, k);
        } else {
            cout << query(1, 1, n, x, y, 0) << "\n";
        }
    }
    return 0;
}
