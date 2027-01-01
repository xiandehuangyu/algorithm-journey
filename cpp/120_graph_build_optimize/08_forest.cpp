// n 个点，一开始没有边。按顺序做 m 件事，有两种：
// 1 a b c d w：加一个传送门，从 a 到 b 的路上随便哪个点，花 w，能到 c 到 d 的路上随便哪个点。只能去，不能回来。
//              这时候 a 走不到 b，或者 c 走不到 d，这件事就不算。走不走得到，只看第 2 种加的边
// 2 a b w：a 和 b 之间加一条边，来回都要花 w。这时候 a 已经走得到 b 了，这件事就不算
// 都做完以后，从 s 出发，到每个点最少花多少？
// 对应原库：class195/Code08_Forest1.java、class195/Code08_Forest2.java
// 测试链接：https://www.luogu.com.cn/problem/P5344
//
// 输入：第一行 n（最大 5 万）、m（最大 100 万）、s；后面 m 行，每行一件事（w 是 1～100）
// 输出：n 个数，到 1 号、2 号……n 号最少花多少。到不了的，打印 -1
// 样例输入：
// 9 11 5
// 2 2 1 2
// 2 3 1 5
// 2 4 2 10
// 2 5 3 9
// 2 6 5 3
// 2 7 6 6
// 2 8 7 2
// 2 9 4 2
// 1 1 1 4 9 2
// 1 8 5 1 6 1
// 1 3 6 9 6 1
// 样例输出：
// 1 1 1 1 0 1 7 9 1

#include <bits/stdc++.h>
using namespace std;

const int N = 50005, M = 1000005, H = 16;  // 最深 5 万层，比 2 的 16 次方小
// 每个点往上，最多 15 种长度，出、入各一个格子，再加上自己；每个传送门，还要一个中转站
const int T = N * 31 + M;
// 每个格子 2 条边，树上的每条边来回算 2 条；每个传送门，最多 8 条
const int E = N * 62 + M * 8;

int n, m, s;
int boss[N];  // 并查集
vector<int> tr[N];
vector<array<int, 5>> gates;  // 算数的传送门，先记下来，等树都长好了再连
int dep[N], to[N][H];
int outId[N][H], inId[N][H], tot;
int head[T], nxt[E], ver[E], len[E], cnt;
int dist[T];

int find(int x) {
    return boss[x] == x ? x : boss[x] = find(boss[x]);
}

void add(int u, int v, int w) {
    ver[++cnt] = v;
    len[cnt] = w;
    nxt[cnt] = head[u];
    head[u] = cnt;
}

void build(int root) {
    vector<int> order = {root};
    dep[root] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        outId[u][0] = inId[u][0] = u;
        for (int p = 1; 1 << p <= dep[u]; p++) {
            int v = to[u][p - 1];
            to[u][p] = to[v][p - 1];
            outId[u][p] = ++tot;
            add(outId[u][p - 1], tot, 0);
            add(outId[v][p - 1], tot, 0);
            inId[u][p] = ++tot;
            add(tot, inId[u][p - 1], 0);
            add(tot, inId[v][p - 1], 0);
        }
        for (int v : tr[u])
            if (v != to[u][0]) {
                to[v][0] = u;
                dep[v] = dep[u] + 1;
                order.push_back(v);
            }
    }
}

int up(int u, int d) {  // 从 u 往上跳 d 步
    for (int p = 0; p < H; p++)
        if (d >> p & 1) u = to[u][p];
    return u;
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    a = up(a, dep[a] - dep[b]);
    if (a == b) return a;
    for (int p = H - 1; p >= 0; p--)
        if (to[a][p] != to[b][p]) {
            a = to[a][p];
            b = to[b][p];
        }
    return to[a][0];
}

// 从 u 开始，往上数 k 个点，都连到中转站 hub。只用两格盖住：一格从最下面开始，一格到最上面为止。
// 中间盖了两次也不要紧，多一种一样的走法，最便宜的还是那么多
void link(int u, int k, int hub, bool out, int w) {
    if (k == 0) return;
    int p = __lg(k);
    for (int x : {u, up(u, k - (1 << p))}) {
        if (out) add(outId[x][p], hub, w);
        else add(hub, inId[x][p], w);
    }
}

// 从 a 到 b 的路上，每个点都连到 hub：a 这一边，连最近公共祖先一起；b 这一边，不连它
void path(int a, int b, int hub, bool out, int w) {
    int l = lca(a, b);
    link(a, dep[a] - dep[l] + 1, hub, out, w);
    link(b, dep[b] - dep[l], hub, out, w);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> s;
    for (int i = 1; i <= n; i++) boss[i] = i;
    while (m--) {
        int op, a, b, c, d, w;
        cin >> op >> a >> b;
        if (op == 1) {
            cin >> c >> d >> w;
            if (find(a) == find(b) && find(c) == find(d)) gates.push_back({a, b, c, d, w});
        } else {
            cin >> w;
            if (find(a) == find(b)) continue;
            boss[find(a)] = find(b);
            tr[a].push_back(b);
            tr[b].push_back(a);
            add(a, b, w);
            add(b, a, w);
        }
    }
    tot = n;
    for (int i = 1; i <= n; i++)
        if (!dep[i]) build(i);  // 可能有很多棵树，每棵随便选一个点当根
    for (auto [a, b, c, d, w] : gates) {
        int hub = ++tot;
        path(a, b, hub, true, 0);
        path(c, d, hub, false, w);
    }
    memset(dist, 0x3f, sizeof dist);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = ver[e];
            if (d + len[e] < dist[v]) {
                dist[v] = d + len[e];
                pq.push({dist[v], v});
            }
        }
    }
    for (int i = 1; i <= n; i++) cout << (dist[i] > 1e9 ? -1 : dist[i]) << " ";
    cout << "\n";
    return 0;
}
