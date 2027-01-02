// n 个点连成一棵树。最多可以剪断一条边，再连上一条新的边，还要是一棵树。每个点，能不能变成重心？
// 重心：拿掉它，剩下的每一块，都不超过 n 的一半
// 对应原库：class123/Code06_Centroids.java
// 测试链接：https://www.luogu.com.cn/problem/CF708C
//
// 输入：第一行 n（最大 400000）；下面 n - 1 行，每行两个连着的点
// 输出：n 个数，能就是 1，不能就是 0
// 样例输入：
// 10
// 1 2
// 1 3
// 1 4
// 2 5
// 2 6
// 3 7
// 3 8
// 4 9
// 5 10
// 样例输出：
// 1 1 1 1 1 0 1 1 1 0

#include <bits/stdc++.h>
using namespace std;

const int N = 400005;
vector<int> g[N], q;
int par[N], sz[N];
int in[N];           // in[u]：u 的子树里，能剪下来的最大一块，不能超过一半
int out[N];          // out[u]：u 的子树外面，能剪下来的最大一块，不能超过一半
int fir[N], sec[N];  // u 的孩子里，in 最大的是几，第二大的是几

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
        for (int v : g[u])
            if (v != par[u]) {
                par[v] = u;
                q.push_back(v);
            }
    }
    int half = n / 2;
    for (int i = n - 1; i >= 0; i--) {
        int u = q[i], p = par[u];
        sz[u]++;
        sz[p] += sz[u];
        in[u] = sz[u] <= half ? sz[u] : fir[u];  // 整棵子树不超过一半，就全拿下来；不然，看孩子里最大的
        if (in[u] > fir[p]) {
            sec[p] = fir[p];
            fir[p] = in[u];
        } else if (in[u] > sec[p]) {
            sec[p] = in[u];
        }
    }
    for (int i = 1; i < n; i++) {
        int v = q[i], u = par[v];
        // u 的孩子里最大的，要是就在 v 这一边，就换成第二大的
        int side = in[v] == fir[u] ? sec[u] : fir[u];
        out[v] = n - sz[v] <= half ? n - sz[v] : max(out[u], side);
    }
    for (int u = 1; u <= n; u++) {
        bool ok = true;
        // 超过一半的，最多只有一块。从它里面剪下来最大的一块，直接连到 u 上，看剩下的还超不超过一半
        if (n - sz[u] > half) ok = n - sz[u] - out[u] <= half;
        for (int v : g[u])
            if (v != par[u] && sz[v] > half) ok = sz[v] - in[v] <= half;
        cout << ok << " ";
    }
    cout << "\n";
    return 0;
}
