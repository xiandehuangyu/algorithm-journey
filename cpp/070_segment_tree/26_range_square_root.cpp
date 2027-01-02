// 数组有 n 个正数。两种操作：第 x 个到第 y 个，每个都开平方，只留下整数；求第 x 个到第 y 个的和
// 对应原库：class111/Code03_SquareRoot.java
// 测试链接：https://www.luogu.com.cn/problem/P4145
//
// 输入：第一行 n（最大 100000）；第二行 n 个数，最大 10^12；第三行 m（最大 100000）；下面 m 行：0 x y 是开平方，1 x y 是求和。x 可能比 y 大，要交换
// 输出：每次求和，输出一行
// 样例输入：
// 8
// 5 3 7 2 16 1 8 100
// 5
// 0 1 5
// 1 1 8
// 0 8 4
// 1 1 5
// 1 1 8
// 样例输出：
// 119
// 8
// 21

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;
int n, m;
ll a[N], sum[N << 2], mx[N << 2];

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

void root(int i, int l, int r, int x, int y) {
    if (mx[i] <= 1) return;  // 全都是 1，开平方还是 1，不用进去。快就快在这里
    if (l == r) {            // 不能欠账，只能走到底，真的去开
        sum[i] = mx[i] = sqrt(mx[i]);
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) root(i << 1, l, mid, x, y);
    if (y > mid) root(i << 1 | 1, mid + 1, r, x, y);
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
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    build(1, 1, n);
    cin >> m;
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (x > y) swap(x, y);
        if (op == 0) root(1, 1, n, x, y);
        else cout << query(1, 1, n, x, y) << "\n";
    }
    return 0;
}
