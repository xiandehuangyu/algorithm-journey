// 每种宝物有价值、重量和件数。背包最多装 t，最大价值是多少（多重背包，直接试每种拿几件）
// 对应原库：class075/Code01_BoundedKnapsack.java
// 测试链接：https://www.luogu.com.cn/problem/P1776 （会超时，这是用来看懂的写法，提交用 15 或者 17）
//
// 输入：第一行 n t（几种、能装多重），接下来 n 行，每行三个数：价值、重量、件数
// 输出：最大价值
// 样例输入：
// 4 20
// 3 9 3
// 5 9 1
// 9 4 2
// 8 1 3
// 样例输出：
// 47

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, t;
    cin >> n >> t;
    vector<int> dp(t + 1);
    for (int i = 0; i < n; i++) {
        int v, w, c;
        cin >> v >> w >> c;
        for (int j = t; j >= 0; j--)  // 拿 1 件、拿 2 件……只能选一种，就是分组背包
            for (int k = 1; k <= c && k * w <= j; k++) dp[j] = max(dp[j], dp[j - k * w] + k * v);
    }
    cout << dp[t] << "\n";
    return 0;
}
