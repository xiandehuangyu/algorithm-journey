// 找出字符串里最长的回文子串。有几个一样长的，返回哪个都可以
// 对应原库：class104/Code01_LongestPalindromeSubstring.java
// 测试链接：https://leetcode.cn/problems/longest-palindromic-substring/
//
// 输入：一个字符串，最长 1000
// 输出：最长的回文子串（这里输出最靠左的一个）
// 样例输入：
// xabbay
// 样例输出：
// abba

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> manacher(const string& s) {  // 讲解在 01_manacher.cpp
    string t = "#";
    for (char c : s) {
        t += c;
        t += '#';
    }
    int n = t.size();
    vector<int> p(n);
    for (int i = 0, c = 0, r = 0; i < n; i++) {
        int len = i < r ? min(p[2 * c - i], r - i) : 1;
        while (i - len >= 0 && i + len < n && t[i - len] == t[i + len]) len++;
        if (i + len > r) {
            r = i + len;
            c = i;
        }
        p[i] = len;
    }
    return p;
}

string longestPalindrome(string s) {
    vector<int> p = manacher(s);
    int i = max_element(p.begin(), p.end()) - p.begin();  // 最长的，中心在哪里
    // 塞了 # 以后，这个回文从 i - p[i] + 1 开始，那里一定是一个 #。
    // 第 k 个字符前面的 #，位置是 2 * k，所以除以 2 就是原来的位置
    return s.substr((i - p[i] + 1) / 2, p[i] - 1);
}
// ===== 提交区结束 =====

int main() {
    string s;
    cin >> s;
    cout << longestPalindrome(s) << "\n";
    return 0;
}
