// 用给出的数字（不用全用上），拼一个最大的回文数，不能有前导 0
// 对应原库：class094/Code02_LargestPalindromicNumber.java
// 测试链接：https://leetcode.cn/problems/largest-palindromic-number/
//
// 输入：一行，一串数字
// 输出：最大的回文数
// 样例输入：
// 444947137
// 样例输出：
// 7449447

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
string largestPalindromic(string num) {
    vector<int> cnt(10);
    for (char c : num) cnt[c - '0']++;
    string left, mid;  // 左半边，正中间的一个
    for (int d = 9; d >= 0; d--) {
        // 能凑成对的都用上，大的放外面。0 不能放在最外面，所以左边还是空的时候，不能放 0
        if (d > 0 || !left.empty()) left += string(cnt[d] / 2, char('0' + d));
        // 多出来一个的，最大的那个放正中间
        if (cnt[d] % 2 && mid.empty()) mid = char('0' + d);
    }
    if (left.empty() && mid.empty()) return "0";  // 全是 0，而且有偶数个
    return left + mid + string(left.rbegin(), left.rend());
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    cout << largestPalindromic(s) << "\n";
    return 0;
}
