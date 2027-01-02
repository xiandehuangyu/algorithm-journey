// 字符串里一共有几个回文子串。位置不一样，内容一样，也算两个
// 对应原库：class104/Code02_NumberOfPalindromeSubstrings.java
// 测试链接：https://leetcode.cn/problems/palindromic-substrings/
//
// 输入：一个字符串，最长 1000
// 输出：个数
// 样例输入：
// abba
// 样例输出：
// 6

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

int countSubstrings(string s) {
    // 同一个中心，最长的两头各去掉一个，还是回文，再去掉，还是。所以一个中心有好几个：
    // 中心是字母，最长是 5，就有 5、3、1 这 3 个，p = 6，6 / 2 = 3
    // 中心是 #，最长是 4，就有 4、2 这 2 个，p = 5，5 / 2 = 2
    // 两种正好都是 p[i] / 2
    int ans = 0;
    for (int x : manacher(s)) ans += x / 2;
    return ans;
}
// ===== 提交区结束 =====

int main() {
    string s;
    cin >> s;
    cout << countSubstrings(s) << "\n";
    return 0;
}
