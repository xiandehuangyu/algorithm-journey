// 只有 0 和 1 的矩阵，求全是 1 的最大的矩形，面积是多少
// 对应原库：class052/Code05_MaximalRectangle.java
// 测试链接：https://leetcode.cn/problems/maximal-rectangle/
//
// 输入：第一行 n m；接下来 n 行，每行 m 个字符（1 <= n, m <= 200）
// 输出：最大的面积
// 样例输入：
// 4 5
// 10100
// 10111
// 11111
// 10010
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 柱状图中最大的矩形，和 05_largest_rectangle.cpp 一样
int largestRectangleArea(vector<int>& h) {
    int n = h.size(), top_ = 0, ans = 0;
    vector<int> stk(n + 1);
    for (int i = 0; i <= n; i++) {
        while (top_ && (i == n || h[stk[top_ - 1]] >= h[i])) {
            int cur = stk[--top_];
            int left = top_ ? stk[top_ - 1] : -1;
            ans = max(ans, h[cur] * (i - left - 1));
        }
        stk[top_++] = i;
    }
    return ans;
}

int maximalRectangle(vector<vector<char>>& g) {
    int m = g[0].size(), ans = 0;
    vector<int> h(m);  // h[j]：从当前这一行往上数，第 j 列有几个连续的 1
    for (auto& row : g) {
        // 每个矩形都有一条底边。规定底边必须在这一行，就变成了柱状图的问题；每一行都当一次底边，就不会漏
        // 遇到 0，柱子就断了，高度变回 0，因为矩形不能悬空，也不能包含 0
        for (int j = 0; j < m; j++) h[j] = row[j] == '0' ? 0 : h[j] + 1;
        ans = max(ans, largestRectangleArea(h));
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<char>> g(n, vector<char>(m));
    for (auto& row : g)
        for (char& c : row) cin >> c;
    cout << maximalRectangle(g) << "\n";
    return 0;
}
