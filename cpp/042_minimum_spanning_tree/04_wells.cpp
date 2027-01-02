// 有 n 块田，每块田要么自己打一口井，要么修水道连到已经有水的田。让所有的田都有水，最少花多少钱
// 对应原库：class061/Code03_Water_Leetcode.java、class061/Code03_Water_Luogu.java
// 测试链接：
//   https://www.luogu.com.cn/problem/P1550 （整个文件直接提交）
//   https://leetcode.cn/problems/optimize-water-distribution-in-a-village/ （会员题，提交区里的函数可以直接用）
//
// 输入：第一行 n；接下来 n 行，第 i 行是在第 i 块田打井的钱；
//       接下来 n 行，每行 n 个数，第 i 行第 j 个是连接 i 和 j 的钱（1 <= n <= 300，每个数最大 100000）
// 输出：最少的钱
// 样例输入：
// 4
// 5
// 4
// 4
// 3
// 0 2 2 2
// 2 0 3 3
// 2 3 0 4
// 2 3 4 0
// 样例输出：
// 9

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int fa[10005];
int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

// wells[i - 1] 是在 i 打井的钱，pipes 里每个是 {a, b, 钱}
int minCostToSupplyWater(int n, vector<int>& wells, vector<vector<int>>& pipes) {
    vector<array<int, 3>> e;  // {钱, 两头}。钱放前面，array 会先按第一个比较大小，可以直接 sort
    // 造一个 0 号点，表示水源。在 i 打井，就是在 0 和 i 之间连一条边。这样两种花钱的办法都变成了边
    for (int i = 1; i <= n; i++) e.push_back({wells[i - 1], 0, i});
    for (auto& p : pipes) e.push_back({p[2], p[0], p[1]});
    sort(e.begin(), e.end());
    for (int i = 0; i <= n; i++) fa[i] = i;  // 从 0 开始，多了一个点
    int sum = 0;
    for (auto& [w, u, v] : e) {
        int x = find(u), y = find(v);
        if (x != y) fa[x] = y, sum += w;
    }
    return sum;  // 每个点都和 0 有边，所以一定连得起来，不用检查边数
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> wells(n);
    for (int& x : wells) cin >> x;
    vector<vector<int>> pipes;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) {
            int c;
            cin >> c;
            if (i < j) pipes.push_back({i, j, c});  // 矩阵是对称的，只要一半
        }
    cout << minCostToSupplyWater(n, wells, pipes) << "\n";
    return 0;
}
