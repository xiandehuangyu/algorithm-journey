// 一开始有一个集合，编号是 1，里面的数在 1 到 n 之间，可以有重复的。做 m 次操作：
// 0 p x y：把集合 p 里，x 到 y 的数，全都拿到一个新的集合里（编号是 2、3、4……）
// 1 p t：把集合 t 里的数，全都放进集合 p，t 以后不再用了
// 2 p x q：往集合 p 里放 x 个 q
// 3 p x y：集合 p 里，x 到 y 的数，有几个？
// 4 p k：集合 p 里，第 k 小的数是几？没有就打印 -1
// 对应原库：class182/Code04_SegmentTreeSplit1.java、class182/Code04_SegmentTreeSplit2.java
// 测试链接：https://www.luogu.com.cn/problem/P5494
//
// 输入：第一行 n 和 m（最大都是 20 万）；第二行 n 个数，是 1 到 n 每个数一开始有几个（0 到 m）；后面 m 行操作
// 输出：每次问，输出一行
// 样例输入：
// 5 12
// 0 0 0 0 0
// 2 1 1 1
// 2 1 1 2
// 2 1 1 3
// 3 1 1 3
// 4 1 2
// 2 1 1 4
// 2 1 1 5
// 0 1 2 4
// 2 2 1 4
// 3 2 2 4
// 1 1 2
// 4 1 3
// 样例输出：
// 3
// 2
// 4
// 3

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 200005, T = N * 38;  // 一开始最多 2n 格；拆一次，每一层最多新建 2 格，一共不到 36 格

int root[N];  // root[p]：集合 p 放在哪棵线段树里
int ls[T], rs[T], tot;
ll sum[T];         // sum[i]：这一格管着一段数值，里面有几个数。最多有 800 亿个，要用 long long
int pool[T], top;  // 合并以后不要的格子，收在这里，要新建的时候先用它们

int newNode() { return top ? pool[top--] : ++tot; }

void recycle(int i) {
    ls[i] = rs[i] = sum[i] = 0;  // 收之前擦干净，下次拿出来就是新的
    pool[++top] = i;
}

void add(int &i, int l, int r, int x, int v) {
    if (!i) i = newNode();
    sum[i] += v;
    if (l == r) return;
    int mid = (l + r) / 2;
    if (x <= mid) add(ls[i], l, mid, x, v);
    else add(rs[i], mid + 1, r, x, v);
}

int merge(int p, int q) {
    if (!p || !q) return p + q;
    sum[p] += sum[q];
    ls[p] = merge(ls[p], ls[q]);
    rs[p] = merge(rs[p], rs[q]);
    recycle(q);
    return p;
}

// 把 i 这一格里，x 到 y 的数拿出来，放进一棵新的树，返回新的树。剩下的留在 i 里
int split(int &i, int l, int r, int x, int y) {
    if (!i) return 0;
    int j = i;
    if (x <= l && r <= y) {  // 整格都要拿走：直接剪下来。i 是引用，改成 0，上面那一格就不再连着它
        i = 0;
        return j;
    }
    j = newNode();  // 只拿走一部分：这一段数值，两棵树里都要有一格
    int mid = (l + r) / 2;
    if (x <= mid) ls[j] = split(ls[i], l, mid, x, y);
    if (y > mid) rs[j] = split(rs[i], mid + 1, r, x, y);
    sum[i] = sum[ls[i]] + sum[rs[i]];
    sum[j] = sum[ls[j]] + sum[rs[j]];
    return j;
}

ll count(int i, int l, int r, int x, int y) {
    if (!i || (x <= l && r <= y)) return sum[i];
    int mid = (l + r) / 2;
    ll res = 0;
    if (x <= mid) res += count(ls[i], l, mid, x, y);
    if (y > mid) res += count(rs[i], mid + 1, r, x, y);
    return res;
}

int kth(int i, int l, int r, ll k) {
    if (l == r) return l;
    int mid = (l + r) / 2;
    ll c = sum[ls[i]];
    if (k <= c) return kth(ls[i], l, mid, k);
    return kth(rs[i], mid + 1, r, k - c);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, sets = 1;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        int c;
        cin >> c;
        add(root[1], 1, n, i, c);
    }
    while (m--) {
        int op, p, x, y;
        cin >> op >> p >> x;
        if (op == 0 || op == 2 || op == 3) cin >> y;
        if (op == 0) root[++sets] = split(root[p], 1, n, x, y);
        else if (op == 1) root[p] = merge(root[p], root[x]), root[x] = 0;
        else if (op == 2) add(root[p], 1, n, y, x);
        else if (op == 3) cout << count(root[p], 1, n, x, y) << "\n";
        else cout << (x > sum[root[p]] ? -1 : kth(root[p], 1, n, x)) << "\n";  // 不够 x 个，就没有
    }
    return 0;
}
