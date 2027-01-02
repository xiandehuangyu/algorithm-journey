// 把 abc...xyz 首尾相接、无限重复，得到一个无限长的字符串 base。s 有多少个不同的非空子串，也在 base 里出现
// 对应原库：class066/Code07_UniqueSubstringsWraparoundString.java
// 测试链接：https://leetcode.cn/problems/unique-substrings-in-wraparound-string/
//
// 输入：一行，一个只有小写字母的字符串（长度 1 到 10^5）
// 输出：有多少个
// 样例输入：
// zab
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int findSubstringInWraproundString(string s) {
    int best[26] = {};  // best[c]：以字母 c 结尾、一直连着的，最长有多长
    int len = 0;        // 以现在这个字母结尾，最长有多长
    for (int i = 0; i < (int)s.size(); i++) {
        // 加 26 再取余，是为了让 z 后面接 a 也算连着：'a' - 'z' + 26 = 1
        if (i > 0 && (s[i] - s[i - 1] + 26) % 26 == 1) len++;
        else len = 1;
        int c = s[i] - 'a';
        // 以 c 结尾、长度是 L 的，只有一种样子。所以最长是多少，就有多少种，短的都包含在长的里面，取最大值就能去重
        best[c] = max(best[c], len);
    }
    return accumulate(best, best + 26, 0);
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    cout << findSubstringInWraproundString(s) << "\n";
    return 0;
}
