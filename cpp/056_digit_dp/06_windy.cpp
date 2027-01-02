// a 到 b 里，相邻两位数字相差至少是 2 的数，有几个（一位数都算）
// 对应原库：class085/Code01_WindyNumber.java、class085/FollowUpWindy.java
// 测试链接：https://www.luogu.com.cn/problem/P2657 （整个文件直接提交）
//          https://www.luogu.com.cn/problem/P13085 （加强版，最大 10¹⁸，也是整个文件直接提交）
//
// 输入：一行，a 和 b
// 输出：有几个
// 样例输入：
// 25 50
// 样例输出：
// 20

#include <bits/stdc++.h>
using namespace std;

string num;
long long dp[20][10];  // dp[i][prev]：已经开始选了，而且不受限制，前一位是 prev，从第 i 位开始，有几种

long long f(int i, int prev, bool limit, bool lead) {
    if (i == (int)num.size()) return !lead;
    if (!limit && !lead && dp[i][prev] != -1) return dp[i][prev];
    int up = limit ? num[i] - '0' : 9;
    long long ans = 0;
    for (int d = 0; d <= up; d++) {
        if (lead && d == 0) ans += f(i + 1, 0, false, true);  // 还没有开始
        else if (lead || abs(d - prev) >= 2) ans += f(i + 1, d, limit && d == up, false);  // 第一位没有前一位，随便选
    }
    if (!limit && !lead) dp[i][prev] = ans;
    return ans;
}

long long solve(long long n) {  // 1 到 n，有几个
    num = to_string(n);
    memset(dp, -1, sizeof(dp));
    return f(0, 0, true, true);
}

int main() {
    long long a, b;
    cin >> a >> b;
    cout << solve(b) - solve(a - 1) << "\n";
    return 0;
}
