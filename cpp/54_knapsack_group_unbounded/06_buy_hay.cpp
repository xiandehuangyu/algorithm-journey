// 每家公司卖一种包装，一包有多少干草、多少钱，可以买很多包。至少要买 h 磅，最少花多少钱
// 对应原库：class074/Code06_BuyingHayMinimumCost.java
// 测试链接：https://www.luogu.com.cn/problem/P2918 （整个文件直接提交）
//
// 输入：第一行 n h（几家公司、至少要多少），接下来 n 行，每行两个数：一包有多少、多少钱
// 输出：最少花多少钱
// 样例输入：
// 2 15
// 3 2
// 5 3
// 样例输出：
// 9

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, h;
    cin >> n >> h;
    vector<int> dp(h + 1, INT_MAX / 2);  // dp[j]：至少买 j 磅，最少花多少钱
    dp[0] = 0;
    for (int i = 0; i < n; i++) {
        int amount, cost;
        cin >> amount >> cost;
        // 买了这一包，还差 j - amount；已经够了，就是还差 0
        for (int j = 1; j <= h; j++) dp[j] = min(dp[j], dp[max(0, j - amount)] + cost);
    }
    cout << dp[h] << "\n";
    return 0;
}
