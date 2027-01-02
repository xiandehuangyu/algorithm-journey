// 平面上有 n 块石头，坐标都不相同。一块石头，如果同一行或者同一列还有别的石头，就可以移走。最多能移走几块
// 对应原库：class057/Code01_MostStonesRemovedWithSameRowOrColumn.java
// 测试链接：https://leetcode.cn/problems/most-stones-removed-with-same-row-or-column/
//
// 输入：第一行 n；接下来 n 行，每行 x y（1 <= n <= 1000，0 <= x, y <= 1e4）
// 输出：最多移走几块
// 样例输入：
// 6
// 0 0
// 0 1
// 1 0
// 1 2
// 2 1
// 2 2
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int fa[1005];
int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

int removeStones(vector<vector<int>>& stones) {
    int n = stones.size(), sets = n;
    unordered_map<int, int> row, col;  // 每一行、每一列，遇到的第一块石头的编号
    for (int i = 0; i < n; i++) fa[i] = i;
    auto unite = [&](int x, int y) {
        x = find(x), y = find(y);
        if (x != y) fa[x] = y, sets--;
    };
    for (int i = 0; i < n; i++) {
        // 同一行的石头，不用两两合并，都和这一行的第一块合并，结果是一样的。
        // emplace：没有就放进去，已经有了就什么都不做。first 指向那一行的记录，它的 second 是第一块石头
        unite(i, row.emplace(stones[i][0], i).first->second);
        unite(i, col.emplace(stones[i][1], i).first->second);
    }
    return n - sets;  // 每个集合，最后正好剩一块
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> a(n, vector<int>(2));
    for (auto& v : a) cin >> v[0] >> v[1];
    cout << removeStones(a) << "\n";
    return 0;
}
