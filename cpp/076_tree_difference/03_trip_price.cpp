// n 个城市连成一棵树，每个城市有一个价格（都是双数）。有很多次旅行，每次从 a 到 b，路上每个城市都要付它的价格，两头也要付。
// 出发以前，可以选一些城市，把价格减半，但是选的城市不能相邻。所有的旅行加起来，最少付多少？
// 对应原库：class122/Code03_MinimizePriceOfTrips1.java、class122/Code03_MinimizePriceOfTrips2.java
// 测试链接：https://leetcode.cn/problems/minimize-the-total-price-of-the-trips/
//
// 输入：第一行 n m（几个城市、几次旅行）；第二行 n 个价格；下面 n - 1 行，每行两个连着的城市；下面 m 行，每行一次旅行。城市从 0 开始编号
// 输出：最少付多少
// 样例输入：
// 4 3
// 2 2 10 6
// 0 1
// 1 2
// 1 3
// 0 3
// 2 1
// 2 3
// 样例输出：
// 23

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minimumTotalPrice(int n, vector<vector<int>>& edges, vector<int>& price, vector<vector<int>>& trips) {
    vector<vector<int>> g(n + 1);
    for (auto& e : edges) {  // 编号都加 1，把 0 空出来，当成树的外面
        g[e[0] + 1].push_back(e[1] + 1);
        g[e[1] + 1].push_back(e[0] + 1);
    }
    vector<int> q = {1}, par(n + 1), dep(n + 1), cnt(n + 1);
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (int v : g[u])
            if (v != par[u]) {
                par[v] = u;
                dep[v] = dep[u] + 1;
                q.push_back(v);
            }
    }
    for (auto& t : trips) {
        int a = t[0] + 1, b = t[1] + 1;
        cnt[a]++;
        cnt[b]++;
        while (a != b) {  // n 只有 50，深的那个一步一步往上走就行，不用倍增
            if (dep[a] < dep[b]) swap(a, b);
            a = par[a];
        }
        cnt[a]--;
        cnt[par[a]]--;
    }
    // no[u]：u 不减半，u 的子树里一共付多少。yes[u]：u 减半
    vector<int> no(n + 1), yes(n + 1);
    for (int i = n - 1; i >= 0; i--) {
        int u = q[i], p = par[u];
        no[u] += price[u - 1] * cnt[u];
        yes[u] += price[u - 1] * cnt[u] / 2;
        cnt[p] += cnt[u];  // 一边把次数往上交，一边做树形 dp
        no[p] += min(no[u], yes[u]);
        yes[p] += no[u];  // 父亲减半了，u 就不能减半
    }
    return min(no[1], yes[1]);
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> price(n);
    for (int& x : price) cin >> x;
    vector<vector<int>> edges(n - 1, vector<int>(2)), trips(m, vector<int>(2));
    for (auto& e : edges) cin >> e[0] >> e[1];
    for (auto& t : trips) cin >> t[0] >> t[1];
    cout << minimumTotalPrice(n, edges, price, trips) << "\n";
    return 0;
}
