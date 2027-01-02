// n 个地方连成一棵树，每条路有长度。k 个人的家在其中 k 个地方。大家在 i 聚会，然后一辆车从 i 出发，把每个人送回家。
// 送完最后一个，车就停在那里，不用回来。对每个 i，车最少走多远？
// 对应原库：class123/Code07_Kamp.java
// 测试链接：https://www.luogu.com.cn/problem/P6419
//
// 输入：第一行 n k（最大都是 500000）；下面 n - 1 行，每行两个地方、中间的路有多长；下面 k 行，每行一个家
// 输出：n 行，在每个地方聚会，车最少走多远
// 样例输入：
// 7 2
// 1 2 4
// 1 3 1
// 2 5 1
// 2 4 2
// 4 7 3
// 4 6 2
// 3
// 7
// 样例输出：
// 11
// 15
// 10
// 13
// 16
// 15
// 10

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;
vector<pair<int, int>> g[N];
vector<int> q;
int par[N], up[N], num[N];  // 父亲、和父亲之间的路有多长、子树里有几个家
long long all[N];           // all[u]：从 u 出发，每个家都去一次，再回到 u，要走多远
long long fir[N], sec[N];   // 从 u 往下走，最远的家有多远；换一个孩子，第二远的有多远
long long out[N];           // 从 u 往上走，最远的家有多远

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    for (int i = 1; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    for (int i = 0; i < k; i++) {
        int x;
        cin >> x;
        num[x]++;
    }
    q = {1};
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (auto [v, w] : g[u])
            if (v != par[u]) {
                par[v] = u;
                up[v] = w;
                q.push_back(v);
            }
    }
    for (int i = n - 1; i > 0; i--) {
        int v = q[i], u = par[v];
        num[u] += num[v];
        if (num[v] == 0) continue;  // v 这边没有家，不用去
        all[1] += 2 * up[v];        // 从 1 出发，这条路要走一个来回
        long long x = fir[v] + up[v];
        if (x > fir[u]) {
            sec[u] = fir[u];
            fir[u] = x;
        } else if (x > sec[u]) {
            sec[u] = x;
        }
    }
    for (int i = 1; i < n; i++) {
        int v = q[i], u = par[v];
        all[v] = all[u];                            // 两边都有家：从哪边出发，这条路都要走一个来回
        if (num[v] == 0) all[v] += 2 * up[v];       // 家都在上面：从 v 出发，要多走这条路
        else if (num[v] == k) all[v] -= 2 * up[v];  // 家都在 v 这边：从 v 出发，不用走这条路了
        if (num[v] == k) continue;                  // 上面没有家，out[v] 就是 0
        // u 往下走最远的，要是就在 v 这一边，就换成第二远的
        long long side = num[v] > 0 && fir[v] + up[v] == fir[u] ? sec[u] : fir[u];
        out[v] = max(out[u], side) + up[v];
    }
    // 最后不用回来：最后去最远的那个家，就省下了从那里回来的路
    for (int u = 1; u <= n; u++) cout << all[u] - max(fir[u], out[u]) << "\n";
    return 0;
}
