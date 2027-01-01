// 有 n 个星球，只能照着 q 种方案走。每种方案都可以用很多次，用一次花 w：
// 1 v u w：从 v 到 u；2 v l r w：从 v 到 l～r 里的随便哪一个；3 v l r w：从 l～r 里的随便哪一个到 v
// 从 s 出发，到每个星球，最少花多少？
// 对应原库：class195/Code01_Legacy1.java、class195/Code01_Legacy2.java
// 测试链接：https://www.luogu.com.cn/problem/CF786B
//
// 输入：第一行 n、q（最大都是 10 万）、s；后面 q 行，每行一种方案（w 最大 10^9）
// 输出：n 个数，到 1 号、2 号……n 号最少花多少。到不了的，打印 -1
// 样例输入：
// 3 5 1
// 2 3 2 3 17
// 2 3 2 2 16
// 2 2 2 3 3
// 3 3 1 1 12
// 1 3 3 17
// 样例输出：
// 0 28 12

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005, T = N * 3;  // 原来的 n 个点，再加上两棵树，各有 n - 1 个格子

int n, q, s;
int ls[T], rs[T], tot;        // 每一格的左孩子、右孩子；编号用到几了。1～n 是原来的点
vector<pair<int, int>> g[T];  // g[u] 里的 {v, w}：从 u 到 v，花 w
ll dist[T];

// 出树：从一段里出来。从小的格子走到大的格子，不花钱
int buildOut(int l, int r) {
    if (l == r) return l;  // 只管一个点的格子，就用这个点，不用新开
    int i = ++tot, mid = (l + r) / 2;
    ls[i] = buildOut(l, mid);
    rs[i] = buildOut(mid + 1, r);
    g[ls[i]].push_back({i, 0});
    g[rs[i]].push_back({i, 0});
    return i;
}

// 入树：进到一段里。从大的格子走到小的格子，不花钱
int buildIn(int l, int r) {
    if (l == r) return l;
    int i = ++tot, mid = (l + r) / 2;
    ls[i] = buildIn(l, mid);
    rs[i] = buildIn(mid + 1, r);
    g[i].push_back({ls[i], 0});
    g[i].push_back({rs[i], 0});
    return i;
}

// x～y 里的每个点，都能花 w 到 v。在出树上拆成几格，每格连一条边。i 这一格管着 l～r
void rangeTo(int i, int l, int r, int x, int y, int v, int w) {
    if (x <= l && r <= y) {
        g[i].push_back({v, w});  // 这一格里的点，都能不花钱走到 i，所以连一条就够了
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) rangeTo(ls[i], l, mid, x, y, v, w);
    if (y > mid) rangeTo(rs[i], mid + 1, r, x, y, v, w);
}

// 从 v 花 w，能到 x～y 里的每个点。在入树上拆
void toRange(int i, int l, int r, int x, int y, int v, int w) {
    if (x <= l && r <= y) {
        g[v].push_back({i, w});
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) toRange(ls[i], l, mid, x, y, v, w);
    if (y > mid) toRange(rs[i], mid + 1, r, x, y, v, w);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q >> s;
    tot = n;
    int outRoot = buildOut(1, n), inRoot = buildIn(1, n);
    while (q--) {
        int op, v, l, r, w;
        cin >> op >> v >> l;
        if (op != 1) cin >> r;
        cin >> w;
        if (op == 1) g[v].push_back({l, w});
        else if (op == 2) toRange(inRoot, 1, n, l, r, v, w);
        else rangeTo(outRoot, 1, n, l, r, v, w);
    }
    // 下面就是普通的 Dijkstra。格子也是点，一起算
    memset(dist, 0x3f, sizeof dist);  // 每个都大约是 4.5 × 10^18
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    dist[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, w] : g[u])
            if (d + w < dist[v]) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
    }
    for (int i = 1; i <= n; i++) cout << (dist[i] > 1e18 ? -1 : dist[i]) << " ";  // 只打印原来的点
    cout << "\n";
    return 0;
}
