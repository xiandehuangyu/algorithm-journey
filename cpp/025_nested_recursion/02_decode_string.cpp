// 字符串解码：3[a2[c]] 表示 a2[c] 重复 3 次，也就是 accaccacc
// 对应原库：class039/Code02_DecodeString.java
// 测试链接：https://leetcode.cn/problems/decode-string/
//
// 输入：一个字符串
// 输出：解码之后的字符串
// 样例输入：
// 3[a2[c]]ef
// 样例输出：
// accaccaccef

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
string s;
int where;

// 从 i 开始解码，遇到 ] 或者字符串结束就停，返回这一段的结果
string f(int i) {
    string path;
    int cnt = 0;
    while (i < (int)s.size() && s[i] != ']') {
        if (isalpha(s[i])) path += s[i++];
        else if (isdigit(s[i])) cnt = cnt * 10 + (s[i++] - '0');  // 次数可能不止一位，比如 100[a]
        else {  // 遇到 [
            string sub = f(i + 1);
            i = where + 1;
            while (cnt--) path += sub;
            cnt = 0;  // 必须清零：上面的循环结束时，cnt 是 -1
        }
    }
    where = i;
    return path;
}

string decodeString(string str) {
    s = str;
    return f(0);
}
// ===== 提交区结束 =====

int main() {
    string str;
    cin >> str;
    cout << decodeString(str) << "\n";
    return 0;
}
