// 每次可以把 str1 里的某一种字母，全部变成另一种小写字母。能不能把 str1 变成 str2（两个一样长）
// 对应原库：class093/Code03_StringTransforms.java
// 测试链接：https://leetcode.cn/problems/string-transforms-into-another-string/ （会员题）
//          https://www.lintcode.com/problem/3869
//
// 输入：第一行 str1，第二行 str2
// 输出：能输出 true，不能输出 false
// 样例输入：
// aabcc
// ccdee
// 样例输出：
// true

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
bool canConvert(string str1, string str2) {
    if (str1 == str2) return true;
    vector<char> to(26);  // 每种字母要变成什么，0 表示还不知道
    for (int i = 0; i < (int)str1.size(); i++) {
        char& t = to[str1[i] - 'a'];
        if (t && t != str2[i]) return false;  // 一样的字母，永远一起变，不可能变成两种
        t = str2[i];
    }
    // str2 用满了 26 种字母，就没有多余的字母可以倒手，换不了
    return set<char>(str2.begin(), str2.end()).size() < 26;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string a, b;
    cin >> a >> b;
    cout << (canConvert(a, b) ? "true" : "false") << "\n";
    return 0;
}
