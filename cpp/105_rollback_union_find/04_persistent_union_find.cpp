// 有 n 个数，一开始每个数自己是一堆，这是第 0 版。一共 m 次操作，第 i 次操作以后，得到第 i 版。操作有三种：
// 1 a b：把 a 和 b 那两堆合成一堆
// 2 k：回到第 k 版的样子
// 3 a b：a 和 b 在不在一堆？
// 办法 1：可持久化。每个版本都留着，要哪个就拿哪个
// 对应原库：class165/Code01_PersistentUnionFind1.java、class165/Code01_PersistentUnionFind2.java
// 测试链接：https://www.luogu.com.cn/problem/P3402
//
// 输入：第一行 n（最大 10 万）、m（最大 20 万）；下面 m 行，每行一个操作
// 输出：每个操作 3，打印一行，在一堆是 1，不在是 0
// 样例输入：
// 5 6
// 1 1 2
// 3 1 2
// 2 0
// 3 1 2
// 2 1
// 3 1 2
// 样例输出：
// 1
// 0
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, M = 200005, T = 2 * N + M * 36;  // 合并一次，要改两个叶子，每次最多新建 18 个点

int n, m, tot;
int root[M];  // root[i]：第 i 版的头
int ls[T], rs[T];
int f[T], sz[T];  // 只有叶子上有用：上一级是谁，这一堆有几个

int build(int l, int r) {
    int i = ++tot;
    if (l == r) {
        f[i] = l, sz[i] = 1;
        return i;
    }
    int mid = (l + r) / 2;
    ls[i] = build(l, mid);
    rs[i] = build(mid + 1, r);
    return i;
}

// 旧的点是 i，管着 l 到 r。把第 x 个的上一级改成 up，个数改成 s，返回新的点。i 自己一个字都不改
int update(int i, int l, int r, int x, int up, int s) {
    int j = ++tot;
    ls[j] = ls[i], rs[j] = rs[i];
    if (l == r) {
        f[j] = up, sz[j] = s;
        return j;
    }
    int mid = (l + r) / 2;
    if (x <= mid) ls[j] = update(ls[i], l, mid, x, up, s);
    else rs[j] = update(rs[i], mid + 1, r, x, up, s);
    return j;
}

// 从 i 往下走，走到第 x 个数的叶子
int leaf(int i, int x) {
    int l = 1, r = n;
    while (l < r) {
        int mid = (l + r) / 2;
        if (x <= mid) i = ls[i], r = mid;
        else i = rs[i], l = mid + 1;
    }
    return i;
}

// 头是 i 的那一版里，x 那一堆的代表是谁。返回代表的叶子
int find(int i, int x) {
    int p = leaf(i, x);
    while (f[p] != x) x = f[p], p = leaf(i, x);  // 不能路径压缩：每改一个，就要新建十几个点
    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    root[0] = build(1, n);
    for (int i = 1; i <= m; i++) {
        int op, x, y;
        cin >> op >> x;
        root[i] = op == 2 ? root[x] : root[i - 1];  // 先和旧的一模一样，用同一个头就行
        if (op == 2) continue;
        cin >> y;
        int p = find(root[i], x), q = find(root[i], y);  // 两个代表的叶子。f[p]、f[q] 就是代表自己
        if (op == 3) {
            cout << (p == q) << "\n";
        } else if (p != q) {
            if (sz[p] < sz[q]) swap(p, q);  // 小的挂到大的下面。没有路径压缩，这一句就不能省
            root[i] = update(root[i], 1, n, f[q], f[p], sz[q]);
            root[i] = update(root[i], 1, n, f[p], f[p], sz[p] + sz[q]);  // 接着上一句新建的头，再改一个
        }
    }
    return 0;
}
