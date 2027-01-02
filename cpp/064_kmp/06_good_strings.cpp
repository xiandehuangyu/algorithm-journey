// 长度是 n 的小写字母串，要在 s1 和 s2 之间（按字典序，包括两头），而且里面不能出现 evil。有几个？取余
// 对应原库：class101/Code04_FindAllGoodStrings.java
// 测试链接：https://leetcode.cn/problems/find-all-good-strings/
//
// 输入：一行，n s1 s2 evil（n <= 500，evil 的长度不超过 50）
// 输出：有几个，对 1000000007 取余
// 样例输入：
// 2 aa da b
// 样例输出：
// 51

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
const int MOD = 1e9 + 7;
string num;       // 上限
int n, m;         // m 是 evil 的长度
int to[50][26];   // to[j][c]：已经对上了 evil 的前 j 个，再来一个字母 c，变成对上几个
int dp[500][50];  // dp[i][j]：第 i 位开始随便选，前面对上了 j 个，有几种。-1 是没算过

// 从第 i 位开始往后选，前面选的字母，最后几个对上了 evil 的前 j 个
// limit：前面每一位，是不是都和 num 一样。是的话，这一位最大只能选到 num[i]
int f(int i, int j, bool limit) {
    if (j == m) return 0;  // 出现了 evil，不行
    if (i == n) return 1;
    if (!limit && dp[i][j] != -1) return dp[i][j];
    int up = limit ? num[i] - 'a' : 25;
    long long ans = 0;
    for (int c = 0; c <= up; c++) ans += f(i + 1, to[j][c], limit && c == up);
    ans %= MOD;
    if (!limit) dp[i][j] = ans;  // 受限制的只会走到一次，不用记
    return ans;
}

int solve(const string& s) {  // 不超过 s 的，有几个
    num = s;
    memset(dp, -1, sizeof(dp));
    return f(0, 0, true);
}

int findGoodStrings(int len, string s1, string s2, string evil) {
    n = len;
    m = evil.size();
    vector<int> nxt(m + 1);  // next 数组，讲解在 01_kmp.cpp
    for (int i = 1, j = 0; i < m; i++) {
        while (j > 0 && evil[i] != evil[j]) j = nxt[j];
        if (evil[i] == evil[j]) j++;
        nxt[i + 1] = j;
    }
    // 每次都用 while 去跳也可以。但是 j 和 c 只有 50 × 26 种，不如先全部算好，以后直接查表
    for (int j = 0; j < m; j++)
        for (int c = 0; c < 26; c++) {
            if (c == evil[j] - 'a') to[j][c] = j + 1;   // 接上了
            else to[j][c] = j == 0 ? 0 : to[nxt[j]][c];  // 接不上，跳到 nxt[j]。它比 j 小，已经算好了
        }
    long long ans = solve(s2) - solve(s1) + MOD;
    if (s1.find(evil) == string::npos) ans++;  // s1 自己也被减掉了，如果它可以，要加回来
    return ans % MOD;
}
// ===== 提交区结束 =====

int main() {
    int len;
    string s1, s2, evil;
    cin >> len >> s1 >> s2 >> evil;
    cout << findGoodStrings(len, s1, s2, evil) << "\n";
    return 0;
}
