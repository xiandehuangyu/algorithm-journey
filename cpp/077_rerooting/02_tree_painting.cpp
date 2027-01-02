// n 个点连成一棵树，一开始都是白的。第一次随便选一个点染黑，以后每次选一个和黑点相邻的白点染黑，直到全部染完。
// 每次染之前，这个点所在的白色连通块有几个点，就得几分。最多得几分？
// 对应原库：class123/Code02_TreePainting.java
// 测试链接：https://www.luogu.com.cn/problem/CF1187E
//
// 输入：第一行 n（最大 200000）；下面 n - 1 行，每行两个连着的点
// 输出：最多得几分
// 样例输入：
// 8
// 1 4
// 5 6
// 4 5
// 6 7
// 6 8
// 2 4
// 3 4
// 样例输出：
// 28

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;
vector<int> g[N], q;
int par[N], dep[N], sz[N];
long long all[N];  // all[u]：u 当根的时候，所有点的深度加起来

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    q = {1};
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        all[1] += dep[u];
        for (int v : g[u])
            if (v != par[u]) {
                par[v] = u;
                dep[v] = dep[u] + 1;
                q.push_back(v);
            }
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = q[i];
        sz[u]++;
        sz[par[u]] += sz[u];
    }
    // 第一个染谁，谁就是根。染到 u 的时候，得的分就是 u 的子树有几个点
    // 每个点，在自己和上面所有点的子树里，都被数了一次，一共"深度 + 1"次。所以总分 = 深度加起来 + n
    long long best = all[1];
    for (int i = 1; i < n; i++) {
        int v = q[i];
        all[v] = all[par[v]] - sz[v] + (n - sz[v]);
        best = max(best, all[v]);
    }
    cout << best + n << "\n";
    return 0;
}
