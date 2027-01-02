// 有主件和附件，买附件必须先买它的主件，每个主件最多有 2 个附件。
// 每件的收益是 价格 * 重要度，总共 n 元，收益最大是多少（有依赖的背包）
// 对应原库：class073/Code05_DependentKnapsack.java
// 测试链接：https://www.luogu.com.cn/problem/P1064 （整个文件直接提交）
//
// 输入：第一行 n m（多少钱、多少件），接下来 m 行，每行 v p q：价格、重要度、主件的编号（0 表示自己是主件）
// 输出：最大的收益
// 样例输入：
// 1000 5
// 800 2 0
// 400 5 1
// 300 5 1
// 400 3 0
// 500 2 0
// 样例输出：
// 2200

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> cost(m + 1), val(m + 1), owner(m + 1);
    vector<vector<int>> sub(m + 1);  // sub[i]：主件 i 的附件
    for (int i = 1; i <= m; i++) {
        int p;
        cin >> cost[i] >> p >> owner[i];
        val[i] = cost[i] * p;
        if (owner[i]) sub[owner[i]].push_back(i);
    }

    vector<int> dp(n + 1);
    for (int i = 1; i <= m; i++) {
        if (owner[i]) continue;  // 附件跟着主件一起处理
        // 一个主件带上它的附件，看成几种"套餐"：只要主件、主件 + 附件 1、……最多 4 种，只能选一种
        vector<pair<int, int>> sets;
        for (int s = 0; s < (1 << sub[i].size()); s++) {  // s 的第 b 位是 1，就是要第 b 个附件
            int c = cost[i], v = val[i];
            for (int b = 0; b < (int)sub[i].size(); b++)
                if (s >> b & 1) c += cost[sub[i][b]], v += val[sub[i][b]];
            sets.push_back({c, v});
        }
        // j 在外面，套餐在里面：同一个 j，几种套餐互相比，只会选其中一种
        for (int j = n; j >= 0; j--)
            for (auto [c, v] : sets)
                if (j >= c) dp[j] = max(dp[j], dp[j - c] + v);
    }
    cout << dp[n] << "\n";
    return 0;
}
