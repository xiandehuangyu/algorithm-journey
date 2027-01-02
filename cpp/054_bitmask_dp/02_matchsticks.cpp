// 一些火柴，每根都要用，不能折断，能不能正好拼成一个正方形
// 对应原库：class080/Code02_MatchsticksToSquare.java
// 测试链接：https://leetcode.cn/problems/matchsticks-to-square/
//
// 输入：第一行 n，第二行每根火柴的长度
// 输出：能输出 true，不能输出 false
// 样例输入：
// 5
// 1 1 2 2 2
// 样例输出：
// true

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
bool makesquare(vector<int>& matchsticks) {
    vector<int>& a = matchsticks;
    int n = a.size();
    long long total = accumulate(a.begin(), a.end(), 0LL);
    if (total % 4) return false;
    long long side = total / 4;
    vector<long long> sum(1 << n);  // sum[s]：s 里的火柴，一共多长
    vector<bool> dp(1 << n);        // dp[s]：能不能只用 s 里的火柴，一条边一条边地拼，每条边都不超过 side
    dp[0] = true;
    for (int s = 0; s < 1 << n; s++) {
        if (!dp[s]) continue;
        long long cur = sum[s] % side;  // 正在拼的这条边，已经有多长。前面的边都正好是 side，取余就没有了
        for (int i = 0; i < n; i++) {
            if (s >> i & 1 || cur + a[i] > side) continue;
            dp[s | 1 << i] = true;
            sum[s | 1 << i] = sum[s] + a[i];
        }
    }
    return dp[(1 << n) - 1];
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << (makesquare(a) ? "true" : "false") << "\n";
    return 0;
}
