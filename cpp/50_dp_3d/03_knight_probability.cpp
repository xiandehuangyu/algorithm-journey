// n * n 的棋盘，马从 (row, col) 出发走 k 步，每步在 8 个方向里随机选一个。走出棋盘就停下，最后还在棋盘上的概率是多少
// 对应原库：class069/Code03_KnightProbabilityInChessboard.java
// 测试链接：https://leetcode.cn/problems/knight-probability-in-chessboard/
//
// 输入：一行 n k row col（行、列从 0 开始）
// 输出：两种写法的答案（应该一样）
// 样例输入：
// 3 2 0 0
// 样例输出：
// 0.0625000000 0.0625000000

#include <bits/stdc++.h>
using namespace std;

// 写法 1：记忆化搜索
// ===== 提交区1开始 =====
const int DX[8] = {1, 1, -1, -1, 2, 2, -2, -2}, DY[8] = {2, -2, 2, -2, 1, -1, 1, -1};
double memo[101][25][25];

// 现在在 (i, j)，还要走 k 步，最后还在棋盘上的概率
double f(int n, int k, int i, int j) {
    if (i < 0 || i >= n || j < 0 || j >= n) return 0;  // 已经出去了，再也回不来
    if (k == 0) return 1;                              // 走完了，还在棋盘上
    double& ans = memo[k][i][j];                       // 引用：改 ans 就是改表里的那一格
    if (ans >= 0) return ans;                          // 概率不会是负数，所以用 -1 表示没有算过
    ans = 0;
    for (int d = 0; d < 8; d++) ans += f(n, k - 1, i + DX[d], j + DY[d]) / 8;
    return ans;
}

double knightProbability(int n, int k, int row, int column) {
    // 每次都要清空：棋盘的大小 n 变了，答案就变了
    for (int t = 0; t <= k; t++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) memo[t][i][j] = -1;
    return f(n, k, row, column);
}
// ===== 提交区1结束 =====

// 写法 2：按步数一层一层地算，只留两层。提交时把 knightProbability2 改名为 knightProbability
// ===== 提交区2开始 =====
double knightProbability2(int n, int k, int row, int column) {
    const int dx[8] = {1, 1, -1, -1, 2, 2, -2, -2}, dy[8] = {2, -2, 2, -2, 1, -1, 1, -1};
    vector<vector<double>> dp(n, vector<double>(n, 1));  // 还要走 0 步：在棋盘上的，都是 1
    for (int t = 1; t <= k; t++) {
        // 用到的格子在四面八方，不管按什么顺序，都会用到已经改过的，所以必须另外开一层
        vector<vector<double>> nxt(n, vector<double>(n, 0));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                for (int d = 0; d < 8; d++) {
                    int x = i + dx[d], y = j + dy[d];
                    if (x >= 0 && x < n && y >= 0 && y < n) nxt[i][j] += dp[x][y] / 8;
                }
        dp = nxt;
    }
    return dp[row][column];
}
// ===== 提交区2结束 =====

int main() {
    int n, k, row, column;
    cin >> n >> k >> row >> column;
    printf("%.10f %.10f\n", knightProbability(n, k, row, column), knightProbability2(n, k, row, column));
    return 0;
}
