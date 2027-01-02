// n 棵树，每棵有第一天的重量、每天长多少。一共 m 天，每天最多砍一棵，砍下来的重量最多一共是多少
// 对应原库：class094/Code05_CuttingTree.java
// 测试链接：https://pintia.cn/problem-sets/91827364500/exam/problems/type/7?problemSetProblemId=91827367873 （现在要收费，可以做下一题代替）
//
// 输入：第一行是数据组数。每组第一行 n m，第二行是每棵树第一天的重量，第三行是每棵树每天长多少
// 输出：每组输出一行，最多一共多重
// 样例输入：
// 1
// 3 2
// 10 8 6
// 1 4 5
// 样例输出：
// 22

#include <bits/stdc++.h>
using namespace std;

int maxWeight(vector<pair<int, int>>& tree, int m) {
    // 选好砍哪几棵以后，长得快的要晚点砍，所以按每天长多少，从小到大排
    sort(tree.begin(), tree.end());
    vector<int> dp(m + 1);  // dp[j]：只有 j 天，最多一共多重
    for (auto [grow, w] : tree)
        // 这棵树比前面的都长得快，要砍就最后一个砍，放在第 j 天，已经长了 j - 1 天。
        // 每棵只能砍一次，和 01 背包一样，j 从大到小
        for (int j = m; j >= 1; j--) dp[j] = max(dp[j], dp[j - 1] + w + grow * (j - 1));
    return dp[m];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<pair<int, int>> tree(n);  // (每天长多少, 第一天的重量)
        for (auto& x : tree) cin >> x.second;
        for (auto& x : tree) cin >> x.first;
        cout << maxWeight(tree, m) << "\n";
    }
    return 0;
}
