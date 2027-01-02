// 有向图的边长可以是负数。从 1 号点出发，能不能走到负环（走一圈，总长度是负数）（SPFA）
// 对应原库：class065/Code04_SPFA.java
// 测试链接：https://www.luogu.com.cn/problem/P3385 （整个文件直接提交）
//
// 输入：第一行 T，有 T 组数据。每组第一行 n m；接下来 m 行，每行 u v w：w >= 0 时，u 和 v 之间是双向边；w < 0 时，只有 u 到 v 的边
//       （1 <= T <= 10，1 <= n <= 2000，1 <= m <= 3000，-10^4 <= w <= 10^4）
// 输出：每组一行，能走到负环输出 YES，否则输出 NO
// 样例输入：
// 2
// 3 4
// 1 2 2
// 1 3 4
// 2 3 1
// 3 1 -3
// 3 3
// 1 2 3
// 2 3 4
// 3 1 -8
// 样例输出：
// NO
// YES

#include <bits/stdc++.h>
using namespace std;

const int N = 2005;
vector<pair<int, int>> g[N];
int dist[N];
int len[N];      // 现在这条到 x 的路，经过了几条边
bool inQue[N];  // 是不是正在队列里等着

bool hasNegativeCycle(int n) {
    fill(dist + 1, dist + n + 1, INT_MAX);
    fill(len + 1, len + n + 1, 0);
    fill(inQue + 1, inQue + n + 1, false);
    queue<int> q;
    dist[1] = 0;
    q.push(1);
    inQue[1] = true;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        inQue[u] = false;  // 出了队列，以后如果又变小了，还可以再进来。这和 Dijkstra 不同，取出来不代表已经确定
        for (auto [v, w] : g[u]) {
            if (dist[u] + w >= dist[v]) continue;
            dist[v] = dist[u] + w;
            len[v] = len[u] + 1;
            // 一共 n 个点，路上有 n 条边，就经过了 n + 1 个点，一定有点重复了，也就是绕了一圈。
            // 绕一圈回来反而更短，这一圈就是负的
            if (len[v] >= n) return true;
            // 已经在队列里等着的，不用再放一份，轮到它的时候，用的就是最新的 dist
            if (!inQue[v]) q.push(v), inQue[v] = true;
        }
    }
    return false;  // 队列空了，谁也变不了更小，说明没有负环
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        for (int i = 1; i <= n; i++) g[i].clear();
        while (m--) {
            int u, v, w;
            cin >> u >> v >> w;
            g[u].push_back({v, w});
            if (w >= 0) g[v].push_back({u, w});
        }
        cout << (hasNegativeCycle(n) ? "YES" : "NO") << "\n";
    }
    return 0;
}
