// 求最长的子串，里面 a、e、i、o、u 每个都出现偶数次（0 次也算偶数次）
// 对应原库：class046/Code07_EvenCountsLongestSubarray.java
// 测试链接：https://leetcode.cn/problems/find-the-longest-substring-containing-vowels-in-even-counts/
//
// 输入：一个只有小写字母的字符串（长度 1 到 5e5）
// 输出：最长的长度
// 样例输入：
// leetcodeisgreat
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int findTheLongestSubstring(string s) {
    const string vowel = "aeiou";
    // 只关心奇偶，5 个字母，每个只有奇、偶两种，一共 2^5 = 32 种状态，用一个 5 位的二进制数表示
    int first[32];
    fill(first, first + 32, -1);  // -1 表示没有出现过
    first[0] = 0;                 // 一个字符都没有时，全是偶数次
    int ans = 0, state = 0;
    for (int i = 1; i <= (int)s.size(); i++) {
        size_t k = vowel.find(s[i - 1]);
        // 多了一个，奇偶就反过来。异或 1 正好是把那一位反过来
        if (k != string::npos) state ^= 1 << k;
        // 两个前缀的状态一样，说明中间这一段，每个元音都是偶数次
        if (first[state] == -1) first[state] = i;
        else ans = max(ans, i - first[state]);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    string s;
    cin >> s;
    cout << findTheLongestSubstring(s) << "\n";
    return 0;
}
