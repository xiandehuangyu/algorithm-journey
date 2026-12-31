// n 座岛，按重要的程度排了名次，第 1 名到第 n 名，没有并列。一开始有 m 座桥，后面还会修桥。
// 问 q 次：和 x 连在一起的岛里（x 自己也算），排第 k 的是哪一座？没有第 k 座，就打印 -1
// 对应原库：class181/Code02_NeverLand1.java、class181/Code02_NeverLand2.java
// 测试链接：https://www.luogu.com.cn/problem/P3224
//
// 输入：第一行 n 和 m（最大都是 10 万）；第二行 n 个数，是每座岛的名次；后面 m 行，每行一座桥的两头；
//       然后一行 q（最大 30 万）；再 q 行：Q x k 是问，B x y 是在 x 和 y 之间修一座桥
// 输出：每次问，输出一行，是岛的编号
// 样例输入：
// 5 1
// 4 3 2 5 1
// 1 2
// 7
// Q 3 2
// Q 2 1
// B 2 3
// B 1 5
// Q 2 1
// Q 2 4
// Q 2 3
// 样例输出：
// -1
// 2
// 5
// 1
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, T = N * 18;  // 一座岛一条线，最多 18 格

int boss[N];                    // 并查集：连在一起的岛，选一座当代表
int who[N];                     // who[p]：第 p 名是哪座岛
int root[N];                    // root[x]：x 是代表的时候，这一群岛的名次，放在哪棵线段树里
int ls[T], rs[T], cnt[T], tot;  // cnt[i]：这一格管着一段名次，里面有几座岛

int build(int l, int r, int x) {
    int i = ++tot;
    cnt[i] = 1;
    if (l == r) return i;
    int mid = (l + r) / 2;
    if (x <= mid) ls[i] = build(l, mid, x);
    else rs[i] = build(mid + 1, r, x);
    return i;
}

int merge(int p, int q) {
    if (!p || !q) return p + q;
    cnt[p] += cnt[q];
    ls[p] = merge(ls[p], ls[q]);
    rs[p] = merge(rs[p], rs[q]);
    return p;
}

// 第 i 棵树里，第 k 小的名次是几
int kth(int i, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) / 2, c = cnt[ls[i]];
    if (k <= c) return kth(ls[i], l, mid, k);
    return kth(rs[i], mid + 1, r, k - c);  // 左边一半全都更小，先去掉
}

int find(int x) {
    while (boss[x] != x) x = boss[x] = boss[boss[x]];
    return x;
}

void join(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return;  // 本来就连着。不能自己和自己合并，不然每座岛都算了两遍
    boss[y] = x;
    root[x] = merge(root[x], root[y]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        int p;
        cin >> p;
        who[p] = i, boss[i] = i, root[i] = build(1, n, p);
    }
    while (m--) {
        int x, y;
        cin >> x >> y;
        join(x, y);
    }
    cin >> q;
    while (q--) {
        char op;
        int x, y;
        cin >> op >> x >> y;
        if (op == 'B') {
            join(x, y);
        } else {
            int i = root[find(x)];
            cout << (y > cnt[i] ? -1 : who[kth(i, 1, n, y)]) << "\n";  // 岛不够 y 座，就没有
        }
    }
    return 0;
}
