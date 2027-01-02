// 有 n 个数，m 次问一段 l 到 r。这一段里，每一种数只看第一次出现的位置，把这些位置从小到大排成一排。
// 一共有 s 个位置，打印第 s / 2 个（除不尽就进一位）
// 每次的 l、r 要自己算出来：上一次的答案是 last（一开始是 0），给的是 p、q，
// 那么一头是 (p + last) % n + 1，另一头是 (q + last) % n + 1，小的是 l，大的是 r
// 对应原库：class158/Code01_FirstTimeSequence1.java、class158/Code01_FirstTimeSequence2.java
// 测试链接：https://acm.hdu.edu.cn/showproblem.php?pid=5919
//
// 输入：第一行有几组。每组第一行 n、m（最大都是 2 × 10^5）；第二行 n 个数，每个数在 0 到 2 × 10^5 之间；
//       后面 m 行，每行 p、q
// 输出：每组打印一行，Case #几: 后面是所有的答案
// 样例输入：
// 2
// 5 2
// 3 3 1 5 4
// 2 2
// 4 4
// 5 2
// 2 5 2 1 2
// 2 3
// 2 4
// 样例输出：
// Case #1: 3 3
// Case #2: 3 1

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, T = N * 38;  // 每个位置最多改两次，一次最多新建 19 个点

int a[N];
int pos[N];                     // pos[x]：从右往左看到现在，x 最靠左的位置。0 表示还没有
int root[N];                    // root[i]：只看第 i 个到第 n 个数的那棵树
int ls[T], rs[T], cnt[T], tot;  // cnt[i]：这一格管着一段位置，里面有几个是"第一次出现"

// 第 x 个位置，多了 v 个。v 是 1 或者 -1
int add(int i, int l, int r, int x, int v) {
    int j = ++tot;
    ls[j] = ls[i], rs[j] = rs[i], cnt[j] = cnt[i] + v;
    if (l == r) return j;
    int mid = (l + r) / 2;
    if (x <= mid) ls[j] = add(ls[i], l, mid, x, v);
    else rs[j] = add(rs[i], mid + 1, r, x, v);
    return j;
}

// 第 y 个位置和它的左边，一共有几个
int count(int i, int l, int r, int y) {
    if (r <= y) return cnt[i];
    int mid = (l + r) / 2;
    if (y <= mid) return count(ls[i], l, mid, y);
    return cnt[ls[i]] + count(rs[i], mid + 1, r, y);
}

// 从左往右数，第 k 个在哪里
int kth(int i, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) / 2, c = cnt[ls[i]];
    if (k <= c) return kth(ls[i], l, mid, k);
    return kth(rs[i], mid + 1, r, k - c);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int cases;
    cin >> cases;
    for (int t = 1; t <= cases; t++) {
        int n, m;
        cin >> n >> m;
        for (int i = 1; i <= n; i++) cin >> a[i];
        tot = 0;  // 点从头开始用。0 号点一直是空的树，不会被改
        memset(pos, 0, sizeof pos);
        root[n + 1] = 0;
        for (int i = n; i >= 1; i--) {
            root[i] = root[i + 1];
            if (pos[a[i]]) root[i] = add(root[i], 1, n, pos[a[i]], -1);  // 右边那个一样的，不再是第一次了
            root[i] = add(root[i], 1, n, i, 1);
            pos[a[i]] = i;
        }
        cout << "Case #" << t << ":";
        int last = 0;
        while (m--) {
            int p, q;
            cin >> p >> q;
            p = (p + last) % n + 1;
            q = (q + last) % n + 1;
            int l = min(p, q), r = max(p, q);
            int s = count(root[l], 1, n, r);  // 这一版里，l 左边一个都没有，所以数到 r 就行
            last = kth(root[l], 1, n, (s + 1) / 2);
            cout << " " << last;
        }
        cout << "\n";
    }
    return 0;
}
