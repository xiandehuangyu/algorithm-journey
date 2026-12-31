// 一棵有 n 个点的树，边有长度。有几对点，中间的路不超过 L 条边，长度加起来不超过 W？
// 对应原库：class183/Code05_CloseVertices1.java、class183/Code05_CloseVertices2.java
// 测试链接：https://www.luogu.com.cn/problem/CF293E
//
// 输入：第一行 n L W（n 最大 10 万，L 在 1 到 n 之间，W 最大 10^9）；
//       后面 n - 1 行，依次是第 2 个点到第 n 个点：连着前面的哪个点，边有多长（0 到 1 万）
// 输出：有几对
// 样例输入：
// 4 4 6
// 1 3
// 1 4
// 1 3
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 100005;

int n, L, W;
ll ans;
int siz[N], fa[N], dis[N], dep[N], q[N];
bool del[N];
vector<pair<int, int>> g[N];
int tr[N];  // 树状数组，下标是走了几条边，里面是有几个点

void add(int e, int x) {
    for (int i = e + 1; i <= n + 1; i += i & -i) tr[i] += x;  // 边数可以是 0，所以下标往后挪一格
}

int count(int e) {  // 不超过 e 条边的，有几个点
    int res = 0;
    for (int i = e + 1; i > 0; i -= i & -i) res += tr[i];
    return res;
}

int walk(int s, int p, int d, int e) {
    int len = 0;
    q[len++] = s, fa[s] = p, dis[s] = d, dep[s] = e;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (auto [v, w] : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, dis[v] = dis[u] + w, dep[v] = dep[u] + 1;
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s) {
    int len = walk(s, 0, 0, 0);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

// 从 s 走下去的点里，随便挑两个，两个条件都满足，有几种挑法。s 离 c 是 d，隔着 e 条边
ll pairs(int s, int p, int d, int e) {
    int len = walk(s, p, d, e);
    vector<pair<int, int>> a;  // 离 c 多远，隔着几条边
    for (int i = 0; i < len; i++) a.push_back({dis[q[i]], dep[q[i]]});
    sort(a.begin(), a.end());
    for (auto [x, y] : a) add(y, 1);
    ll res = 0;
    for (int l = 0, r = len - 1; l <= r;)  // 树状数组里，总是正好放着第 l 个到第 r 个
        if (a[l].first + a[r].first <= W) {
            add(a[l].second, -1);                // 自己不能和自己配
            res += count(L - a[l].second), l++;  // 长度都行了，再看边数够不够少
        } else {
            add(a[r].second, -1), r--;
        }
    return res;
}

void solve(int s) {
    int c = centroid(s);
    del[c] = true;
    ans += pairs(c, 0, 0, 0);
    for (auto [v, w] : g[c]) {
        if (del[v]) continue;
        ans -= pairs(v, c, w, 1);
        solve(v);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> L >> W;
    for (int i = 2; i <= n; i++) {
        int p, w;
        cin >> p >> w;
        g[i].push_back({p, w});
        g[p].push_back({i, w});
    }
    solve(1);
    cout << ans << "\n";
    return 0;
}
