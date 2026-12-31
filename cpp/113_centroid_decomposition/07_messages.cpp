// n 个人连成一棵树。第 0 天，x 号人收到一条消息，以后每一天，收到的人都会传给自己认识的人。
// 问 m 次：第 k 天，新收到消息的有几个人？也就是：离 x 正好 k 条边的，有几个点？
// 对应原库：class183/Code07_Message1.java、class183/Code07_Message2.java
// 测试链接：https://www.luogu.com.cn/problem/P6626
//
// 输入：第一行有几组（最多 5）；每组第一行 n m（最大都是 10 万），后面 n - 1 行每行一条边，
//       再 m 行，每行 x k（0 <= k < n）
// 输出：每组 m 行
// 样例输入：
// 1
// 4 2
// 1 2
// 2 3
// 3 4
// 1 1
// 2 2
// 样例输出：
// 1
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m, ans[N];
int siz[N], fa[N], dep[N], q[N];
bool del[N];
vector<int> g[N];
vector<pair<int, int>> ask[N];  // ask[x]：从 x 出发的问题，k 是几，是第几个问题
int cnt[N];                     // cnt[e]：离 c 正好 e 条边的，有几个点

int walk(int s, int p, int e) {
    int len = 0;
    q[len++] = s, fa[s] = p, dep[s] = e;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (int v : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, dep[v] = dep[u] + 1;
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s) {
    int len = walk(s, 0, 0);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

// 从 s 走下去的每个点，都问一问：这里面有几个点，和我加起来正好 k 条边。sign 是 1 就加，是 -1 就减
void work(int s, int p, int e, int sign) {
    int len = walk(s, p, e);
    for (int i = 0; i < len; i++) cnt[dep[q[i]]]++;
    for (int i = 0; i < len; i++)
        for (auto [k, id] : ask[q[i]])
            if (k >= dep[q[i]]) ans[id] += sign * cnt[k - dep[q[i]]];
    for (int i = 0; i < len; i++) cnt[dep[q[i]]] = 0;
}

void solve(int s) {
    int c = centroid(s);
    del[c] = true;
    work(c, 0, 0, 1);
    for (int v : g[c]) {
        if (del[v]) continue;
        work(v, c, 1, -1);  // 同一边的不算
        solve(v);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) g[i].clear(), ask[i].clear(), del[i] = false;
        for (int i = 1; i < n; i++) {
            int x, y;
            cin >> x >> y;
            g[x].push_back(y);
            g[y].push_back(x);
        }
        for (int i = 1; i <= m; i++) {
            int x, k;
            cin >> x >> k;
            ask[x].push_back({k, i});
            ans[i] = 0;
        }
        solve(1);
        for (int i = 1; i <= m; i++) cout << ans[i] << "\n";
    }
    return 0;
}
