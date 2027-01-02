// 矩阵不会变，多次询问左上角 (r1, c1) 到右下角 (r2, c2) 这个矩形里所有数的和
// 对应原库：class048/Code01_PrefixSumMatrix.java
// 测试链接：https://leetcode.cn/problems/range-sum-query-2d-immutable/
//
// 输入：第一行 n m；接下来 n 行，每行 m 个整数；然后是询问次数 q；接下来 q 行，每行 r1 c1 r2 c2（下标从 0 开始）
// 输出：每次询问一行
// 样例输入：
// 5 5
// 3 0 1 4 2
// 5 6 3 2 1
// 1 2 0 1 5
// 4 1 0 1 7
// 1 0 3 0 5
// 3
// 2 1 4 3
// 1 1 2 2
// 1 2 2 4
// 样例输出：
// 8
// 11
// 12

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
struct NumMatrix {
    // sum[i][j]：前 i 行、前 j 列的和。多开一行一列的 0，边上的格子就不用特判。
    // 200 * 200 * 1e5 = 4e9，超过了 int，所以用 long long
    vector<vector<long long>> sum;

    NumMatrix(vector<vector<int>>& a) {
        int n = a.size(), m = a[0].size();
        sum.assign(n + 1, vector<long long>(m + 1));
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                // 上面一块 + 左边一块，左上角重复算了一次，减掉，最后加上自己
                sum[i][j] = sum[i - 1][j] + sum[i][j - 1] - sum[i - 1][j - 1] + a[i - 1][j - 1];
            }
        }
    }

    int sumRegion(int r1, int c1, int r2, int c2) {
        // 0 开始的下标，换成"前几行、前几列"：右下角都要加 1；左上角本来要减 1，正好抵消
        r2++, c2++;
        // 大的减去上面、减去左边，左上角被减了两次，加回来
        return sum[r2][c2] - sum[r1][c2] - sum[r2][c1] + sum[r1][c1];
    }
};
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m;
    vector<vector<int>> a(n, vector<int>(m));
    for (auto& v : a)
        for (int& x : v) cin >> x;
    NumMatrix s(a);
    cin >> q;
    while (q--) {
        int r1, c1, r2, c2;
        cin >> r1 >> c1 >> r2 >> c2;
        cout << s.sumRegion(r1, c1, r2, c2) << "\n";
    }
    return 0;
}
