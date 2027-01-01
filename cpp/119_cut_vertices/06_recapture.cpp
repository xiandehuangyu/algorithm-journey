// n 个据点，用路连着，随便两个都能互相走到。要把它们一个一个夺回来。夺第 j 个，要花 cost[j]；
// 要是挨着一个已经夺回来的，就不用花。每夺一个，还没夺回来的，都要还连在一起（不能经过夺回来的）。最少花多少
// 对应原库：class193/Code06_Recapture1.java、class193/Code06_Recapture2.java
// 测试链接：https://leetcode.cn/problems/s5kipK/
//
// 输入：第一行 n、m（都是最大 10 万）；第二行，夺每一个要花多少（最大 10 亿）；
//       后面 m 行，每行 x y，是一条路。据点从 0 开始编号，没有重复的路，也没有自己连自己的路
// 输出：最少花多少
// 样例输入：
// 6 7
// 1 2 3 4 5 6
// 0 1
// 0 2
// 1 3
// 2 3
// 1 2
// 2 4
// 2 5
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
long long minimumCost(vector<int>& cost, vector<vector<int>>& roads) {
    int n = cost.size();
    vector<vector<int>> g(n);
    for (auto& e : roads) {
        g[e[0]].push_back(e[1]);
        g[e[1]].push_back(e[0]);
    }

    vector<vector<int>> blocks;
    vector<int> cur(n), dfn(n), low(n), sta;
    vector<int> path = {0};  // 都连在一起，从 0 出发一次就够了
    int tim = 0;
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta.push_back(u);
        }
        if (cur[u] < (int)g[u].size()) {
            int v = g[u][cur[u]++];
            if (!dfn[v]) path.push_back(v);
            else low[u] = min(low[u], dfn[v]);
            continue;
        }
        int v = u;
        path.pop_back();
        if (path.empty()) break;
        u = path.back();
        low[u] = min(low[u], low[v]);
        if (low[v] >= dfn[u]) {
            blocks.push_back({u});
            int x;
            do {
                x = sta.back();
                sta.pop_back();
                blocks.back().push_back(x);
            } while (x != v);
        }
    }

    // 只有一块，没有割点：随便先夺哪一个，后面的都不用再花
    if (blocks.size() == 1) return *min_element(cost.begin(), cost.end());

    vector<int> in(n);  // 这个点在几块里。在两块以上的，就是割点
    for (auto& block : blocks)
        for (int x : block) in[x]++;

    long long sum = 0;
    int mx = 0;
    for (auto& block : blocks) {
        int cuts = 0, mn = INT_MAX;  // 这一块里有几个割点；不是割点的，最少花多少
        for (int x : block) {
            if (in[x] >= 2) cuts++;
            else mn = min(mn, cost[x]);
        }
        if (cuts == 1) {  // 只有一个割点，是边上的块，要在里面先花一次
            sum += mn;
            mx = max(mx, mn);
        }
    }
    return sum - mx;  // 有一块可以留到最后，不用花。留最贵的
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> cost(n);
    for (int& c : cost) cin >> c;
    vector<vector<int>> roads(m, vector<int>(2));
    for (auto& e : roads) cin >> e[0] >> e[1];
    cout << minimumCost(cost, roads) << "\n";
    return 0;
}
