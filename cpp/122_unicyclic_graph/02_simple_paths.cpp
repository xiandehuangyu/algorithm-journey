// 一个连通的图，n 个点，n 条边。有几条路，至少走一条边，又不经过同一个点两次？正着走和倒着走，算同一条
// 对应原库：class199/Code02_NumberOfSimplePaths1.java、class199/Code02_NumberOfSimplePaths2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1454E
//
// 输入：第一行有几组（最多 2 万）。每组第一行 n（3～20 万，所有的 n 加起来最多 20 万）；
// 后面 n 行，每行一条边，没有重复的
// 输出：每组一个数
// 样例输入：
// 3
// 3
// 1 2
// 2 3
// 1 3
// 4
// 1 2
// 2 3
// 3 4
// 4 2
// 5
// 1 2
// 2 3
// 1 3
// 2 5
// 4 3
// 样例输出：
// 6
// 11
// 18

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 200005;

int n;
vector<int> g[N];
int deg[N];  // 还连着几条边。0：已经拿掉了
int siz[N];  // 挂在它下面的，一共几个点，算上自己

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n;
        for (int i = 1; i <= n; i++) g[i].clear(), siz[i] = 1;
        for (int i = 1; i <= n; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        // 剥叶子：只连着一条边的点，不会在环上，拿掉。拿到没有为止，剩下的就是环
        vector<int> q;
        for (int i = 1; i <= n; i++) {
            deg[i] = g[i].size();
            if (deg[i] == 1) q.push_back(i);
        }
        for (int i = 0; i < (int)q.size(); i++) {
            int u = q[i];
            deg[u] = 0;
            for (int v : g[u])
                if (deg[v]) {  // 还在的，只有一个，它就在靠近环的那一边
                    siz[v] += siz[u];
                    if (--deg[v] == 1) q.push_back(v);
                }
        }
        // 两个点在不同的树里，环上可以走两边，有 2 条路；在同一棵树里，只有 1 条
        ll ans = (ll)n * (n - 1);  // 先当成每一对都有 2 条
        for (int i = 1; i <= n; i++)
            if (deg[i]) ans -= (ll)siz[i] * (siz[i] - 1) / 2;  // 同一棵树里的每一对，都多算了 1 条
        cout << ans << "\n";
    }
    return 0;
}
