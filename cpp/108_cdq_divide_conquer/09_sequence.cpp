// 有 n 个数。有 m 种变化，每种是把某一个数变成另一个数；最多只会发生一种，也可能都不发生。
// 选一些数，前后顺序不变，要求不管发生哪一种，选出来的都从来不下降。最多选几个
// 对应原库：class171/Code03_Sequence1.java、class171/Code03_Sequence2.java
// 测试链接：https://www.luogu.com.cn/problem/P4093
//
// 输入：第一行 n、m；第二行 n 个数；后面 m 行，每行 x、y：第 x 个数可能变成 y。所有的数都在 1 到 10 万之间
// 输出：最多几个
// 样例输入：
// 3 4
// 1 2 3
// 1 2
// 2 3
// 2 1
// 3 4
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, V = 100000;

int n, m;
int v[N], mn[N], mx[N];  // 原来是几；变来变去，最小会是几，最大会是几
int f[N];                // 选了第 i 个，而且它是最后一个，最多选几个
int id[N];
int t[N];  // 树状数组，管最大值：mx 是几，f 就放在第几个位置

void add(int p, int x) {
    for (; p <= V; p += p & -p) t[p] = max(t[p], x);
}

void clear(int p) {
    for (; p <= V; p += p & -p) t[p] = 0;
}

int ask(int p) {
    int s = 0;
    for (; p; p -= p & -p) s = max(s, t[p]);
    return s;
}

void cdq(int l, int r) {
    if (l == r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);  // 先把左半边的 f 全部算完
    // 再用左半边的 f，更新右半边的。只排编号，不动原来的顺序：右半边等一下还要从左到右算
    iota(id + l, id + r + 1, l);
    sort(id + l, id + mid + 1, [](int i, int j) { return v[i] < v[j]; });
    sort(id + mid + 1, id + r + 1, [](int i, int j) { return mn[i] < mn[j]; });
    int i = l;
    for (int j = mid + 1; j <= r; j++) {
        int y = id[j];
        // x 能接在 y 前面：v[x] <= mn[y]，靠指针；mx[x] <= v[y]，靠树状数组
        for (; i <= mid && v[id[i]] <= mn[y]; i++) add(mx[id[i]], f[id[i]]);
        f[y] = max(f[y], ask(v[y]) + 1);
    }
    while (i > l) clear(mx[id[--i]]);
    cdq(mid + 1, r);  // 最后才算右半边：左半边能给的，都已经给了
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> v[i], mn[i] = mx[i] = v[i], f[i] = 1;
    for (int i = 1, x, y; i <= m; i++) {
        cin >> x >> y;
        mn[x] = min(mn[x], y);
        mx[x] = max(mx[x], y);
    }
    cdq(1, n);
    cout << *max_element(f + 1, f + n + 1) << "\n";
    return 0;
}
