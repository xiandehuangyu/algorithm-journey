// n 个国家，m 条消息：a b c d 表示，a～b 里的每个国家，和 c～d 里的每个国家，中间都有一条来回都能走的路。
// 从 P 出发，到每个国家，最少走几条路？
// 对应原库：class195/Code02_Journeys1.java、class195/Code02_Journeys2.java
// 测试链接：https://www.luogu.com.cn/problem/P6348
//
// 输入：第一行 n（最大 50 万）、m（最大 10 万）、P；后面 m 行，每行 a b c d
// 输出：n 行，从 P 到 1 号、2 号……n 号，最少走几条路。保证都能走到
// 样例输入：
// 5 3 4
// 1 2 4 5
// 5 5 4 4
// 1 1 3 3
// 样例输出：
// 1
// 1
// 2
// 0
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, M = 100005, T = N * 3 + M * 2;  // 每条消息，再加 2 个中转站

int n, m, P;
int ls[T], rs[T], tot;
vector<pair<int, int>> g[T];
int dist[T];
bool done[T];

// 下面四个函数，和 01_legacy.cpp 里一模一样
int buildOut(int l, int r) {
    if (l == r) return l;
    int i = ++tot, mid = (l + r) / 2;
    ls[i] = buildOut(l, mid);
    rs[i] = buildOut(mid + 1, r);
    g[ls[i]].push_back({i, 0});
    g[rs[i]].push_back({i, 0});
    return i;
}

int buildIn(int l, int r) {
    if (l == r) return l;
    int i = ++tot, mid = (l + r) / 2;
    ls[i] = buildIn(l, mid);
    rs[i] = buildIn(mid + 1, r);
    g[i].push_back({ls[i], 0});
    g[i].push_back({rs[i], 0});
    return i;
}

void rangeTo(int i, int l, int r, int x, int y, int v, int w) {
    if (x <= l && r <= y) {
        g[i].push_back({v, w});
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) rangeTo(ls[i], l, mid, x, y, v, w);
    if (y > mid) rangeTo(rs[i], mid + 1, r, x, y, v, w);
}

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
    cin >> n >> m >> P;
    tot = n;
    int outRoot = buildOut(1, n), inRoot = buildIn(1, n);
    while (m--) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        for (int k = 0; k < 2; k++) {  // 路来回都能走，所以两个方向各做一次
            int hub = ++tot;           // 中转站：先从 a～b 到这里，再从这里去 c～d
            rangeTo(outRoot, 1, n, a, b, hub, 0);
            toRange(inRoot, 1, n, c, d, hub, 1);  // 这条路只算一次，算在出中转站的时候
            swap(a, c);
            swap(b, d);
        }
    }
    // 边长只有 0 和 1，用双端队列：花 0 的放到最前面，花 1 的放到最后面
    memset(dist, 0x3f, sizeof dist);
    deque<int> q = {P};
    dist[P] = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop_front();
        if (done[u]) continue;
        done[u] = true;
        for (auto [v, w] : g[u])
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) q.push_front(v);
                else q.push_back(v);
            }
    }
    for (int i = 1; i <= n; i++) cout << dist[i] << "\n";
    return 0;
}
