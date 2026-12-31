// n 个数，每个都在 1 到 100 之间。做 q 次：第 l 个到第 r 个里面，等于 x 的，全都改成 y。最后每个数是几？
// 对应原库：class182/Code05_MassChangeQueries1.java、class182/Code05_MassChangeQueries2.java
// 测试链接：https://www.luogu.com.cn/problem/CF911G
//
// 输入：第一行 n（最大 20 万）；第二行 n 个数；第三行 q（最大 20 万）；后面 q 行，每行 l、r、x、y
// 输出：一行 n 个数
// 样例输入：
// 5
// 1 2 3 4 5
// 3
// 3 5 3 5
// 1 5 5 1
// 1 5 1 5
// 样例输出：
// 5 2 5 4 5

#include <bits/stdc++.h>
using namespace std;

// 一开始，一个位置一条线，最多 19 格；拆一次，新建的不到 36 格
const int N = 200005, V = 100, T = N * 55;

int a[N];
int root[V + 1];        // 每个数一棵线段树。root[v]：等于 v 的位置，放在哪棵树里，下标是位置
int ls[T], rs[T], tot;  // 不用记有几个：有这个叶子，这个位置上就是 v
int pool[T], top;

int newNode() { return top ? pool[top--] : ++tot; }

void recycle(int i) {
    ls[i] = rs[i] = 0;
    pool[++top] = i;
}

void add(int &i, int l, int r, int x) {
    if (!i) i = newNode();
    if (l == r) return;
    int mid = (l + r) / 2;
    if (x <= mid) add(ls[i], l, mid, x);
    else add(rs[i], mid + 1, r, x);
}

int merge(int p, int q) {
    if (!p || !q) return p + q;
    ls[p] = merge(ls[p], ls[q]);
    rs[p] = merge(rs[p], rs[q]);
    recycle(q);
    return p;
}

int split(int &i, int l, int r, int x, int y) {
    if (!i) return 0;
    int j = i;
    if (x <= l && r <= y) {
        i = 0;
        return j;
    }
    j = newNode();
    int mid = (l + r) / 2;
    if (x <= mid) ls[j] = split(ls[i], l, mid, x, y);
    if (y > mid) rs[j] = split(rs[i], mid + 1, r, x, y);
    return j;
}

// 走到每个叶子，把数写回去
void collect(int i, int l, int r, int v) {
    if (!i) return;
    if (l == r) {
        a[l] = v;
        return;
    }
    int mid = (l + r) / 2;
    collect(ls[i], l, mid, v);
    collect(rs[i], mid + 1, r, v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i], add(root[a[i]], 1, n, i);
    cin >> q;
    while (q--) {
        int l, r, x, y;
        cin >> l >> r >> x >> y;
        int i = split(root[x], 1, n, l, r);  // 等于 x 的位置里，l 到 r 的拿出来，放进 y。x 和 y 一样也没关系
        root[y] = merge(root[y], i);
    }
    for (int v = 1; v <= V; v++) collect(root[v], 1, n, v);
    for (int i = 1; i <= n; i++) cout << a[i] << " ";
    cout << "\n";
    return 0;
}
