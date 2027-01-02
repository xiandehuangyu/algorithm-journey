// 1 到 26 分别表示 A 到 Z。给一串数字，把它切开、翻译成字母，一共有多少种办法。"06" 这样前面有 0 的不算 6
// 对应原库：class066/Code03_DecodeWays.java
// 测试链接：https://leetcode.cn/problems/decode-ways/
//
// 输入：一行，一个只有数字的字符串（长度 1 到 100，答案不超过 int）
// 输出：两种写法的答案（应该一样）
// 样例输入：
// 226
// 样例输出：
// 3 3

#include <bits/stdc++.h>
using namespace std;

// 写法 1：递推
// ===== 提交区1开始 =====
int numDecodings(string s) {
    int n = s.size();
    vector<int> dp(n + 2);  // dp[i]：从 i 到最后，有多少种办法。多开一个，i + 2 就不会越界
    dp[n] = 1;              // 切完了，这是 1 种办法，不是 0 种
    for (int i = n - 1; i >= 0; i--) {
        if (s[i] == '0') continue;  // 没有以 0 开头的，dp[i] 就是 0
        dp[i] = dp[i + 1];          // 切 1 位
        if (i + 1 < n && (s[i] - '0') * 10 + (s[i + 1] - '0') <= 26) dp[i] += dp[i + 2];  // 切 2 位
    }
    return dp[0];
}
// ===== 提交区1结束 =====

// 写法 2：dp[i] 只用到后面两个，所以只留两个数。提交时改名为 numDecodings
// ===== 提交区2开始 =====
int numDecodings2(string s) {
    int n = s.size(), a = 1, b = 0;  // a 是 dp[i + 1]，b 是 dp[i + 2]
    for (int i = n - 1; i >= 0; i--) {
        int c = 0;
        if (s[i] != '0') {
            c = a;
            if (i + 1 < n && (s[i] - '0') * 10 + (s[i + 1] - '0') <= 26) c += b;
        }
        b = a, a = c;  // 往前走一格，先改 b 再改 a，反过来 a 就丢了
    }
    return a;
}
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    cout << numDecodings(s) << " " << numDecodings2(s) << "\n";
    return 0;
}
