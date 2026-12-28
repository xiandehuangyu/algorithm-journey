// 题目和 03 一样，换一种做法：外面是线段树，管位置；里面是平衡树，用第 96 章的 FHQ Treap
// 1 l r x：第 l 个到第 r 个里面，比 x 小的有几个，再加 1，叫 x 的排名
// 2 l r k：第 l 个到第 r 个里面，第 k 小的数是几
// 3 p x：把第 p 个数改成 x
// 4 l r x：第 l 个到第 r 个里面，比 x 小的数，最大的是谁。没有就打印 -2147483647
// 5 l r x：第 l 个到第 r 个里面，比 x 大的数，最小的是谁。没有就打印 2147483647
// 对应原库：class160/Code03_SegmentWithBalanced1.java、class160/Code03_SegmentWithBalanced2.java
// 测试链接：https://www.luogu.com.cn/problem/P3380
//
// 输入：第一行 n、m（最大都是 2 × 10^5）；第二行 n 个数；后面 m 行，每行一个操作。所有的数在 0 到 10^8 之间
// 输出：1、2、4、5 操作，每次打印一行
// 样例输入：
// 9 6
// 4 2 2 1 9 4 0 1 1
// 2 1 4 3
// 3 4 10
// 2 1 4 3
// 1 2 5 9
// 4 3 9 5
// 5 2 8 5
// 样例输出：
// 2
// 4
// 3
// 4
// 9

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, T = N * 19;  // 线段树最多 19 层，每个数在每一层的一棵平衡树里，各占一个点

int a[N];
int root[N * 4];  // 外面第 i 格的那棵平衡树，头是 root[i]
int key[T], ls[T], rs[T], sz[T], tot;
unsigned pri[T];

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void up(int i) { sz[i] = sz[ls[i]] + sz[rs[i]] + 1; }

// 切：不超过 x 的归 l，比 x 大的归 r
void split(int i, int x, int& l, int& r) {
    if (!i) {
        l = r = 0;
        return;
    }
    if (key[i] <= x) l = i, split(rs[i], x, rs[i], r);
    else r = i, split(ls[i], x, l, ls[i]);
    up(i);
}

// 接：l 里面的，都排在 r 的前面
int merge(int l, int r) {
    if (!l || !r) return l + r;
    if (pri[l] > pri[r]) {
        rs[l] = merge(rs[l], r);
        up(l);
        return l;
    }
    ls[r] = merge(l, ls[r]);
    up(r);
    return r;
}

// 把点 i 放进头是 h 的这棵树。从头往下走，碰到号码比 i 小的，就把那一棵切成两半，当 i 的左右孩子
// 只走一条路，比从头开始切、再接两次要快。h 前面有 &：头换成了 i，原来指着它的地方也跟着换
void insert(int& h, int i) {
    if (!h || pri[h] < pri[i]) {
        split(h, key[i], ls[i], rs[i]);
        h = i;
        up(h);
    } else {
        sz[h]++;  // 路过的每一棵，都多了一个
        insert(key[h] <= key[i] ? rs[h] : ls[h], i);
    }
}

// 从头是 h 的这棵树里，拿走一个 x（一定有）。左右孩子接起来，补上它的位置。返回拿走的点，待会儿还能用
int take(int& h, int x) {
    int i = h;
    if (key[h] == x) h = merge(ls[h], rs[h]);
    else sz[h]--, i = take(key[h] < x ? rs[h] : ls[h], x);
    return i;
}

// 外面的第 i 格，管着第 l 个到第 r 个数，把它们放进自己的平衡树里
// 建完一棵，再建下一棵：同一棵树的点挨在一起，走起来快很多
void build(int i, int l, int r) {
    for (int p = l; p <= r; p++) {
        key[++tot] = a[p], pri[tot] = rng();
        insert(root[i], tot);
    }
    if (l == r) return;
    int mid = (l + r) / 2;
    build(i * 2, l, mid);
    build(i * 2 + 1, mid + 1, r);
}

// 第 p 个数从 a[p] 变成 x。管着它的每一格，都要拿走旧的，放进新的
void change(int i, int l, int r, int p, int x) {
    int j = take(root[i], a[p]);
    key[j] = x;
    insert(root[i], j);
    if (l == r) return;
    int mid = (l + r) / 2;
    if (p <= mid) change(i * 2, l, mid, p, x);
    else change(i * 2 + 1, mid + 1, r, p, x);
}

int at[40], num;  // 第 x 个到第 y 个，拆成外面的几格。这几格的平衡树，头是谁

void pick(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) {
        at[num++] = root[i];
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) pick(i * 2, l, mid, x, y);
    if (y > mid) pick(i * 2 + 1, mid + 1, r, x, y);
}

// 选出来的这几棵树里，比 x 小的一共有几个
int smaller(int x) {
    int c = 0;
    for (int k = 0; k < num; k++)
        for (int i = at[k]; i;) {
            if (key[i] < x) c += sz[ls[i]] + 1, i = rs[i];
            else i = ls[i];
        }
    return c;
}

// 第 k 小的数。每棵平衡树的样子都不一样，不能像 03 那样一起往下走，只好二分答案
int kth(int k) {
    int lo = 0, hi = 100000000;
    while (lo < hi) {  // 比 v 小的不到 k 个，这样的 v 里面最大的，就是第 k 小的
        int mid = (lo + hi + 1) / 2;
        if (smaller(mid) < k) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

// 比 x 小的里面，最大的。每棵树里各找一个，再取最大的
int before(int x) {
    int ans = -INT_MAX;
    for (int k = 0; k < num; k++)
        for (int i = at[k]; i;) {
            if (key[i] < x) ans = max(ans, key[i]), i = rs[i];
            else i = ls[i];
        }
    return ans;
}

// 比 x 大的里面，最小的
int after(int x) {
    int ans = INT_MAX;
    for (int k = 0; k < num; k++)
        for (int i = at[k]; i;) {
            if (key[i] > x) ans = min(ans, key[i]), i = ls[i];
            else i = rs[i];
        }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    build(1, 1, n);
    while (m--) {
        int op, l, r, x;
        cin >> op >> l >> r;
        if (op == 3) {
            change(1, 1, n, l, r);
            a[l] = r;
            continue;
        }
        cin >> x;
        num = 0;
        pick(1, 1, n, l, r);
        if (op == 1) cout << smaller(x) + 1 << "\n";
        else if (op == 2) cout << kth(x) << "\n";
        else if (op == 4) cout << before(x) << "\n";
        else cout << after(x) << "\n";
    }
    return 0;
}
