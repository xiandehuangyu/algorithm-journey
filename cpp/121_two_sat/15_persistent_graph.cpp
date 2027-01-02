// 有 n 个点，一个空的袋子，图里还没有边。一个一个做 m 次操作：
// 1 x a：点 x 带着数 a，进到袋子里，已经在里面的就不管；2 l r x w：袋子里，数在 l～r 里的每个点，都往 x 连一条边，长 w；
// 3 x l r w：x 往袋子里，数在 l～r 里的每个点，都连一条边，长 w；4 a b c d w：数在 a～b 里的每个点，往数在 c～d 里的每个点，都连一条。
// 全都做完以后，从 1 号点出发，到每个点最短多远
// 对应原库：class198/Code02_Persistent_Segment_Tree_Optimization_cpp.java、class198/Code02_Persistent_Segment_Tree_Optimization_java.java
// 测试链接：没有，写完和笨办法对一对
//
// 输入：第一行 n、V、m（最大都是 10 万），数都在 1～V 里；后面 m 行，每行一次操作（1 <= w <= 10^9）
// 输出：n 个数，到 1 号、2 号……n 号最短多远。到不了的，打印 -1
// 样例输入：
// 5 4 7
// 1 2 1
// 1 3 3
// 3 1 2 4 5
// 1 4 3
// 2 2 3 5 2
// 1 5 2
// 4 1 2 3 4 1
// 样例输出：
// 0 -1 5 8 7

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005, T = N * 37;

int n, V, m, tot, root;       // root：现在这一版的头
int ls[T], rs[T];             // 每一格的左孩子、右孩子。0 号格子是空的，里面没有人
vector<pair<int, int>> g[T];  // g[u] 里的 {v, w}：从 u 到 v，长 w。1～n 是原来的点
bool in[N];
ll dist[T];

void add(int u, int v, int w) { g[u].push_back({v, w}); }

// 格子 d 里的点，格子 c 里也都有。"出"往大的走，"入"往小的走
void cover(int c, int d) {
    if (!d) return;
    add(d, c, 0);
    add(c + 1, d + 1, 0);
}

// x 带着数 a 进袋子。旧的一格是 i，管着 l～r；返回新的一格。和可持久化线段树一样，走过的每一格都新建
int put(int i, int l, int r, int x, int a) {
    int c = tot + 1;  // 一格有两个点：c 是"出"，里面的点都走得到它；c + 1 是"入"，从它走得到里面的点
    tot += 2;
    if (l == r) {
        add(x, c, 0);
        add(c + 1, x, 0);
        cover(c, i);  // 数一样的，以前来过的那些，也要接上
        return c;
    }
    int mid = (l + r) / 2;
    ls[c] = ls[i], rs[c] = rs[i];
    if (a <= mid) ls[c] = put(ls[i], l, mid, x, a);
    else rs[c] = put(rs[i], mid + 1, r, x, a);
    cover(c, ls[c]);
    cover(c, rs[c]);
    return c;
}

// 袋子里，数在 x～y 里的每个点，都能花 w 到 v
void rangeTo(int i, int l, int r, int x, int y, int v, int w) {
    if (!i) return;  // 这一格还没有人来过
    if (x <= l && r <= y) {
        add(i, v, w);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) rangeTo(ls[i], l, mid, x, y, v, w);
    if (y > mid) rangeTo(rs[i], mid + 1, r, x, y, v, w);
}

// 从 v 花 w，能到袋子里，数在 x～y 里的每个点
void toRange(int i, int l, int r, int x, int y, int v, int w) {
    if (!i) return;
    if (x <= l && r <= y) {
        add(v, i + 1, w);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) toRange(ls[i], l, mid, x, y, v, w);
    if (y > mid) toRange(rs[i], mid + 1, r, x, y, v, w);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> V >> m;
    tot = n;
    while (m--) {
        int op, x, l, r, w;
        cin >> op;
        if (op == 1) {
            cin >> x >> l;
            if (!in[x]) root = put(root, 1, V, x, l);
            in[x] = true;
        } else if (op == 2) {
            cin >> l >> r >> x >> w;
            rangeTo(root, 1, V, l, r, x, w);
        } else if (op == 3) {
            cin >> x >> l >> r >> w;
            toRange(root, 1, V, l, r, x, w);
        } else {
            int hub = ++tot;  // 一段连一段，中间放一个站
            cin >> l >> r;
            rangeTo(root, 1, V, l, r, hub, 0);
            cin >> l >> r >> w;
            toRange(root, 1, V, l, r, hub, w);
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
