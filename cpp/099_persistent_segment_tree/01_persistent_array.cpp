// 有一个长度是 n 的数组，这是第 0 版。一共 m 次操作，第 i 次操作以后，得到第 i 版。操作有两种：
// v 1 x y：拿第 v 版，把第 x 个数改成 y，得到第 i 版
// v 2 x：打印第 v 版的第 x 个数。第 i 版和第 v 版一模一样
// 旧的版本都不能变，后面还会用到
// 对应原库：class157/Code01_PointPersistent1.java、class157/Code01_PointPersistent2.java
// 测试链接：https://www.luogu.com.cn/problem/P3919
//
// 输入：第一行 n、m（最大都是 10^6）；第二行 n 个数，每个数在 -10^9 到 10^9 之间；后面 m 行，每行一个操作
// 输出：每个 2 的操作，打印一行
// 样例输入：
// 5 10
// 59 46 14 87 41
// 0 2 1
// 0 1 1 14
// 0 1 1 57
// 0 1 1 88
// 4 2 4
// 0 2 5
// 0 2 4
// 4 2 1
// 2 2 2
// 1 1 5 91
// 样例输出：
// 59
// 87
// 41
// 87
// 88
// 46

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005, T = N * 23;  // 第 0 版有 2 × n 个点。以后每改一次，最多新建 21 个

int a[N];
int root[N];                    // root[i]：第 i 版的头是哪个点
int ls[T], rs[T], val[T], tot;  // 左孩子、右孩子、这个数是几（只有最底下一层用到）；一共用了几个点

// 造第 0 版，返回头。新的点会随时加进来，编号不再是 i * 2 和 i * 2 + 1，所以孩子是谁要记下来
int build(int l, int r) {
    int i = ++tot;
    if (l == r) {
        val[i] = a[l];
        return i;
    }
    int mid = (l + r) / 2;
    ls[i] = build(l, mid);
    rs[i] = build(mid + 1, r);
    return i;
}

// 旧的点是 i，管着 l 到 r。把第 x 个数改成 v，返回新的点 j。i 自己一个字都不改
int update(int i, int l, int r, int x, int v) {
    int j = ++tot;
    ls[j] = ls[i], rs[j] = rs[i];  // 先和旧的一样：两个孩子都接着用旧的
    if (l == r) {
        val[j] = v;
        return j;
    }
    int mid = (l + r) / 2;
    if (x <= mid) ls[j] = update(ls[i], l, mid, x, v);  // x 在左边，只有左孩子变了，换成新的
    else rs[j] = update(rs[i], mid + 1, r, x, v);
    return j;
}

int query(int i, int l, int r, int x) {
    if (l == r) return val[i];
    int mid = (l + r) / 2;
    return x <= mid ? query(ls[i], l, mid, x) : query(rs[i], mid + 1, r, x);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    root[0] = build(1, n);
    for (int i = 1; i <= m; i++) {
        int v, op, x, y;
        cin >> v >> op >> x;
        if (op == 1) {
            cin >> y;
            root[i] = update(root[v], 1, n, x, y);
        } else {
            root[i] = root[v];  // 一模一样，头用同一个就行，一个点都不用新建
            cout << query(root[v], 1, n, x) << "\n";
        }
    }
    return 0;
}
