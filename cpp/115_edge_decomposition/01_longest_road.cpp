// 一棵有 n 个点的树，每个点有一个数。挑一条路，得分是：路上有几个点，乘上路上最小的数。最大能得几分？
// 只有一个点，也算一条路。
// 对应原库：class187/Code01_LongestPathTree1.java、class187/Code01_LongestPathTree2.java
// 测试链接：https://hydro.ac/p/bzoj-P2870
//
// 输入：第一行 n（最大 5 万）；第二行 n 个数（不超过 65536）；后面 n - 1 行，每行一条边
// 输出：最大的得分
// 样例输入：
// 5
// 5 3 5 2 4
// 3 1
// 4 1
// 2 4
// 5 2
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 50005;

struct Way {  // 从剪断的边，走到一个点：路上最小的数，走了几条边
    int low, len;
};

int n, m;  // 真的点有 n 个，加上替身一共 m 个，不到 2n
int val[N * 2];
vector<int> g[N];                  // 题目给的树
int e[N * 2][3];                   // 改过以后的树。每个点最多连三条边，记着是第几条
int to[N * 4], w[N * 4], cnt = 2;  // i 和 i ^ 1 是同一条边，走的方向相反，所以从 2 开始
bool cut[N * 2];                   // 第 i >> 1 条边，剪断了没有
int q[N * 2], fa[N * 2], from[N * 2], siz[N * 2], dis[N * 2], low[N * 2];
ll ans;

void link(int a, int b, int c) {
    *find(e[a], e[a] + 3, 0) = cnt, to[cnt] = b, w[cnt++] = c;
    *find(e[b], e[b] + 3, 0) = cnt, to[cnt] = a, w[cnt++] = c;
}

// 孩子有三个或者更多的，请替身来分担，让每个点最多连三条边
void rebuild() {
    int len = 0;
    q[len++] = 1, m = n;
    for (int i = 0; i < len; i++) {
        int u = q[i], last = u, k = 0, kids = g[u].size() - (u != 1);
        for (int v : g[u]) {
            if (v == fa[u]) continue;
            fa[v] = u, q[len++] = v;
            if (k > 0 && k < kids - 1) {  // 第一个孩子自己带，最后一个孩子跟着前一个，中间的每个请一个替身
                val[++m] = val[u];        // 替身的数和本人一样
                link(last, m, 0);         // 替身和本人是同一个点，中间的边不能算
                last = m;
            }
            link(last, v, 1), k++;
        }
    }
}

// 从 s 走遍这一块，剪断的边不走。s 一开始就算走了 d 条边
int walk(int s, int d) {
    int len = 0;
    q[len++] = s, fa[s] = 0, dis[s] = d, low[s] = val[s];
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (int j : e[u]) {
            int v = to[j];
            if (cut[j >> 1] || v == fa[u]) continue;
            fa[v] = u, from[v] = j, dis[v] = dis[u] + w[j], low[v] = min(low[u], val[v]);
            q[len++] = v;
        }
    }
    return len;
}

// 在 s 这一块里挑一条边，剪断以后，大的那一半最小。只有一个点，就没有边，返回 0
int pick(int s) {
    int len = walk(s, 0), best = 0, big = len;
    for (int i = len - 1; i > 0; i--) {                 // 倒着看，下面的点都加好了
        int u = q[i], now = max(siz[u], len - siz[u]);  // 剪断 u 上面的边，两半各有几个点
        if (now < big) big = now, best = from[u];
        siz[fa[u]] += siz[u];
    }
    return best;
}

// 一头在 a 里，一头在 b 里，最小的数在 a 那一头。两边都从大到小排好了
void match(const vector<Way>& a, const vector<Way>& b) {
    int far = 0;
    size_t j = 0;
    for (auto& x : a) {  // x.low 越来越小，b 里能配的只会越来越多
        while (j < b.size() && b[j].low >= x.low) far = max(far, b[j++].len);
        if (j) ans = max(ans, (ll)x.low * (x.len + far + 1));  // 点比边多一个
    }
}

void solve(int s) {
    int i = pick(s);
    if (!i) return;
    cut[i >> 1] = true;
    vector<Way> side[2];
    for (int k = 0; k < 2; k++) {
        int len = walk(to[i ^ k], k ? w[i] : 0);  // 剪断的这条边，算在第 1 边的头上
        for (int j = 0; j < len; j++) side[k].push_back({low[q[j]], dis[q[j]]});
        sort(side[k].begin(), side[k].end(), [](const Way& x, const Way& y) { return x.low > y.low; });
    }
    match(side[0], side[1]);
    match(side[1], side[0]);
    solve(to[i]), solve(to[i ^ 1]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> val[i], ans = max(ans, (ll)val[i]);  // 只有一个点的路
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    cut[0] = true;  // e 里空着的格子是 0。让第 0 条边算剪断了的，就不会走过去
    rebuild();
    solve(1);
    cout << ans << "\n";
    return 0;
}
