// 一棵有 n 个点的树。去掉一条边，再加上一条边，让它还是一棵树，而且重心只有一个。去掉的和加上的，可以是同一条。随便回答一种
// 对应原库：class120/Code04_LinkCutCentroids.java
// 测试链接：https://www.luogu.com.cn/problem/CF1406C
//
// 输入：第一行有几组；每组第一行 n（3 到 100000，全部加起来不超过 100000），下面 n - 1 行，每行两个点，中间有一条边
// 输出：每组两行：去掉哪条边，加上哪条边
// 样例输入：
// 2
// 5
// 1 2
// 1 3
// 2 4
// 2 5
// 8
// 1 2
// 1 3
// 2 4
// 2 5
// 4 6
// 4 7
// 7 8
// 样例输出：
// 2 1
// 2 1
// 4 6
// 2 6

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
vector<int> g[N];
int par[N], sz[N], mx[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        for (int i = 1; i <= n; i++) {
            g[i].clear();
            sz[i] = 1;
            mx[i] = 0;
        }
        for (int i = 1; i < n; i++) {
            int x, y;
            cin >> x >> y;
            g[x].push_back(y);
            g[y].push_back(x);
        }
        vector<int> q = {1}, c;  // c 里放重心，有 1 个或者 2 个
        for (int i = 0; i < (int)q.size(); i++) {
            int u = q[i];
            for (int v : g[u])
                if (v != par[u]) {
                    par[v] = u;
                    q.push_back(v);
                }
        }
        for (int i = n - 1; i >= 0; i--) {
            int u = q[i], p = par[u];
            mx[u] = max(mx[u], n - sz[u]);
            sz[p] += sz[u];
            mx[p] = max(mx[p], sz[u]);
        }
        for (int u = 1; u <= n; u++)
            if (mx[u] * 2 <= n) c.push_back(u);
        int a = c[0];
        if (c.size() == 1) {  // 本来就只有一个：去掉一条连着它的边，再原样加回去
            cout << a << " " << g[a][0] << "\n" << a << " " << g[a][0] << "\n";
            continue;
        }
        // 有两个，就一定挨着，两边一样大。从 b 那一边，随便拿一个邻居 v
        // v 和它下面的，整个挪到 a 下面，a 这一边就更大了
        int b = c[1], v = g[b][0] == a ? g[b][1] : g[b][0];
        cout << b << " " << v << "\n" << a << " " << v << "\n";
    }
    return 0;
}
