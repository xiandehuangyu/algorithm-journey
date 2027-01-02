// 数组有 n 个数。两种操作：第 x 个到第 y 个，依次加上 k、k + d、k + 2d……；问第 x 个数现在是几
// 对应原库：class112/Code03_BoringSequence.java
// 测试链接：https://www.luogu.com.cn/problem/P1438
//
// 输入：第一行 n 和 m（最大都是 100000）；第二行 n 个数；下面 m 行：1 x y k d 是加，2 x 是问
// 输出：每次问，输出一行
// 样例输入：
// 6 4
// 1 2 3 4 5 6
// 1 2 5 10 3
// 2 4
// 1 4 6 -1 -1
// 2 5
// 样例输出：
// 20
// 22

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;
int n, m, a[N];
ll sum[N << 2], tag[N << 2];  // 和 02 一样的线段树，只是里面放的是差分：第 i 个比前一个多多少

void up(int i) {
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
}

void lazy(int i, int len, ll v) {
    sum[i] += v * len;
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
        sum[i] = a[l] - a[l - 1];
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i);
}

void add(int i, int l, int r, int x, int y, ll v) {
    if (x > y) return;  // 只加一个数的时候，没有"后面的"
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
        ll k, d;
        cin >> op >> x;
        if (op == 1) {
            cin >> y >> k >> d;
            add(1, 1, n, x, x, k);      // 第一个，比前一个多了 k
            add(1, 1, n, x + 1, y, d);  // 后面的，每个都比前一个多了 d
            // 出了这一段，恢复原样，把多出来的减掉
            if (y < n) add(1, 1, n, y + 1, y + 1, -(k + d * (y - x)));
        } else {
            cout << query(1, 1, n, 1, x) << "\n";  // 差分的前缀和，就是原来的数
        }
    }
    return 0;
}
