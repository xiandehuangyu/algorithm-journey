// 一个凸多边形，每个顶点有一个数。用不相交的线把它切成三角形，每个三角形的分数是三个顶点的数乘起来，总分最小是多少
// 对应原库：class076/Code03_MinimumScoreTriangulationOfPolygon.java
// 测试链接：https://leetcode.cn/problems/minimum-score-triangulation-of-polygon/
//
// 输入：第一行 n，第二行 n 个数，是每个顶点的数（按顺时针）
// 输出：最小的总分
// 样例输入：
// 4
// 3 7 4 5
// 样例输出：
// 144

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minScoreTriangulation(vector<int>& values) {
    int n = values.size();
    // dp[l][r]：l 到 r 这些顶点，再连上 l 和 r，围成的多边形，最小的总分。不到 3 个点，是 0
    vector<vector<int>> dp(n, vector<int>(n));
    for (int l = n - 3; l >= 0; l--)
        for (int r = l + 2; r < n; r++) {
            dp[l][r] = INT_MAX;
            // l 和 r 这条边，一定在某个三角形里，第三个点是 m
            for (int m = l + 1; m < r; m++)
                dp[l][r] = min(dp[l][r], dp[l][m] + dp[m][r] + values[l] * values[m] * values[r]);
        }
    return dp[0][n - 1];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> values(n);
    for (int& x : values) cin >> x;
    cout << minScoreTriangulation(values) << "\n";
    return 0;
}
