// n 个数，都在 1～10^9 里。已经知道 s 个。m 条消息：第 l 个到第 r 个里，有 k 个数，每一个都比剩下的任何一个大。
// 把这 n 个数填出来，或者说填不出来
// 对应原库：class195/Code04_Desert1.java、class195/Code04_Desert2.java
// 测试链接：https://www.luogu.com.cn/problem/P3588
//
// 输入：第一行 n、s（最大都是 10 万）、m（最大 20 万）；后面 s 行，每行 p d：第 p 个数是 d；
//       再 m 行，每行 l r k，后面 k 个位置，从小到大（k 至少是 1，至少剩下一个数；所有的 k 加起来最多 30 万）
// 输出：填不出来，打印 NIE。填得出来，打印 TAK，再打印 n 个数。有很多种填法，打印哪一种都可以
// 样例输入：
// 5 2 2
// 2 7
// 5 3
// 1 4 2 2 3
// 4 5 1 4
// 样例输出：
// TAK
// 6 7 1000000000 6 3

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, M = 200005, T = N * 2 + M, TOP = 1000000000;

int n, s, m;
int ls[T], rs[T], tot;
vector<pair<int, int>> g[T];  // g[u] 里的 {v, w}：v 最多是 u 加上 w。w 是 0 或者 -1
int deg[T];                   // 还有几条边没有看完
int known[T];                 // 已经知道是几。不知道，就是 0
int best[T];                  // 最大能填几

void add(int u, int v, int w) {
    g[u].push_back({v, w});
    deg[v]++;
}

// 只要入树：格子上写的数，是这一段里每个数都不能超过的数，所以从大的格子往小的格子传
int build(int l, int r) {
    if (l == r) return l;
    int i = ++tot, mid = (l + r) / 2;
    ls[i] = build(l, mid);
    rs[i] = build(mid + 1, r);
    add(i, ls[i], 0);
    add(i, rs[i], 0);
    return i;
}

// x～y 里的每个数，最多是 v 加上 w
void toRange(int i, int l, int r, int x, int y, int v, int w) {
    if (x > y) return;  // 两个大的数挨在一起，中间一个也没有
    if (x <= l && r <= y) {
        add(v, i, w);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) toRange(ls[i], l, mid, x, y, v, w);
    if (y > mid) toRange(rs[i], mid + 1, r, x, y, v, w);
}

// 拓扑排序：管着它的数都算好了，才轮到它。都往大的填
bool solve() {
    fill(best + 1, best + tot + 1, TOP);
    vector<int> q;
    for (int i = 1; i <= tot; i++)
        if (deg[i] == 0) q.push_back(i);
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        if (known[u]) {
            if (best[u] < known[u]) return false;  // 最大也到不了这么大
            best[u] = known[u];
        }
        if (best[u] < 1) return false;
        for (auto [v, w] : g[u]) {
            best[v] = min(best[v], best[u] + w);
            if (--deg[v] == 0) q.push_back(v);
        }
    }
    return (int)q.size() == tot;  // 有的点一直没轮到，就是绕成了一圈：a 比 b 大，b 又比 a 大
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> s >> m;
    tot = n;
    int root = build(1, n);
    while (s--) {
        int p, d;
        cin >> p >> d;
        known[p] = d;
    }
    while (m--) {
        int l, r, k;
        cin >> l >> r >> k;
        int hub = ++tot;  // 中转站：不比这 k 个数里的任何一个大
        while (k--) {
            int x;
            cin >> x;
            add(x, hub, 0);
            toRange(root, 1, n, l, x - 1, hub, -1);  // 两个大的数中间，都是小的，至少比中转站小 1
            l = x + 1;
        }
        toRange(root, 1, n, l, r, hub, -1);  // 最后一个大的数，右边剩下的
    }
    if (!solve()) {
        cout << "NIE\n";
        return 0;
    }
    cout << "TAK\n";
    for (int i = 1; i <= n; i++) cout << best[i] << " ";
    cout << "\n";
    return 0;
}
