// 把字符串 s 变成 t，可以插入一个字符（花 a）、删除一个字符（花 b）、替换一个字符（花 c），最少花多少
// 对应原库：class068/Code02_EditDistance.java
// 测试链接：https://leetcode.cn/problems/edit-distance/ （每种都花 1）
//
// 输入：第一行 s，第二行 t，都可能是空的（长度 0 到 500，只有小写字母）；第三行三个整数 a b c（1 到 1000）
// 输出：两种写法的答案（应该一样）
// 样例输入：
// horse
// ros
// 1 1 1
// 样例输出：
// 3 3

#include <bits/stdc++.h>
using namespace std;

// 写法 1：递推
// ===== 提交区1开始 =====
int editDistance(string s, string t, int a, int b, int c) {
    int n = s.size(), m = t.size();
    // dp[i][j]：s 的前 i 个字符，变成 t 的前 j 个字符，最少花多少
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));
    for (int i = 1; i <= n; i++) dp[i][0] = i * b;  // 变成空的，只能全部删掉
    for (int j = 1; j <= m; j++) dp[0][j] = j * a;  // 从空的变，只能一个一个插入
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            if (s[i - 1] == t[j - 1]) dp[i][j] = dp[i - 1][j - 1];  // 最后一个一样，不用花钱
            else dp[i][j] = min({dp[i][j - 1] + a, dp[i - 1][j] + b, dp[i - 1][j - 1] + c});  // 插入、删除、替换
        }
    return dp[n][m];
}

int minDistance(string word1, string word2) { return editDistance(word1, word2, 1, 1, 1); }
// ===== 提交区1结束 =====

// 写法 2：只留一行。提交时把 minDistance2 改名为 minDistance
// ===== 提交区2开始 =====
int editDistance2(string s, string t, int a, int b, int c) {
    int n = s.size(), m = t.size();
    vector<int> dp(m + 1);
    for (int j = 1; j <= m; j++) dp[j] = j * a;
    for (int i = 1; i <= n; i++) {
        int leftUp = dp[0];  // 左上角那格，也就是上一行的 dp[j - 1]
        dp[0] = i * b;
        for (int j = 1; j <= m; j++) {
            int up = dp[j];
            if (s[i - 1] == t[j - 1]) dp[j] = leftUp;
            else dp[j] = min({dp[j - 1] + a, up + b, leftUp + c});
            leftUp = up;
        }
    }
    return dp[m];
}

int minDistance2(string word1, string word2) { return editDistance2(word1, word2, 1, 1, 1); }
// ===== 提交区2结束 =====

string readLine() {
    string s;
    getline(cin, s);  // 可能是空的，不能用 cin >>，它会跳过空行，去读下一行
    while (!s.empty() && s.back() == '\r') s.pop_back();  // Windows 的换行会多一个 \r
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s = readLine(), t = readLine();
    int a, b, c;
    cin >> a >> b >> c;
    cout << editDistance(s, t, a, b, c) << " " << editDistance2(s, t, a, b, c) << "\n";
    return 0;
}
