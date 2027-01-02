// 每一秒，把 word 开头的 k 个字符拿掉，再在后面补上任意 k 个字符。
// 最少过几秒（至少 1 秒），word 能变回最开始的样子？
// 对应原库：class103/Code03_MinimumTimeToInitialStateII.java
// 测试链接：https://leetcode.cn/problems/minimum-time-to-revert-word-to-initial-state-ii/
//
// 输入：word（最长 10^6）和 k
// 输出：最少几秒
// 样例输入：
// abcabcab 2
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minimumTimeToInitialState(string s, int k) {
    int n = s.size();
    vector<int> z(n);  // z[i]：从 i 开始的那一段，和开头有几个字符一样。讲解在 07_z_function.cpp
    for (int i = 1, c = 0, r = 0; i < n; i++) {
        int len = i < r ? min(z[i - c], r - i) : 0;
        while (i + len < n && s[i + len] == s[len]) len++;
        if (i + len > r) {
            r = i + len;
            c = i;
        }
        z[i] = len;
    }
    // 拿掉了 i 个，剩下的从 i 开始。它们现在在最前面，要和 word 的开头一样，一直到头。
    // 后面补上的可以随便选，不用管
    for (int i = k; i < n; i += k)
        if (z[i] == n - i) return i / k;
    return (n + k - 1) / k;  // 都不行，就等到全部拿掉。n / k 往上取整
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    int k;
    cin >> s >> k;
    cout << minimumTimeToInitialState(s, k) << "\n";
    return 0;
}
