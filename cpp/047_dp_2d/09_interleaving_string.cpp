// s3 能不能由 s1 和 s2 交错组成：两个字符串的字符，各自保持原来的先后顺序，混在一起正好是 s3
// 对应原库：class068/Code03_InterleavingString.java
// 测试链接：https://leetcode.cn/problems/interleaving-string/
//
// 输入：三行，s1、s2、s3，都可能是空的（s1、s2 长度 0 到 100，s3 长度 0 到 200，只有小写字母）
// 输出：两种写法的答案，1 表示能，0 表示不能（应该一样）
// 样例输入：
// aabcc
// dbbca
// aadbbcbcac
// 样例输出：
// 1 1

#include <bits/stdc++.h>
using namespace std;

// 写法 1：递推
// ===== 提交区1开始 =====
bool isInterleave(string s1, string s2, string s3) {
    int n = s1.size(), m = s2.size();
    if (n + m != (int)s3.size()) return false;  // 必须先判断，否则后面 s3[i + j - 1] 会越界
    // dp[i][j]：s1 的前 i 个和 s2 的前 j 个，能不能组成 s3 的前 i + j 个。
    // s3 用到了第几个，由 i 和 j 就能算出来，不用再加一个下标
    vector<vector<bool>> dp(n + 1, vector<bool>(m + 1));
    dp[0][0] = true;
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= m; j++) {
            // s3 的第 i + j 个字符，要么是 s1 的第 i 个，要么是 s2 的第 j 个
            if (i > 0 && dp[i - 1][j] && s1[i - 1] == s3[i + j - 1]) dp[i][j] = true;
            if (j > 0 && dp[i][j - 1] && s2[j - 1] == s3[i + j - 1]) dp[i][j] = true;
        }
    return dp[n][m];
}
// ===== 提交区1结束 =====

// 写法 2：只留一行。提交时改名为 isInterleave
// ===== 提交区2开始 =====
bool isInterleave2(string s1, string s2, string s3) {
    int n = s1.size(), m = s2.size();
    if (n + m != (int)s3.size()) return false;
    vector<bool> dp(m + 1);
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= m; j++) {
            if (i == 0 && j == 0) {
                dp[0] = true;
                continue;
            }
            bool up = i > 0 && dp[j] && s1[i - 1] == s3[i + j - 1];
            bool left = j > 0 && dp[j - 1] && s2[j - 1] == s3[i + j - 1];
            dp[j] = up || left;  // 必须直接赋值。如果只在 true 的时候才改，上一行留下来的 true 就会混进来
        }
    return dp[m];
}
// ===== 提交区2结束 =====

string readLine() {
    string s;
    getline(cin, s);  // 可能是空的，不能用 cin >>
    while (!s.empty() && s.back() == '\r') s.pop_back();
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string a = readLine(), b = readLine(), c = readLine();
    cout << isInterleave(a, b, c) << " " << isInterleave2(a, b, c) << "\n";
    return 0;
}
