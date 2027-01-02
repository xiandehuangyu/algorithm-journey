// 给一个只有左括号和右括号的字符串，最长的、连续的、正确配对的一段有多长
// 对应原库：class066/Code06_LongestValidParentheses.java
// 测试链接：https://leetcode.cn/problems/longest-valid-parentheses/
//
// 输入：一行字符串，可能是空的（长度 0 到 3 * 10^4）
// 输出：最长的一段有多长
// 样例输入：
// )()())
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int longestValidParentheses(string s) {
    int n = s.size(), ans = 0;
    vector<int> dp(n);  // dp[i]：必须以第 i 个字符结尾，往左最长有多长是配对的
    for (int i = 1; i < n; i++) {
        if (s[i] == '(') continue;  // 左括号不能当结尾，dp[i] 就是 0
        int p = i - dp[i - 1] - 1;  // 跳过前面已经配对的一整段，p 才是可能和 i 配对的位置
        if (p >= 0 && s[p] == '(') {
            dp[i] = dp[i - 1] + 2;
            if (p > 0) dp[i] += dp[p - 1];  // p 前面如果也有配对的一段，正好可以接上。像 ()(()) 就要加这一步
        }
        ans = max(ans, dp[i]);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    getline(cin, s);  // 可能是空行，用 cin >> 也能读到空字符串，但是 getline 更清楚
    while (!s.empty() && s.back() == '\r') s.pop_back();  // Windows 的换行会多一个 \r
    cout << longestValidParentheses(s) << "\n";
    return 0;
}
