// 字符串 s 有多少个不同的非空子序列，对 10^9 + 7 取余
// 对应原库：class066/Code08_DistinctSubsequencesII.java
// 测试链接：https://leetcode.cn/problems/distinct-subsequences-ii/
//
// 输入：一行，一个只有小写字母的字符串（长度 1 到 2000）
// 输出：有多少个，对 10^9 + 7 取余
// 样例输入：
// aba
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int distinctSubseqII(string s) {
    const long long MOD = 1000000007;
    long long all = 1;        // 到现在为止，有多少个不同的子序列。一开始只有空的，算 1 个
    long long last[26] = {};  // last[c]：以 c 结尾的有多少个
    for (char ch : s) {
        int c = ch - 'a';
        long long old = all;
        // 原来的 old 个，每个后面都加上 c，又得到 old 个，都以 c 结尾。
        // 但是原来就以 c 结尾的 last[c] 个，这次一定会再出现一遍，要减掉。
        // 减完可能是负数（取过余之后，大小关系就乱了），所以先加上 MOD
        all = (old + old - last[c] + MOD) % MOD;
        last[c] = old;  // 现在以 c 结尾的，就是刚才得到的 old 个
    }
    return (all - 1 + MOD) % MOD;  // 去掉空的
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    cout << distinctSubseqII(s) << "\n";
    return 0;
}
