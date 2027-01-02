// 有 n 个点，一个空的袋子，图里还没有边。一个一个做 m 次操作：
// 1 x a：点 x 带着数 a，进到袋子里，已经在里面的就不管
// 2 p x w：袋子里，数不超过 p 的每个点，都往 x 连一条边，长 w
// 3 x p w：x 往袋子里，数不超过 p 的每个点，都连一条边，长 w
// 4 p q w：袋子里，数不超过 p 的每个点，往数不超过 q 的每个点，都连一条边，长 w
// 全都做完以后，从 1 号点出发，到每个点最短多远
// 对应原库：class198/Code01_Fenwick_Tree_Optimization_cpp.java
// 对应原库：class198/Code01_Fenwick_Tree_Optimization_java.java
// 测试链接：没有，写完和笨办法对一对
//
// 输入：第一行 n、V、m（最大都是 10 万），数都在 1～V 里；后面 m 行，每行一次操作（1 <= w <= 10^9）
// 输出：n 个数，到 1 号、2 号……n 号最短多远。到不了的，打印 -1
// 样例输入：
// 5 4 6
// 1 2 1
// 1 3 2
// 3 1 2 5
// 1 4 1
// 2 1 5 3
// 4 2 1 1
// 样例输出：
// 0 5 5 6 8

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005, T = N * 36;

int n, V, m, tot;
vector<pair<int, int>> g[T];  // g[u] 里的 {v, w}：从 u 到 v，长 w。1～n 是原来的点
int now[N];                   // 树状数组的第 i 格，现在用的是哪一版。0 是这一格里还没有点
bool in[N];
ll dist[T];

void add(int u, int v, int w) { g[u].push_back({v, w}); }

// x 带着数 a 进袋子。管着 a 的每一格，都要多一个 x。可是旧的格子不能动：
// 以前连到它的边，只能碰到以前的点。所以另外放新的一版，再把旧的接上，旧的有谁，新的也有谁
void put(int x, int a) {
    for (; a <= V; a += a & -a) {
        int c = tot + 1;  // 一版有两个点：c 是"出"，里面的点都走得到它；c + 1 是"入"，从它走得到里面的点
        tot += 2;
        add(x, c, 0);
        add(c + 1, x, 0);
        if (now[a]) {
            add(now[a], c, 0);
            add(c + 1, now[a] + 1, 0);
        }
        now[a] = c;
    }
}

// 袋子里，数不超过 p 的每个点，都能花 w 到 x
void rangeTo(int p, int x, int w) {
    for (; p; p -= p & -p)
        if (now[p]) add(now[p], x, w);
}

// 从 x 花 w，能到袋子里，数不超过 p 的每个点
void toRange(int x, int p, int w) {
    for (; p; p -= p & -p)
        if (now[p]) add(x, now[p] + 1, w);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> V >> m;
    tot = n;
    while (m--) {
        int op, x, y, w;
        cin >> op >> x >> y;
        if (op == 1) {
            if (!in[x]) put(x, y);
            in[x] = true;
            continue;
        }
        cin >> w;
        if (op == 2) rangeTo(x, y, w);
        else if (op == 3) toRange(x, y, w);
        else {
            int hub = ++tot;  // 一段连一段，中间放一个站
            rangeTo(x, hub, 0);
            toRange(hub, y, w);
        }
    }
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
