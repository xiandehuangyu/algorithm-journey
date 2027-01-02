// n 个村庄连成一棵树。警车每天从 1 号出发，要走过所有的路，再回到 1 号。现在可以新修 k 条路（k 是 1 或者 2），想连哪两个村庄都行。
// 每条新路，每天必须正好走一次。最少要走几条路？
// 对应原库：class121/Code04_Patrol.java
// 测试链接：https://www.luogu.com.cn/problem/P3629
//
// 输入：第一行 n k（n 最大 100000）；下面 n - 1 行，每行一条路连着的两个村庄
// 输出：最少走几条路
// 样例输入：
// 8 2
// 1 2
// 3 1
// 3 4
// 5 3
// 7 5
// 8 5
// 5 6
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
vector<int> g[N], q;  // q 是走过去的顺序
int par[N], dis[N], down[N];
bool on[N];  // on[u]：u 和父亲之间的路，是不是在第一条直径上

int far(int s) {
    q = {s};
    par[s] = dis[s] = 0;
    int best = s;
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        if (dis[u] > dis[best]) best = u;
        for (int v : g[u])
            if (v != par[u]) {
                par[v] = u;
                dis[v] = dis[u] + 1;
                q.push_back(v);
            }
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int a = far(1), b = far(a);
    int ans = 2 * (n - 1) - dis[b] + 1;  // 本来每条路走两次。直径上的路，各少走一次；多走一条新路
    if (k == 2) {
        for (int u = b; u != a; u = par[u]) on[u] = true;
        int best = 0;
        for (int i = n - 1; i > 0; i--) {
            int v = q[i], u = par[v];
            // 第一条直径上的路，本来已经省了一次。再选它，就要还回去，所以算 -1
            int x = down[v] + (on[v] ? -1 : 1);
            best = max(best, down[u] + x);
            down[u] = max(down[u], x);
        }
        ans += 1 - best;
    }
    cout << ans << "\n";
    return 0;
}
