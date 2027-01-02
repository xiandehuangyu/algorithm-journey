// 两个字符串，写出它们的一个最长公共子序列，没有就输出 -1
// 对应原库：class086/Code01_LCS.java
// 测试链接：https://www.nowcoder.com/practice/4727c06b9ee9446cab2e859b4bb86bb8 （整个文件直接提交）
//
// 输入：两行，两个字符串
// 输出：最长公共子序列（有好几个时，任意一个）
// 样例输入：
// abdc
// badc
// 样例输出：
// adc

#include <bits/stdc++.h>
using namespace std;

short dp[5005][5005];  // dp[i][j]：a 的前 i 个和 b 的前 j 个，最长多长。最多 5000，用 short 省一半空间

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string a, b;
    getline(cin, a);
    getline(cin, b);
    int n = a.size(), m = b.size();
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1]) dp[i][j] = dp[i - 1][j - 1] + 1;
            else dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
        }
    // 从右下角倒着走回去，每一步都问：这一格是从哪里来的
    string ans;
    int i = n, j = m;
    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) {  // 从左上角来的，这个字符选了
            ans += a[i - 1];
            i--, j--;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) i--;  // 从大的那边来的
        else j--;
    }
    reverse(ans.begin(), ans.end());  // 是从后往前收集的，要倒过来
    cout << (ans.empty() ? "-1" : ans) << "\n";
    return 0;
}
