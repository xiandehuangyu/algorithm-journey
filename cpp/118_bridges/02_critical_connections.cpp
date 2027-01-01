// n 台服务器，编号 0 到 n-1，用网线连着，随便两台都能互相走到。断开一条网线，有的就走不到了，这样的叫关键连接。
// 找出所有的关键连接
// 对应原库：class191/Code02_CutEdge1.java、class191/Code02_CutEdge2.java
// 测试链接：https://leetcode.cn/problems/critical-connections-in-a-network/
//
// 输入：第一行 n、m（都是最大 10 万）；后面 m 行，每行 a b，是一条网线
// 输出：第一行，有几条；后面每行，是一条关键连接的两头。谁先谁后都行
// 样例输入：
// 4 4
// 0 1
// 1 2
// 2 0
// 1 3
// 样例输出：
// 1
// 1 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
    vector<vector<pair<int, int>>> g(n);
    for (int i = 0; i < (int)connections.size(); i++) {
        int a = connections[i][0], b = connections[i][1];
        g[a].push_back({b, i});
        g[b].push_back({a, i});
    }

    vector<vector<int>> ans;
    vector<int> cur(n), dfn(n), low(n);
    vector<int> from(n, -1);  // 边是从 0 开始编号的，所以没有，要写成 -1
    vector<int> path = {0};   // 都连在一起，从 0 出发一次就够了
    int tim = 0;
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) dfn[u] = low[u] = ++tim;
        if (cur[u] < (int)g[u].size()) {
            auto [v, i] = g[u][cur[u]++];
            if (i == from[u]) continue;
            if (!dfn[v]) {
                from[v] = i;
                path.push_back(v);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
            continue;
        }
        if (dfn[u] == low[u] && u != 0) ans.push_back(connections[from[u]]);
        path.pop_back();
        if (!path.empty()) low[path.back()] = min(low[path.back()], low[u]);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> connections(m, vector<int>(2));
    for (auto& e : connections) cin >> e[0] >> e[1];
    vector<vector<int>> ans = criticalConnections(n, connections);
    cout << ans.size() << "\n";
    for (auto& e : ans) cout << e[0] << " " << e[1] << "\n";
    return 0;
}
