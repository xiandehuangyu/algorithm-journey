// 电动车最多装 cnt 单位的电，走 1 单位距离用 1 单位的电、1 单位时间。一开始没有电，在第 i 个城市充 1 单位的电要 charge[i] 的时间。
// 从 start 到 end 最少要多少时间
// 对应原库：class064/Code05_VisitCityMinCost.java
// 测试链接：https://leetcode.cn/problems/DFPeFJ/
//
// 输入：第一行 n m cnt start end；第二行 n 个数 charge；接下来 m 行，每行 u v w，表示 u 和 v 之间有一条长 w 的双向路
//       （2 <= n <= 100，1 <= m <= 200，1 <= w <= cnt <= 100，1 <= charge[i] <= 100，城市编号从 0 开始）
// 输出：最少的时间
// 样例输入：
// 4 5 6 0 3
// 2 10 4 1
// 1 3 3
// 3 2 1
// 2 1 3
// 0 1 4
// 3 0 5
// 样例输出：
// 15

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int electricCarPlan(vector<vector<int>>& paths, int cnt, int start, int end, vector<int>& charge) {
    int n = charge.size();
    vector<vector<pair<int, int>>> g(n);
    for (auto& p : paths) g[p[0]].push_back({p[1], p[2]}), g[p[1]].push_back({p[0], p[2]});
    // dist[u][e]：在城市 u，还有 e 单位的电，最少要多少时间。同一个城市，电量不同，就是不同的点
    vector<vector<int>> dist(n, vector<int>(cnt + 1, INT_MAX));
    priority_queue<array<int, 3>, vector<array<int, 3>>, greater<array<int, 3>>> pq;  // {时间, 城市, 电量}
    dist[start][0] = 0;
    pq.push({0, start, 0});
    // 从 {d, u, e} 走到 {nd, v, ne}
    auto relax = [&](int nd, int v, int ne) {
        if (nd < dist[v][ne]) dist[v][ne] = nd, pq.push({nd, v, ne});
    };
    while (!pq.empty()) {
        auto [d, u, e] = pq.top();
        pq.pop();
        if (d > dist[u][e]) continue;
        if (u == end) return d;  // 第一次取出 end，不管还剩多少电，时间都是最少的
        // 充电只写"充 1 单位"，不用枚举充多少。想充 5 单位，就连着走 5 条这样的边
        if (e < cnt) relax(d + charge[u], u, e + 1);
        for (auto [v, w] : g[u])
            if (e >= w) relax(d + w, v, e - w);
    }
    return -1;  // 题目保证能走到，不会到这里
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, cnt, s, t;
    cin >> n >> m >> cnt >> s >> t;
    vector<int> charge(n);
    for (int& x : charge) cin >> x;
    vector<vector<int>> p(m, vector<int>(3));
    for (auto& e : p) cin >> e[0] >> e[1] >> e[2];
    cout << electricCarPlan(p, cnt, s, t, charge) << "\n";
    return 0;
}
