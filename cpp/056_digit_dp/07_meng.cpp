// l 到 r 里，含有回文（长度至少是 2 的一段，正着读反着读一样）的数，有几个。取余
// 对应原库：class085/Code02_MengNumber.java
// 测试链接：https://www.luogu.com.cn/problem/P3413 （整个文件直接提交）
//
// 输入：一行，l 和 r，最多 1000 位
// 输出：有几个，对 1000000007 取余
// 样例输入：
// 1 100
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
string num;
int dp[1005][11][11][2];

// a 是前面第二位，b 是前一位，10 表示没有。ok：前面有没有出现过回文
// 只看前两位就够了：再长的回文，中间一定有一个长度是 2 或者 3 的
int f(int i, int a, int b, bool ok, bool limit, bool lead) {
    if (i == (int)num.size()) return ok;
    if (!limit && !lead && dp[i][a][b][ok] != -1) return dp[i][a][b][ok];
    int up = limit ? num[i] - '0' : 9;
    long long ans = 0;
    for (int d = 0; d <= up; d++) {
        if (lead && d == 0) ans += f(i + 1, 10, 10, false, false, true);
        else ans += f(i + 1, b, d, ok || d == a || d == b, limit && d == up, false);
    }
    ans %= MOD;
    if (!limit && !lead) dp[i][a][b][ok] = ans;
    return ans;
}

int solve(const string& s) {
    num = s;
    memset(dp, -1, sizeof(dp));
    return f(0, 10, 10, false, true, true);
}

bool check(const string& s) {  // s 自己是不是
    for (int i = 1; i < (int)s.size(); i++)
        if (s[i] == s[i - 1] || (i >= 2 && s[i] == s[i - 2])) return true;
    return false;
}

int main() {
    string l, r;
    cin >> l >> r;
    // l 有 1000 位，减 1 不方便，所以减掉 0 到 l 的，再看 l 自己要不要加回来
    cout << ((long long)solve(r) - solve(l) + check(l) + MOD) % MOD << "\n";
    return 0;
}
