// n 个数，一开始都是 0。两种操作：把第 x 个到第 y 个都加上 v；求第 x 个到第 y 个的和。n 有 10^9，操作只有 1000 次
// 对应原库：class114/Code01_DynamicSegmentTree.java
// 测试链接：https://www.luogu.com.cn/problem/P2781
//
// 输入：第一行 n（最大 10^9）和 m（最大 1000）；下面 m 行：1 x y v 是加，2 x y 是求和
// 输出：每次求和，输出一行
// 样例输入：
// 8 4
// 2 1 8
// 1 3 4 5
// 1 4 7 1
// 2 1 6
// 样例输出：
// 0
// 13

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
// 一次操作，每一层最多走到或者新开 4 格，一共 31 层，所以最多 124 格。1000 次不超过 124000
const int M = 130000;
int n, m, cnt = 1;  // 用到了第几格。一开始只有第 1 格，管着 1 到 n
int L[M], R[M];     // 左孩子、右孩子是第几格，0 表示还没有。编号不再是 i * 2 和 i * 2 + 1，所以要记下来
ll sum[M], tag[M];

void lazy(int i, int len, ll v) {
    sum[i] += v * len;
    tag[i] += v;
}

void down(int i, int l, int r) {
    if (!L[i]) L[i] = ++cnt;  // 要往下走了，没有孩子就现在开。新开的格子里都是 0
    if (!R[i]) R[i] = ++cnt;
    if (tag[i] == 0) return;
    int mid = (l + r) >> 1;
    lazy(L[i], mid - l + 1, tag[i]);
    lazy(R[i], r - mid, tag[i]);
    tag[i] = 0;
}

void add(int i, int l, int r, int x, int y, ll v) {
    if (x <= l && r <= y) {
        lazy(i, r - l + 1, v);
        return;
    }
    int mid = (l + r) >> 1;
    down(i, l, r);
    if (x <= mid) add(L[i], l, mid, x, y, v);
    if (y > mid) add(R[i], mid + 1, r, x, y, v);
    sum[i] = sum[L[i]] + sum[R[i]];
}

ll query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return sum[i];
    int mid = (l + r) >> 1;
    down(i, l, r);
    ll ans = 0;
    if (x <= mid) ans += query(L[i], l, mid, x, y);
    if (y > mid) ans += query(R[i], mid + 1, r, x, y);
    return ans;
}

int main() {
    cin >> n >> m;
    while (m--) {
        int op, x, y, v;
        cin >> op >> x >> y;
        if (op == 1) {
            cin >> v;
            add(1, 1, n, x, y, v);
        } else {
            cout << query(1, 1, n, x, y) << "\n";
        }
    }
    return 0;
}
