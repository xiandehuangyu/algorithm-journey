// 从字符串里选出一些子串：每个都是回文，长度都不小于 k，互相不重叠。最多能选几个？
// 对应原库：class104/Code03_SplitMaximumPalindromes.java
// 测试链接：https://leetcode.cn/problems/maximum-number-of-non-overlapping-palindrome-substrings/
//
// 输入：字符串（最长 2000）和 k
// 输出：最多几个
// 样例输入：
// xabbacdcy 3
// 样例输出：
// 2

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

int maxPalindromes(string s, int k) {
    vector<int> p = manacher(s);
    int n = s.size(), ans = 0;
    int last = 0;  // 从这里开始往后，都还没有用过
    // s[l..r] 是不是回文，而且没有用到前面的。
    // 第 l 个字母在 2 * l + 1，第 r 个在 2 * r + 1，正中间就是 l + r + 1
    auto ok = [&](int l, int r) { return l >= last && p[l + r + 1] > r - l + 1; };
    // 贪心：谁最早结束，就选谁，给后面留的地方最多。
    // 长度只要试 k 和 k + 1。更长的，两头各去掉一个，还是回文，长度还是够，而且结束得更早
    for (int r = 0; r < n; r++)
        if (ok(r - k + 1, r) || ok(r - k, r)) {
            ans++;
            last = r + 1;
        }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    string s;
    int k;
    cin >> s >> k;
    cout << maxPalindromes(s, k) << "\n";
    return 0;
}
