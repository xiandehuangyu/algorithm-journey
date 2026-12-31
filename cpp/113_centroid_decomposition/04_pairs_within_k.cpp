// 一棵有 n 个点的树，边有长度。有几对点，距离不超过 k？
// 对应原库：class183/Code04_Tree1.java、class183/Code04_Tree2.java
// 测试链接：https://www.luogu.com.cn/problem/P4178
//
// 输入：第一行 n（最大 4 万）；后面 n - 1 行，每行 x y w，w 在 0 到 1000 之间；最后一行 k（0 到 2 万）
// 输出：有几对，(x, y) 和 (y, x) 只算一对
// 样例输入：
// 7
// 1 6 13
// 6 3 9
// 3 5 7
// 4 1 3
// 2 4 20
// 4 7 2
// 10
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 40005;

int n, k;
ll ans;
int siz[N], fa[N], dis[N], q[N];
bool del[N];
vector<pair<int, int>> g[N];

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

// 从 s 走下去的点里，随便挑两个，到 c 的距离加起来不超过 k，有几种挑法。s 离 c 是 d
ll pairs(int s, int p, int d) {
    int len = walk(s, p, d);
    vector<int> a;
    for (int i = 0; i < len; i++) a.push_back(dis[q[i]]);
    sort(a.begin(), a.end());
    ll res = 0;
    for (int l = 0, r = len - 1; l < r;)
        if (a[l] + a[r] <= k) res += r - l, l++;  // 最大的都行，那么第 l 个和 l + 1 到 r 的每一个都行
        else r--;                                 // 和最小的配都不行，第 r 个和谁配都不行
    return res;
}

void solve(int s) {
    int c = centroid(s);
    del[c] = true;
    ans += pairs(c, 0, 0);  // 先不管是不是同一边的，全都数上
    for (auto [v, w] : g[c]) {
        if (del[v]) continue;
        ans -= pairs(v, c, w);  // 同一边的两个点，路不经过 c，减掉。还是算到 c 的距离，所以从 w 开始
        solve(v);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    cin >> k;
    solve(1);
    cout << ans << "\n";
    return 0;
}
