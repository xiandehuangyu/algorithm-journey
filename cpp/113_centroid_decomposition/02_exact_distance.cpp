// 一棵有 n 个点的树，边有长度。问 m 次：有没有两个点，距离正好是 k？
// 对应原库：class183/Code02_Exist1.java、class183/Code02_Exist2.java
// 测试链接：https://www.luogu.com.cn/problem/P3806
//
// 输入：第一行 n m（最大 1 万、100）；后面 n - 1 行，每行 x y w，w 在 1 到 1 万之间；
//       再 m 行，每行一个 k（1 到 1000 万）
// 输出：m 行，有就是 AYE，没有就是 NAY
// 样例输入：
// 2 1
// 1 2 2
// 2
// 样例输出：
// AYE

#include <bits/stdc++.h>
using namespace std;

const int N = 10005, K = 10000005;

int n, m, k[105];
bool ok[105];
int siz[N], fa[N], dis[N], q[N];
bool del[N];
vector<pair<int, int>> g[N];
bool has[K];  // has[d]：前面走过的点里，有没有离 c 正好是 d 的

int walk(int s, int p, int d) {
    int len = 0;
    q[len++] = s, fa[s] = p, dis[s] = d;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (auto [v, w] : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, dis[v] = dis[u] + w;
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

void solve(int s) {
    int c = centroid(s);
    del[c] = true;
    vector<int> used = {0};  // has 里写过哪些格子，最后要擦掉
    has[0] = true;           // c 自己
    for (auto [v, w] : g[c]) {
        if (del[v]) continue;
        int len = walk(v, c, w);
        // 先问。m 个问题放在一起做，这样只要切一遍树
        for (int i = 0; i < len; i++)
            for (int j = 1; j <= m; j++) {
                int d = k[j] - dis[q[i]];  // 另一头要离 c 这么远
                if (d >= 0 && has[d]) ok[j] = true;
            }
        for (int i = 0; i < len; i++) {  // 再放
            int d = dis[q[i]];
            if (d < K) has[d] = true, used.push_back(d);  // 最远能有 1 亿，超过 1000 万的用不到
        }
    }
    for (int d : used) has[d] = false;  // 只擦写过的。每次都从头擦到尾，要 1 万次 1000 万步
    for (auto [v, w] : g[c])
        if (!del[v]) solve(v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    for (int j = 1; j <= m; j++) cin >> k[j];
    solve(1);
    for (int j = 1; j <= m; j++) cout << (ok[j] ? "AYE" : "NAY") << "\n";
    return 0;
}
