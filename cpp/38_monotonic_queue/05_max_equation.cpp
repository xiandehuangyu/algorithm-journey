// n 个点，已经按 x 从小到大排好，x 都不相同。找两个点 i < j，满足 xj - xi <= k，让 yi + yj + (xj - xi) 最大
// 对应原库：class055/Code02_MaxValueOfEquation.java
// 测试链接：https://leetcode.cn/problems/max-value-of-equation/
//
// 输入：第一行 n k；接下来 n 行，每行 x y（2 <= n <= 1e5，-1e8 <= x, y <= 1e8，0 <= k <= 2e8，保证至少有一对满足条件）
// 输出：最大值
// 样例输入：
// 4 1
// 1 3
// 2 0
// 5 10
// 6 -10
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int findMaxValueOfEquation(vector<vector<int>>& points, int k) {
    int n = points.size(), ans = INT_MIN;  // 答案最大是 1e8 + 1e8 + 2e8 = 4e8，int 放得下
    vector<int> q(n);  // 存点的编号，从头到尾，y - x 越来越小，所以队头的 y - x 最大
    int h = 0, t = 0;
    auto val = [&](int i) { return points[i][1] - points[i][0]; };
    for (int j = 0; j < n; j++) {
        int x = points[j][0], y = points[j][1];
        // 太远的点过期。x 的间隔不固定，一次可能过期好几个，所以是 while
        while (h < t && x - points[q[h]][0] > k) h++;
        // 把式子拆开：(yi - xi) + (xj + yj)。j 固定时，后一半是固定的，只要找 yi - xi 最大的
        if (h < t) ans = max(ans, val(q[h]) + x + y);
        // 先更新答案，再把 j 放进去，因为两个点不能是同一个
        while (h < t && val(q[t - 1]) <= val(j)) t--;
        q[t++] = j;
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<vector<int>> p(n, vector<int>(2));
    for (auto& v : p) cin >> v[0] >> v[1];
    cout << findMaxValueOfEquation(p, k) << "\n";
    return 0;
}
