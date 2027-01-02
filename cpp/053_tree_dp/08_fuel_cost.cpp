// n 个城市连成一棵树，0 是首都。每个城市有一个人、一辆车，每辆车有 seats 个座位，每走一条路用一升油。所有人都到首都，最少用几升
// 对应原库：class079/Code01_MinimumFuelCost.java
// 测试链接：https://leetcode.cn/problems/minimum-fuel-cost-to-report-to-the-capital/
//
// 输入：第一行 n seats（几个城市、几个座位），接下来 n - 1 行，每行一条路连着的两个城市
// 输出：最少几升
// 样例输入：
// 7 2
// 3 1
// 3 2
// 1 0
// 0 4
// 0 5
// 4 6
// 样例输出：
// 7

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 返回这棵子树有几个人，顺便把油加到 ans 里
int f(int u, int fa, vector<vector<int>>& g, int seats, long long& ans) {
    int people = 1;
    for (int v : g[u]) {
        if (v == fa) continue;
        int x = f(v, u, g, seats, ans);
        ans += (x + seats - 1) / seats;  // v 这边的 x 个人都要经过这条路，最少几辆车（向上取整）
        people += x;
    }
    return people;
}

long long minimumFuelCost(vector<vector<int>>& roads, int seats) {
    vector<vector<int>> g(roads.size() + 1);
    for (auto& e : roads) {
        g[e[0]].push_back(e[1]);
        g[e[1]].push_back(e[0]);
    }
    long long ans = 0;
    f(0, -1, g, seats, ans);
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, seats;
    cin >> n >> seats;
    vector<vector<int>> roads(n - 1, vector<int>(2));
    for (auto& e : roads) cin >> e[0] >> e[1];
    cout << minimumFuelCost(roads, seats) << "\n";
    return 0;
}
