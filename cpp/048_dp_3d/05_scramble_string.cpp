// 把一个字符串切成左右两段，可以交换，也可以不交换，然后对每一段继续这样做，直到只剩一个字符。
// 给两个一样长的字符串，问 s1 能不能这样变成 s2
// 对应原库：class069/Code05_ScrambleString.java
// 测试链接：https://leetcode.cn/problems/scramble-string/
//
// 输入：两行，两个一样长的字符串（长度 1 到 30，只有小写字母）
// 输出：两种写法的答案（应该一样），1 表示能，0 表示不能
// 样例输入：
// great
// rgeat
// 样例输出：
// 1 1

#include <bits/stdc++.h>
using namespace std;

// 写法 1：记忆化搜索
// ===== 提交区1开始 =====
int memo[30][30][31];  // 0：没有算过，1：能，-1：不能

// s1 从 i 开始的 len 个字符，能不能变成 s2 从 j 开始的 len 个字符。
// 两段一样长，所以只要三个参数，不用记两个右端点
bool f(string& s1, string& s2, int i, int j, int len) {
    if (len == 1) return s1[i] == s2[j];
    int& ans = memo[i][j][len];
    if (ans != 0) return ans == 1;
    ans = -1;
    for (int k = 1; k < len; k++) {  // s1 的左边切 k 个
        // 不交换：左边对左边，右边对右边
        bool same = f(s1, s2, i, j, k) && f(s1, s2, i + k, j + k, len - k);
        // 交换：s1 的左边 k 个，跑到了 s2 的最右边 k 个
        bool swapped = !same && f(s1, s2, i, j + len - k, k) && f(s1, s2, i + k, j, len - k);
        if (same || swapped) {
            ans = 1;
            break;
        }
    }
    return ans == 1;
}

bool isScramble(string s1, string s2) {
    memset(memo, 0, sizeof memo);  // 力扣会连续调用很多次，每次都要清空
    return f(s1, s2, 0, 0, s1.size());
}
// ===== 提交区1结束 =====

// 写法 2：递推。提交时把 isScramble2 改名为 isScramble
// ===== 提交区2开始 =====
bool isScramble2(string s1, string s2) {
    int n = s1.size();
    // dp[len][i][j]：s1 从 i 开始的 len 个，能不能变成 s2 从 j 开始的 len 个
    vector<vector<vector<char>>> dp(n + 1, vector<vector<char>>(n, vector<char>(n)));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) dp[1][i][j] = s1[i] == s2[j];
    // 长的用到短的，所以最外层按长度从小到大
    for (int len = 2; len <= n; len++)
        for (int i = 0; i + len <= n; i++)
            for (int j = 0; j + len <= n; j++)
                for (int k = 1; k < len && !dp[len][i][j]; k++)  // 已经知道能了，就不用再试
                    dp[len][i][j] = (dp[k][i][j] && dp[len - k][i + k][j + k]) ||
                                    (dp[k][i][j + len - k] && dp[len - k][i + k][j]);
    return dp[n][0][0];
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s1, s2;
    cin >> s1 >> s2;
    cout << isScramble(s1, s2) << " " << isScramble2(s1, s2) << "\n";
    return 0;
}
