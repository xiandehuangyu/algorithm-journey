// 求最长的子串，里面出现的每种字符，都至少出现 k 次。没有就是 0
// 对应原库：class049/Code07_LongestSubstringWithAtLeastKRepeating.java
// 测试链接：https://leetcode.cn/problems/longest-substring-with-at-least-k-repeating-characters/
//
// 输入：第一行 k；第二行是只有小写字母的字符串（长度 1 到 1e4，1 <= k <= 1e5）
// 输出：最长的长度
// 样例输入：
// 2
// ababbc
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int longestSubstring(string s, int k) {
    int n = s.size(), ans = 0;
    // 直接做没有单调性：加入一个字符，可能让不达标变成达标，也可能让达标变成不达标。
    // 所以加一个条件：规定正好有 need 种字符。种类只有 26 种，把每一种情况都做一遍
    for (int need = 1; need <= 26; need++) {
        int cnt[128] = {};
        int kinds = 0;  // 窗口里有几种字符
        int good = 0;   // 其中有几种，已经达到了 k 次
        for (int l = 0, r = 0; r < n; r++) {
            int c = s[r];
            cnt[c]++;
            if (cnt[c] == 1) kinds++;
            if (cnt[c] == k) good++;  // 必须是 ==，只在刚刚达到的那一刻加 1。k = 1 时，这两句会同时成立，没有问题
            while (kinds > need) {
                int d = s[l++];
                if (cnt[d] == k) good--;  // 现在正好是 k，去掉一个就不达标了
                if (cnt[d] == 1) kinds--;
                cnt[d]--;
            }
            // 种类不超过 need，而达标的有 need 种，说明每一种都达标了
            if (good == need) ans = max(ans, r - l + 1);
        }
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k;
    string s;
    cin >> k >> s;
    cout << longestSubstring(s, k) << "\n";
    return 0;
}
