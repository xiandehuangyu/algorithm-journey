// 只能用给出的几个数字（没有 0，可以重复用），能写出几个不超过 n 的正整数
// 对应原库：class084/Code02_NumbersAtMostGivenDigitSet.java
// 测试链接：https://leetcode.cn/problems/numbers-at-most-n-given-digit-set/
//
// 输入：第一行 m n，第二行 m 个数字，从小到大
// 输出：有几个
// 样例输入：
// 4 100
// 1 3 5 7
// 样例输出：
// 20

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区1开始 =====
// 写法 1：数位 dp
string num;
vector<string> a;
int dp[11];  // dp[i]：已经开始选了，而且不受限制，从第 i 位开始，有几种

// lead：前面是不是全都空着，还没有开始
int f(int i, bool limit, bool lead) {
    if (i == (int)num.size()) return !lead;  // 一个都没有选，不是数
    if (!limit && !lead && dp[i] != -1) return dp[i];
    int ans = 0;
    if (lead) ans += f(i + 1, false, true);  // 这一位也空着，位数比 n 少，后面就不受限制了
    for (auto& d : a) {
        if (limit && d[0] > num[i]) break;
        ans += f(i + 1, limit && d[0] == num[i], false);
    }
    if (!limit && !lead) dp[i] = ans;
    return ans;
}

int atMostNGivenDigitSet(vector<string>& digits, int n) {
    num = to_string(n);
    a = digits;
    memset(dp, -1, sizeof(dp));
    return f(0, true, true);
}
// ===== 提交区1结束 =====

// ===== 提交区2开始 =====
// 写法 2：直接用乘法算。提交时把 atMostNGivenDigitSet2 改名为 atMostNGivenDigitSet
int atMostNGivenDigitSet2(vector<string>& digits, int n) {
    string s = to_string(n);
    int len = s.size(), m = digits.size(), ans = 0;
    vector<int> power(len, 1);  // power[k] = m 的 k 次方：k 位随便选，有几种
    for (int k = 1; k < len; k++) {
        power[k] = power[k - 1] * m;
        ans += power[k];  // 位数比 n 少的，随便选
    }
    // 位数一样多的：前面都和 n 一样，从第 i 位开始比 n 小，后面就随便选
    for (int i = 0; i < len; i++) {
        bool same = false;
        for (auto& d : digits) {
            if (d[0] < s[i]) ans += power[len - i - 1];
            if (d[0] == s[i]) same = true;
        }
        if (!same) return ans;  // 没有办法和 n 一样了
    }
    return ans + 1;  // n 自己
}
// ===== 提交区2结束 =====

int main() {
    int m, n;
    cin >> m >> n;
    vector<string> digits(m);
    for (auto& x : digits) cin >> x;
    int ans = atMostNGivenDigitSet(digits, n);
    assert(ans == atMostNGivenDigitSet2(digits, n));  // 两种写法应该一样
    cout << ans << "\n";
    return 0;
}
