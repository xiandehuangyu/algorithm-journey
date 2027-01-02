// 用 1 到 n 组成二叉搜索树，一共有多少种样子？
// 对应原库：class147/Code04_UniqueTrees.java
// 测试链接：https://leetcode.cn/problems/unique-binary-search-trees/
//
// 输入：n（最大 19）
// 输出：有多少种
// 样例输入：
// 3
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int numTrees(int n) {
    vector<int> f(n + 1);  // f[i]：i 个点有几种样子
    f[0] = 1;              // 空的也算 1 种
    for (int i = 1; i <= n; i++)
        // 去掉最上面的一个，左边有 left 个，剩下的都在右边。左边的每一种，都可以配右边的每一种
        for (int left = 0; left < i; left++) f[i] += f[left] * f[i - 1 - left];
    return f[n];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cout << numTrees(n) << "\n";
    return 0;
}
