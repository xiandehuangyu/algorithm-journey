// 有几摞硬币，每次只能拿某一摞最上面的一个。一共正好拿 k 个，面值的和最大是多少
// 对应原库：class074/Code02_MaximumValueOfKcoinsFromPiles.java
// 测试链接：https://leetcode.cn/problems/maximum-value-of-k-coins-from-piles/
//
// 输入：第一行 n k（几摞、拿几个），接下来 n 行，每行先是这一摞有几个，再从上到下给出面值
// 输出：最大的和
// 样例输入：
// 2 2
// 3 1 100 3
// 3 7 8 9
// 样例输出：
// 101

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int maxValueOfCoins(vector<vector<int>>& piles, int k) {
    vector<int> dp(k + 1);  // dp[j]：看过的这些摞里，拿 j 个，最大的和
    for (auto& pile : piles) {
        // 一摞就是一组：拿 1 个、拿 2 个……只能选一种。拿 c 个，得到的是最上面 c 个的和
        vector<int> sum(1);
        for (int x : pile) sum.push_back(sum.back() + x);
        for (int j = k; j >= 0; j--)
            for (int c = 1; c <= min(j, (int)pile.size()); c++) dp[j] = max(dp[j], dp[j - c] + sum[c]);
    }
    return dp[k];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<vector<int>> piles(n);
    for (auto& pile : piles) {
        int size;
        cin >> size;
        pile.resize(size);
        for (int& x : pile) cin >> x;
    }
    cout << maxValueOfCoins(piles, k) << "\n";
    return 0;
}
