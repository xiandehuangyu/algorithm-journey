// 在 s 里找最短的一段，包含 t 里的所有字符（t 里有 2 个 a，这一段里就至少要有 2 个 a）。没有就返回空字符串
// 对应原库：class049/Code03_MinimumWindowSubstring.java
// 测试链接：https://leetcode.cn/problems/minimum-window-substring/
//
// 输入：第一行 s，第二行 t（长度都是 1 到 1e5，只有大小写字母）
// 输出：最短的一段。没有时输出空行（题目保证，如果有答案，只有一个）
// 样例输入：
// ADOBECODEBANC
// ABC
// 样例输出：
// BANC

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
string minWindow(string s, string t) {
    // cnt[c] 是字符 c 的账本：负数表示还欠几个，正数表示多了几个，0 表示正好
    int cnt[128] = {};
    for (char c : t) cnt[(int)c]--;
    int debt = t.size();  // 一共还欠几个。有了它，判断是否还清只要看一个数，不用每次检查所有字符
    int len = INT_MAX, start = 0;
    for (int l = 0, r = 0; r < (int)s.size(); r++) {
        // 加入之前是负数，说明这个字符是真的需要的，总的欠账少一个。否则只是多了一个，总的欠账不变
        if (cnt[(int)s[r]]++ < 0) debt--;
        if (debt == 0) {
            // 最左边的字符是多余的，就去掉。去掉之后仍然不欠
            while (cnt[(int)s[l]] > 0) cnt[(int)s[l++]]--;
            if (r - l + 1 < len) len = r - l + 1, start = l;
        }
    }
    // 只记开头和长度，最后截取一次。如果每次更新答案都 substr，会变成 O(n^2)
    return len == INT_MAX ? "" : s.substr(start, len);
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, t;
    cin >> s >> t;
    cout << minWindow(s, t) << "\n";
    return 0;
}
