// 从 s 里至少删掉几个字符，剩下的才能是 t 的子串（空字符串也是子串）
// 对应原库：class068/Code05_MinimumDeleteBecomeSubstring.java
// 测试链接：无
//
// 输入：两行，第一行 s，第二行 t（长度 1 到 2000，只有小写字母）
// 输出：至少删掉几个
// 样例输入：
// axbc
// zabcy
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, t;
    cin >> s >> t;
    int n = s.size(), m = t.size();
    // dp[i][j]：s 的前 i 个字符，至少删几个，能变成 t 的前 j 个字符的某个后缀（可以是空的）。
    // 第一行都是 0：s 是空的，就是空的后缀，不用删
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    for (int i = 1; i <= n; i++) {
        dp[i][0] = i;  // t 是空的，只能全部删掉
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == t[j - 1]) dp[i][j] = dp[i - 1][j - 1];
            else dp[i][j] = dp[i - 1][j] + 1;  // 后缀的最后一个必须是 t[j - 1]，s 的最后一个和它不一样，只能删
        }
    }
    // 子串可以在 t 的任何地方结束，所以要看最后一行的每一格
    cout << *min_element(dp[n].begin(), dp[n].end()) << "\n";
    return 0;
}
