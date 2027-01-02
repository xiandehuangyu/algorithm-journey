// 在字符串里找最长的一段，它可以从中间切开，变成两个回文（两个都不能是空的）
// 对应原库：class104/Code05_LongestDoublePalindrome.java
// 测试链接：https://www.luogu.com.cn/problem/P4555
//
// 输入：一个小写字母组成的字符串，长度 2 到 10^5
// 输出：最长有多长
// 样例输入：
// xabaccy
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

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

int main() {
    string s;
    cin >> s;
    vector<int> p = manacher(s);
    int n = p.size();
    // 切开的地方，一定是一个 #，下标是偶数。
    // L[j]：在 j 结束的回文，最长有多长。R[j]：从 j 开始的回文，最长有多长
    vector<int> L(n), R(n);
    // 中心是 i，结束在 j，长度就是 j - i，所以中心越靠左越长。
    // i 从左往右，第一个盖得住 j 的，就是最好的。j 填好了就往右走，不会回头
    for (int i = 0, j = 0; i < n; i++)
        for (; j < i + p[i]; j += 2) L[j] = j - i;
    for (int i = n - 1, j = n - 1; i >= 0; i--)
        for (; j > i - p[i]; j -= 2) R[j] = i - j;
    int ans = 0;
    for (int j = 2; j < n - 1; j += 2) ans = max(ans, L[j] + R[j]);  // 最左、最右的 # 不能切，有一边会是空的
    cout << ans << "\n";
    return 0;
}
