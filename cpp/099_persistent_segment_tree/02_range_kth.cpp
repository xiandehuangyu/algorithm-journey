// 有 n 个数，m 次问：第 l 个到第 r 个里面，第 k 小的数是几？
// 对应原库：class157/Code02_PointPersistent1.java、class157/Code02_PointPersistent2.java
// 测试链接：https://www.luogu.com.cn/problem/P3834
//
// 输入：第一行 n、m（最大都是 2 × 10^5）；第二行 n 个数，每个数在 0 到 10^9 之间；后面 m 行，每行 l、r、k
// 输出：每次问，打印一行
// 样例输入：
// 5 5
// 25957 6405 15770 26287 26465
// 2 2 1
// 3 4 1
// 4 5 1
// 1 2 2
// 4 4 1
// 样例输出：
// 6405
// 15770
// 26287
// 25957
// 26287

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, T = N * 19;  // 每加一个数，最多新建 19 个点

int a[N];
int root[N];                    // root[i]：放进了前 i 个数的树，头是哪个点
int ls[T], rs[T], cnt[T], tot;  // cnt[i]：这一格管着一段数值，里面有几个数。0 号点表示空的树

// 旧的点是 i，管着第 l 小到第 r 小的数值。第 x 小的数值多了一个，返回新的点
int add(int i, int l, int r, int x) {
    int j = ++tot;
    ls[j] = ls[i], rs[j] = rs[i], cnt[j] = cnt[i] + 1;  // 走到的每一格，里面都多了一个数
    if (l == r) return j;
    int mid = (l + r) / 2;
    if (x <= mid) ls[j] = add(ls[i], l, mid, x);
    else rs[j] = add(rs[i], mid + 1, r, x);
    return j;
}

// 第 v 棵比第 u 棵多出来的数里，第 k 小的是谁。两棵树一起往下走，走到的格子管的是同一段数值
int kth(int u, int v, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) / 2;
    int c = cnt[ls[v]] - cnt[ls[u]];  // 小的那一半数值里，有几个
    if (k <= c) return kth(ls[u], ls[v], l, mid, k);
    return kth(rs[u], rs[v], mid + 1, r, k - c);  // 小的那一半全都比要找的小，先去掉
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<int> b(a + 1, a + n + 1);  // 离散化：b[i - 1] 是第 i 小的数值
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    int s = b.size();
    for (int i = 1; i <= n; i++) {
        int x = lower_bound(b.begin(), b.end(), a[i]) - b.begin() + 1;
        root[i] = add(root[i - 1], 1, s, x);
    }
    while (m--) {
        int l, r, k;
        cin >> l >> r >> k;
        cout << b[kth(root[l - 1], root[r], 1, s, k) - 1] << "\n";  // 前 r 个，去掉前 l - 1 个
    }
    return 0;
}
