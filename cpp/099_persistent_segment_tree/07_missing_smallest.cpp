// 有 n 个数，m 次问：第 l 个到第 r 个里面，没有出现过的最小的自然数是几？0 也是自然数
// 对应原库：class158/Code02_MissingSmallest1.java、class158/Code02_MissingSmallest2.java
// 测试链接：https://www.luogu.com.cn/problem/P4137
//
// 输入：第一行 n、m（最大都是 2 × 10^5）；第二行 n 个数，每个数在 0 到 2 × 10^5 之间；后面 m 行，每行 l、r
// 输出：每次问，打印一行
// 样例输入：
// 5 5
// 2 1 0 2 1
// 3 3
// 2 3
// 2 4
// 1 2
// 3 5
// 样例输出：
// 1
// 2
// 3
// 0
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, T = N * 19;  // 每个数最多改一次，一次最多新建 19 个点

int root[N];  // root[i]：只看前 i 个数的那棵树
// 每个数值记最后一次出现在哪里，没有出现过是 0。low[i]：这一格管的数值里，最小的那个位置
int ls[T], rs[T], low[T], tot;

// 数值 x 最后一次出现，改成第 p 个位置
int update(int i, int l, int r, int x, int p) {
    int j = ++tot;
    ls[j] = ls[i], rs[j] = rs[i];
    if (l == r) {
        low[j] = p;
        return j;
    }
    int mid = (l + r) / 2;
    if (x <= mid) ls[j] = update(ls[i], l, mid, x, p);
    else rs[j] = update(rs[i], mid + 1, r, x, p);
    low[j] = min(low[ls[j]], low[rs[j]]);
    return j;
}

// 最后一次出现在第 x 个位置前面的，最小的数值
int query(int i, int l, int r, int x) {
    if (l == r) return l;
    int mid = (l + r) / 2;
    if (low[ls[i]] < x) return query(ls[i], l, mid, x);  // 小的一半里就有，先找小的
    return query(rs[i], mid + 1, r, x);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        // 一段最多 n 个数，占不满 0 到 n 这 n + 1 个数值，所以答案最大是 n。比 n 大的数不用管
        root[i] = x > n ? root[i - 1] : update(root[i - 1], 0, n, x, i);
    }
    while (m--) {
        int l, r;
        cin >> l >> r;
        cout << query(root[r], 0, n, l) << "\n";
    }
    return 0;
}
