// n 块田连成一棵树，每块田里有一些奶牛。每头奶牛最多走 k 步。对每块田，有几头奶牛走得到？
// 对应原库：class123/Code05_SumOfNearby1.java、class123/Code05_SumOfNearby2.java
// 测试链接：https://www.luogu.com.cn/problem/P3047
//
// 输入：第一行 n k（n 最大 100000，k 最大 20）；下面 n - 1 行，每行两块连着的田；下面 n 行，每块田里有几头奶牛
// 输出：n 行，每块田有几头奶牛走得到
// 样例输入：
// 6 2
// 5 1
// 3 6
// 2 4
// 2 1
// 3 2
// 1
// 2
// 3
// 4
// 5
// 6
// 样例输出：
// 15
// 21
// 16
// 10
// 8
// 11

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, K = 21;
vector<int> g[N], q;
int par[N];
int in[N][K];   // in[u][j]：u 的子树里，离 u 不超过 j 步的奶牛，有几头
int all[N][K];  // all[u][j]：整棵树里，离 u 不超过 j 步的奶牛，有几头

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    for (int u = 1; u <= n; u++) {
        int c;
        cin >> c;
        for (int j = 0; j <= k; j++) in[u][j] = c;  // 自己这块田的，0 步就到了
    }
    q = {1};
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (int v : g[u])
            if (v != par[u]) {
                par[v] = u;
                q.push_back(v);
            }
    }
    for (int i = n - 1; i > 0; i--) {
        int v = q[i];
        for (int j = 1; j <= k; j++) in[par[v]][j] += in[v][j - 1];  // 走到父亲，要多走 1 步
    }
    for (int j = 0; j <= k; j++) all[1][j] = in[1][j];
    for (int i = 1; i < n; i++) {
        int v = q[i], u = par[v];
        all[v][0] = in[v][0];
        for (int j = 1; j <= k; j++) {
            // 从上面来的，先走到 u，再走 1 步到 v，所以离 u 不超过 j - 1 步
            all[v][j] = in[v][j] + all[u][j - 1];
            // all[u][j - 1] 里面，也有 v 的子树里的，已经算过了，要去掉
            // 它们离 u 不超过 j - 1 步，就是离 v 不超过 j - 2 步
            if (j >= 2) all[v][j] -= in[v][j - 2];
        }
    }
    for (int u = 1; u <= n; u++) cout << all[u][k] << "\n";
    return 0;
}
