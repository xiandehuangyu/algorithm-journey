// 有 n 种硬币，每种有面值和个数。1 到 m 里，有多少个数能正好凑出来
// 对应原库：class075/Code05_MixedKnapsack.java
// 测试链接：https://www.luogu.com.cn/problem/P10973 （整个文件直接提交）
//
// 输入：多组。每组第一行 n m，第二行先是 n 个面值，再是 n 个个数。最后一行 0 0 表示结束
// 输出：每组一行，能凑出几个
// 样例输入：
// 3 10
// 1 2 4 2 1 1
// 2 5
// 1 4 2 1
// 0 0
// 样例输出：
// 8
// 4

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    while (cin >> n >> m && (n || m)) {
        vector<int> val(n), cnt(n);
        for (int& x : val) cin >> x;
        for (int& x : cnt) cin >> x;
        // dp[j]：用看过的硬币能不能凑出 j。
        // used[j]：在能凑出 j 的办法里，现在这一种硬币最少要用几个
        vector<char> dp(m + 1);
        dp[0] = true;
        for (int i = 0; i < n; i++) {
            vector<int> used(m + 1);
            for (int j = val[i]; j <= m; j++)
                // 本来就能凑出来的，不用这一种，used 是 0。本来不行的，才从 j - val[i] 再加一个
                if (!dp[j] && dp[j - val[i]] && used[j - val[i]] < cnt[i]) {
                    dp[j] = true;
                    used[j] = used[j - val[i]] + 1;
                }
        }
        cout << count(dp.begin() + 1, dp.end(), 1) << "\n";
    }
    return 0;
}
