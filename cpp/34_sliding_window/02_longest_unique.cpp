// 求没有重复字符的最长子串的长度
// 对应原库：class049/Code02_LongestSubstringWithoutRepeatingCharacters.java
// 测试链接：https://leetcode.cn/problems/longest-substring-without-repeating-characters/
//
// 输入：一行字符串（长度 0 到 1e5，可能有字母、数字、符号、空格）
// 输出：最长的长度
// 样例输入：
// pwwkew
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// 两种写法都可以提交。写法 1 是通用的套路，写法 2 更短

// ===== 提交区1开始 =====
// 写法 1：标准的滑动窗口。加入右边的字符后，如果它重复了，就从左边一个一个地去掉，直到不重复
int lengthOfLongestSubstring(string s) {
    int cnt[256] = {}, ans = 0;
    for (int l = 0, r = 0; r < (int)s.size(); r++) {
        cnt[(unsigned char)s[r]]++;
        // 加入之前，窗口里没有重复，所以现在如果有重复，只可能是 s[r]
        while (cnt[(unsigned char)s[r]] > 1) cnt[(unsigned char)s[l++]]--;
        ans = max(ans, r - l + 1);
    }
    return ans;
}
// ===== 提交区1结束 =====

// ===== 提交区2开始（提交时改名为 lengthOfLongestSubstring） =====
// 写法 2：记住每种字符上一次出现的位置，左边直接跳过去
int lengthOfLongestSubstring2(string s) {
    int last[256], ans = 0;
    fill(last, last + 256, -1);
    for (int l = 0, r = 0; r < (int)s.size(); r++) {
        unsigned char c = s[r];
        // 必须和原来的 l 取较大的。比如 abba，处理最后的 a 时，上一个 a 在位置 0，早就不在窗口里了，
        // 如果直接 l = last[c] + 1，左边就退回去了
        l = max(l, last[c] + 1);
        ans = max(ans, r - l + 1);
        last[c] = r;
    }
    return ans;
}
// ===== 提交区2结束 =====

int main() {
    string s;
    getline(cin, s);  // 字符串里可能有空格，不能用 cin >> s
    int a = lengthOfLongestSubstring(s), b = lengthOfLongestSubstring2(s);
    assert(a == b);
    cout << a << "\n";
    return 0;
}
