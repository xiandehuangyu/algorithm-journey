// num1 到 num2 里，各位数字加起来在 min_sum 到 max_sum 之间的数，有几个。取余
// 对应原库：class084/Code03_CountOfIntegers.java
// 测试链接：https://leetcode.cn/problems/count-of-integers/
//
// 输入：一行，num1 num2 min_sum max_sum（num1、num2 最多 23 位）
// 输出：有几个，对 1000000007 取余
// 样例输入：
// 1 12 1 8
// 样例输出：
// 11

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
const int MOD = 1e9 + 7;
string num;      // 上限
int low, high;   // 数字的和的范围
int dp[23][401];  // dp[i][sum]：第 i 位开始随便选，前面的和是 sum，有几个。-1 是没算过

// 从第 i 位开始往后选，前面选的加起来是 sum
// limit：前面每一位，是不是都和 num 一样。是的话，这一位最大只能选到 num[i]
int f(int i, int sum, bool limit) {
    if (sum > high) return 0;
    if (i == (int)num.size()) return sum >= low;
    if (!limit && dp[i][sum] != -1) return dp[i][sum];
    int up = limit ? num[i] - '0' : 9;
    long long ans = 0;
    for (int d = 0; d <= up; d++)
        ans += f(i + 1, sum + d, limit && d == up);  // 只有一直选最大的，才一直受限制
    ans %= MOD;
    if (!limit) dp[i][sum] = ans;  // 受限制的只会走到一次，不用记
    return ans;
}

int solve(const string& s) {  // 0 到 s，有几个
    num = s;
    memset(dp, -1, sizeof(dp));
    return f(0, 0, true);
}

int count(string num1, string num2, int min_sum, int max_sum) {
    low = min_sum;
    high = max_sum;
    long long ans = solve(num2) - solve(num1) + MOD;
    int sum = 0;  // num1 自己也被减掉了，如果它符合，要加回来
    for (char c : num1) sum += c - '0';
    if (low <= sum && sum <= high) ans++;
    return ans % MOD;
}
// ===== 提交区结束 =====

int main() {
    string a, b;
    int lo, hi;
    cin >> a >> b >> lo >> hi;
    cout << count(a, b, lo, hi) << "\n";
    return 0;
}
