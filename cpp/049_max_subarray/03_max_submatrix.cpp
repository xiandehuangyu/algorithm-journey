// 在一个矩阵里，找出一个非空的矩形，里面所有的数加起来最大
// 对应原库：class070/Code06_MaximumSubmatrix.java
// 测试链接：https://leetcode.cn/problems/max-submatrix-lcci/
//
// 输入：第一行 n m，接下来 n 行，每行 m 个数
// 输出：左上角的行、列，右下角的行、列（从 0 开始，有好几个一样大时，哪一个都可以）
// 样例输入：
// 2 2
// -1 0
// 0 -1
// 样例输出：
// 0 1 0 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> getMaxMatrix(vector<vector<int>>& matrix) {
    int n = matrix.size(), m = matrix[0].size();
    long long best = LLONG_MIN;  // 题目没有说每个数有多大，用 long long 更放心
    vector<int> ans;
    for (int up = 0; up < n; up++) {
        // sum[j]：第 j 列，从 up 行到 down 行，加起来是多少。
        // down 每往下一行，只要再加一行，不用从头开始加
        vector<long long> sum(m);
        for (int down = up; down < n; down++) {
            long long pre = 0;  // 从这里开始，和 01 题一样，找最大的一段
            int l = 0;
            for (int r = 0; r < m; r++) {
                sum[r] += matrix[down][r];
                if (pre >= 0) pre += sum[r];
                else pre = sum[r], l = r;
                if (pre > best) {
                    best = pre;
                    ans = {up, l, down, r};
                }
            }
        }
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> matrix(n, vector<int>(m));
    for (auto& row : matrix)
        for (int& x : row) cin >> x;
    vector<int> ans = getMaxMatrix(matrix);
    cout << ans[0] << " " << ans[1] << " " << ans[2] << " " << ans[3] << "\n";
    return 0;
}
