// 只有 0 和 1 的矩阵，有多少个全是 1 的子矩形
// 对应原库：class053/Code04_CountSubmatricesWithAllOnes.java
// 测试链接：https://leetcode.cn/problems/count-submatrices-with-all-ones/
//
// 输入：第一行 n m；接下来 n 行，每行 m 个数（1 <= n, m <= 150）
// 输出：子矩形的个数
// 样例输入：
// 3 3
// 1 0 1
// 1 1 0
// 1 1 0
// 样例输出：
// 13

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 柱状图里，底边贴着地面的矩形有多少个。
// 固定左右两端，高度可以是 1、2……直到这一段最矮的柱子，个数正好就是这一段的最小值。
// 所以答案是"所有子数组的最小值之和"，和 04_sum_of_minimums.cpp 一样，只是不用取余
int countFromBottom(vector<int>& h) {
    int m = h.size(), top_ = 0, ans = 0;
    vector<int> stk(m + 1);
    for (int i = 0; i <= m; i++) {
        while (top_ && (i == m || h[stk[top_ - 1]] >= h[i])) {
            int cur = stk[--top_];
            int left = top_ ? stk[top_ - 1] : -1;
            ans += (cur - left) * (i - cur) * h[cur];
        }
        stk[top_++] = i;
    }
    return ans;
}

int numSubmat(vector<vector<int>>& mat) {
    int m = mat[0].size(), ans = 0;  // 最多 (150 * 151 / 2) 的平方，大约 1.3e8，int 放得下
    vector<int> h(m);
    for (auto& row : mat) {  // 每个矩形都有一条底边，每一行都当一次底边，不重复也不会漏
        for (int j = 0; j < m; j++) h[j] = row[j] ? h[j] + 1 : 0;
        ans += countFromBottom(h);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n, vector<int>(m));
    for (auto& row : g)
        for (int& x : row) cin >> x;
    cout << numSubmat(g) << "\n";
    return 0;
}
