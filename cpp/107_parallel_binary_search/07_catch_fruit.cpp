// 一棵树有 n 个点。p 个盘子，每个是一条路，从 a 走到 b，有一个权值 c；q 个水果，每个也是一条路，从 u 走到 v。
// 盘子的路，如果整条都在水果的路上，就能接住这个水果。每个水果，能接住它的盘子里，权值第 k 小的是几？
// 对应原库：class169/Code04_Fruit1.java、class169/Code04_Fruit2.java
// 测试链接：https://www.luogu.com.cn/problem/P3242
//
// 输入：第一行 n、p、q（最大都是 4 × 10^4）；后面 n - 1 行，每行两个点，之间有一条边；
//       再 p 行，每行 a、b、c（a 和 b 不一样，c 在 0 到 10^9 之间）；
//       再 q 行，每行 u、v、k（u 和 v 不一样，保证有第 k 小）
// 输出：每个水果打印一行
// 样例输入：
// 6 4 4
// 1 2
// 2 3
// 2 4
// 1 5
// 5 6
// 3 4 7
// 1 2 4
// 5 3 9
// 2 5 2
// 3 6 1
// 3 6 3
// 4 3 1
// 4 6 2
// 样例输出：
// 2
// 9
// 7
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 40005, H = 16, V = 1000000000;

int n, p, m, cnt;
vector<int> g[N];
int to[N][H], dep[N], L[N], R[N];  // u 的子树，是第 L[u] 个到第 R[u] 个走到的点
struct Event {
    int x, op, a, b, v;  // op 是 1 或者 -1：扫到第 x 行的时候，第 a 列到第 b 列，盖上或者拿走一层，权值是 v
} e[N * 5];              // op 是 0：扫到第 x 行的时候，问第 a 列上，盖着的里面第 b 小。是第 v 个水果问的
int ans[N];
int t[N];  // 树状数组里放的是差分，前 i 个加起来，就是第 i 列盖了几层

void add(int i, int v) {
    for (; i <= n; i += i & -i) t[i] += v;
}

int sum(int i) {
    int s = 0;
    for (; i; i -= i & -i) s += t[i];
    return s;
}

// 从第 x1 行到第 x2 行，从第 y1 列到第 y2 列，盖上一个权值是 v 的矩形
void cover(int x1, int x2, int y1, int y2, int v) {
    e[++cnt] = {x1, 1, y1, y2, v};
    e[++cnt] = {x2 + 1, -1, y1, y2, v};
}

// 水果的路是一个格子：第 L[u] 行、第 L[v] 列，小的当行。盘子能接住的水果，正好是一个或者两个矩形
void plate(int a, int b, int v) {
    if (L[a] > L[b]) swap(a, b);
    if (R[a] < L[b]) {  // 谁都不是谁的祖先：水果的一头在 a 的子树里，另一头在 b 的子树里
        cover(L[a], R[a], L[b], R[b], v);
        return;
    }
    int s = b;  // a 是 b 的祖先。s：从 a 往 b 走，第一步走到的点
    for (int i = H - 1; i >= 0; i--)
        if (dep[to[s][i]] > dep[a]) s = to[s][i];
    cover(1, L[s] - 1, L[b], R[b], v);  // 水果的一头在 b 的子树里，另一头在 s 的子树外面
    cover(L[b], R[b], R[s] + 1, n, v);  // 外面有两边：走到得早的，和走到得晚的
}

// q 里有盖上的、拿走的、水果，按行排着。盖上和拿走的，权值都在 l 到 r 之间；水果，答案都在 l 到 r 之间
void solve(int l, int r, const vector<int>& q) {
    if (q.empty()) return;
    if (l == r) {
        for (int i : q)
            if (e[i].op == 0) ans[e[i].v] = l;
        return;
    }
    int mid = (l + r) / 2;
    vector<int> lq, rq;
    for (int i : q) {
        auto& [x, op, a, b, v] = e[i];
        if (op) {
            if (v <= mid) add(a, op), add(b + 1, -op), lq.push_back(i);
            else rq.push_back(i);
        } else {
            int c = sum(a);
            if (b <= c) lq.push_back(i);
            else b -= c, rq.push_back(i);
        }
    }
    // 不用撤回：一个矩形盖上了，后面一定会拿走，扫完就是空的
    solve(l, mid, lq);
    solve(mid + 1, r, rq);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> p >> m;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> order = {1};
    dep[1] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int j = 1; j < H; j++) to[u][j] = to[to[u][j - 1]][j - 1];
        for (int v : g[u])
            if (v != to[u][0]) to[v][0] = u, dep[v] = dep[u] + 1, order.push_back(v);
    }
    // R 先当成子树有几个点
    for (int i = n - 1; i >= 0; i--) R[order[i]]++, R[to[order[i]][0]] += R[order[i]];
    L[1] = 1;
    for (int u : order) {
        int next = L[u] + 1;
        for (int v : g[u])
            if (v != to[u][0]) L[v] = next, next += R[v];
        R[u] += L[u] - 1;
    }
    for (int i = 1; i <= p; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        plate(a, b, c);
    }
    for (int i = 1; i <= m; i++) {
        int u, v, k;
        cin >> u >> v >> k;
        e[++cnt] = {min(L[u], L[v]), 0, max(L[u], L[v]), k, i};
    }
    vector<int> q(cnt);
    iota(q.begin(), q.end(), 1);
    // 同一行的，先盖上和拿走，再问
    stable_sort(q.begin(), q.end(), [](int i, int j) { return e[i].x < e[j].x; });
    solve(0, V, q);
    for (int i = 1; i <= m; i++) cout << ans[i] << "\n";
    return 0;
}
