// n * n 的网格，1 是陆地，0 是水。最多把一格 0 变成 1，最大的岛有多大
// 对应原库：class058/Code03_MakingLargeIsland.java
// 测试链接：https://leetcode.cn/problems/making-a-large-island/
//
// 输入：第一行 n；接下来 n 行，每行 n 个数（1 <= n <= 500）
// 输出：最大的面积
// 样例输入：
// 3
// 1 1 0
// 1 0 1
// 0 1 1
// 样例输出：
// 7

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};

int largestIsland(vector<vector<int>>& g) {
    int n = g.size(), ans = 0;
    vector<int> area(2);  // area[k]：编号是 k 的岛有几格。0 是水，1 是还没编号的陆地，所以岛从 2 开始编号
    vector<pair<int, int>> q(n * n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            if (g[i][j] != 1) continue;
            int id = area.size(), l = 0, r = 0;
            // 最多 25 万格，全是陆地时，递归要套 25 万层，会爆栈。
            // 所以自己开一个数组排队：q[l] 到 q[r - 1] 是已经编了号，但是还没有看过邻居的格子
            g[i][j] = id, q[r++] = {i, j};
            while (l < r) {
                auto [x, y] = q[l++];
                for (int k = 0; k < 4; k++) {
                    int nx = x + dx[k], ny = y + dy[k];
                    if (nx < 0 || nx == n || ny < 0 || ny == n || g[nx][ny] != 1) continue;
                    g[nx][ny] = id;  // 进队的时候就编号。等到出队再编，同一格会被好几个邻居重复放进来
                    q[r++] = {nx, ny};
                }
            }
            area.push_back(r);  // 一共进过队 r 格，就是岛的面积
            ans = max(ans, r);  // 可能全是陆地，没有 0 可以变，所以这里也要更新答案
        }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            if (g[i][j] != 0) continue;
            set<int> around;  // 四周可能有两格属于同一座岛，只能算一次，用 set 去掉重复
            for (int k = 0; k < 4; k++) {
                int nx = i + dx[k], ny = j + dy[k];
                if (nx >= 0 && nx < n && ny >= 0 && ny < n) around.insert(g[nx][ny]);
            }
            int sum = 1;
            for (int id : around) sum += area[id];  // 水的编号是 0，area[0] 是 0，不用特殊处理
            ans = max(ans, sum);
        }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> g(n, vector<int>(n));
    for (auto& row : g)
        for (int& x : row) cin >> x;
    cout << largestIsland(g) << "\n";
    return 0;
}
