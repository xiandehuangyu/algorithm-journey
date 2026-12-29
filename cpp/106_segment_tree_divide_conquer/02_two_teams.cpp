// n 个点，m 条边。时刻从 0 到 k，第 i 段时间，是从时刻 i - 1 到时刻 i。每条边在时刻 l 出现，在时刻 r 消失
// 每一段时间都要回答：能不能把所有的点分成两队，每条边的两头都不在同一队（这样的图叫二分图）？
// 对应原库：class166/Code02_CheckBipartiteGraph1.java、class166/Code02_CheckBipartiteGraph2.java
// 测试链接：https://www.luogu.com.cn/problem/P5787
//
// 输入：第一行 n（最大 10 万）、m（最大 20 万）、k（最大 10 万）；下面 m 行，每行 x y l r，x 和 y 之间的边，
//       在时刻 l 出现，在时刻 r 消失，0 <= l <= r <= k
// 输出：k 行，第 i 行是第 i 段时间的答案，能是 Yes，不能是 No
// 样例输入：
// 3 3 3
// 1 2 0 2
// 2 3 0 3
// 1 3 1 2
// 样例输出：
// Yes
// No
// Yes

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, K = 100005;  // 一个点拆成两个，所以 N 要开两倍

int n, m, k, a[N], b[N];
bool ans[K];
vector<int> g[K << 2];

int f[N], sz[N], st[N], top;

int find(int x) {
    while (f[x] != x) x = f[x];
    return x;
}

void merge(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return;
    if (sz[x] < sz[y]) swap(x, y);
    f[y] = x, sz[x] += sz[y];
    st[++top] = y;
}

void undo() {
    int y = st[top--], x = f[y];
    f[y] = y, sz[x] -= sz[y];
}

// u 和 v 要分在两队。u 是"u 去甲队"，u + n 是"u 去乙队"。做不到，返回 false
bool split(int u, int v) {
    if (find(u) == find(v)) return false;
    merge(u, v + n);
    merge(v, u + n);
    return true;
}

void add(int i, int l, int r, int x, int y, int id) {
    if (x > y) return;  // 刚出现就消失了
    if (x <= l && r <= y) {
        g[i].push_back(id);
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) add(i << 1, l, mid, x, y, id);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, id);
}

void go(int i, int l, int r) {
    int old = top;
    bool ok = true;
    for (int id : g[i])
        if (!split(a[id], b[id])) {
            ok = false;  // 第 l 段到第 r 段，这些边一直都在，所以全都不行，不用再往下了
            break;
        }
    if (ok && l == r) ans[l] = true;
    if (ok && l < r) {
        int mid = (l + r) >> 1;
        go(i << 1, l, mid);
        go(i << 1 | 1, mid + 1, r);
    }
    while (top > old) undo();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> k;
    for (int i = 1; i <= m; i++) {
        int l, r;
        cin >> a[i] >> b[i] >> l >> r;
        add(1, 1, k, l + 1, r, i);  // 时刻 l 到时刻 r 之间，是第 l + 1 段到第 r 段
    }
    for (int i = 1; i <= 2 * n; i++) f[i] = i, sz[i] = 1;
    go(1, 1, k);
    for (int i = 1; i <= k; i++) cout << (ans[i] ? "Yes\n" : "No\n");
    return 0;
}
