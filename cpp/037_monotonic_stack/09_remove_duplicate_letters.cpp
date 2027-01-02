// 去掉字符串里重复的字母，让每种字母正好剩下一个，不能改变剩下的字母的先后顺序。求字典序最小的结果
// 对应原库：class053/Code02_RemoveDuplicateLetters.java
// 测试链接：https://leetcode.cn/problems/remove-duplicate-letters/
//
// 输入：一个只有小写字母的字符串（长度 1 到 1e4）
// 输出：字典序最小的结果
// 样例输入：
// cbacdcbc
// 样例输出：
// acdb

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
string removeDuplicateLetters(string s) {
    int cnt[128] = {};      // 每种字母，从当前位置往后（包括自己）还有几个
    bool in[128] = {};      // 每种字母，现在在不在栈里
    for (char c : s) cnt[(int)c]++;
    string stk;             // string 也有 push_back、pop_back、back，可以直接当栈用，最后正好就是答案
    for (char c : s) {
        cnt[(int)c]--;
        // 栈里已经有了，就不要这个。前面那个更早出现，而且已经和后面的比较过了，没有理由换成这个
        if (in[(int)c]) continue;
        // 栈顶比 c 大，而且后面还会出现，就先扔掉它，让更小的 c 往前站。
        // 如果后面没有了，它就是最后的机会，绝对不能扔
        while (!stk.empty() && stk.back() > c && cnt[(int)stk.back()] > 0) {
            in[(int)stk.back()] = false;
            stk.pop_back();
        }
        stk.push_back(c);
        in[(int)c] = true;
    }
    return stk;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    cout << removeDuplicateLetters(s) << "\n";
    return 0;
}
