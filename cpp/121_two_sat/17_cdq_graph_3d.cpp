// 有 n 个点，每个点有三个数 a、b、c，图里还没有边。有 m 次操作，每次给 x 和 w：
// 三个数都不超过 x 的每个点（x 自己也算），都往 x 连一条边，长 w。全都做完以后，从 1 号点出发，到每个点最短多远
// 对应原库：class198/Code04_Cdq_Optimization_3D_cpp.java、class198/Code04_Cdq_Optimization_3D_java.java
// 测试链接：没有，写完和笨办法对一对
//
// 输入：第一行 n、m（最大都是 1 万）；后面 n 行，每行 a、b、c，都在 1 到 1 万之间；
//       再后面 m 行，每行 x、w（1 <= w <= 10^9）
// 输出：n 个数，到 1 号、2 号……n 号最短多远。到不了的，打印 -1
// 样例输入：
// 5 4
// 1 2 2
// 2 2 1
// 1 1 1
// 2 3 3
// 3 4 2
// 4 7
// 5 9
// 5 4
// 2 3
// 样例输出：
// 0 -1 -1 7 4

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 10005, V = 10000, T = N * 212;

int n, m, tot;
struct Node {
    int a, b, c, x;
    int w;  // -1：这是点 x；不是 -1：这是一次操作，往 x 连边，长 w
} q[N * 2];
vector<pair<int, int>> g[T];  // g[u] 里的 {v, w}：从 u 到 v，长 w。1～n 是原来的点
int now[N];                   // 树状数组的第 i 格，现在用的是哪一版。0 是还没有点
ll dist[T];

void add(int u, int v, int w) { g[u].push_back({v, w}); }

// 和题目 14 一样，管着 c 的每一格，都放新的一版。边只会往 x 连，所以只要"出"，不要"入"
void put(int x, int c) {
    for (; c <= V; c += c & -c) {
        int k = ++tot;
        add(x, k, 0);
        if (now[c]) add(now[c], k, 0);
        now[c] = k;
    }
}

void rangeTo(int p, int x, int w) {
    for (; p; p -= p & -p)
        if (now[p]) add(now[p], x, w);
}

void clear(int c) {
    for (; c <= V; c += c & -c) now[c] = 0;
}

bool byB(const Node& p, const Node& o) { return p.b < o.b; }

// 进来的时候，按 a 排着；出去的时候，变成按 b 排着
void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);
    cdq(mid + 1, r);
    // 左半边的 a，都不超过右半边的。b 靠两边都排好了，指针往后走；c 靠树状数组
    int i = l;
    for (int j = mid + 1; j <= r; j++) {
        for (; i <= mid && q[i].b <= q[j].b; i++)
            if (q[i].w == -1) put(q[i].x, q[i].c);
        if (q[j].w != -1) rangeTo(q[j].c, q[j].x, q[j].w);
    }
    while (i > l) clear(q[--i].c);  // 放过谁，就把谁的格子忘掉。连好的边不动，还要用
    inplace_merge(q + l, q + mid + 1, q + r + 1, byB);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> q[i].a >> q[i].b >> q[i].c;
        q[i].x = i, q[i].w = -1;
    }
    for (int i = n + 1; i <= n + m; i++) {
        int x, w;
        cin >> x >> w;
        q[i] = {q[x].a, q[x].b, q[x].c, x, w};  // 操作也当成一个点，三个数和 x 一样
    }
    // a 一样的，点要排在操作的前面，才能算上。点的 w 是 -1，正好最小
    sort(q + 1, q + n + m + 1, [](const Node& p, const Node& o) {
        return p.a != o.a ? p.a < o.a : p.w < o.w;
    });
    tot = n;
    cdq(1, n + m);
    // 下面就是普通的 Dijkstra。格子也是点，一起算
    memset(dist, 0x3f, sizeof dist);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
    dist[1] = 0;
    pq.push({0, 1});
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
