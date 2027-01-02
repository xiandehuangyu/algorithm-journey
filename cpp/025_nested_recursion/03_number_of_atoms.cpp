// 分子式里每种原子有多少个：K4(ON(SO3)2)2 里有 4 个 K、2 个 N、14 个 O、4 个 S
// 对应原库：class039/Code03_NumberOfAtoms.java
// 测试链接：https://leetcode.cn/problems/number-of-atoms/
//
// 输入：一个分子式
// 输出：按字母顺序，原子名后面跟着个数，个数是 1 就省略
// 样例输入：
// K4(ON(SO3)2)2
// 样例输出：
// K4N2O14S4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
string s;
int where;

// 从 i 开始读一个数字，i 会跟着往后走。没有数字，表示 1 个
int readNum(int& i) {
    int x = 0;
    while (i < (int)s.size() && isdigit(s[i])) x = x * 10 + (s[i++] - '0');
    return x ? x : 1;  // 题目保证不会写 0 个，所以 x 是 0 就说明没有写
}

// 从 i 开始统计，遇到 ) 或者字符串结束就停，返回这一段的原子表。用 map，因为最后要按字母顺序输出
map<string, int> f(int i) {
    map<string, int> ans;
    while (i < (int)s.size() && s[i] != ')') {
        if (s[i] == '(') {
            auto sub = f(i + 1);
            i = where + 1;
            int k = readNum(i);  // 括号后面的倍数，对括号里的所有原子都有效
            for (auto& [name, cnt] : sub) ans[name] += cnt * k;
        } else {
            string name(1, s[i++]);  // 一个大写字母开头
            while (i < (int)s.size() && islower(s[i])) name += s[i++];  // 后面跟着若干个小写字母
            ans[name] += readNum(i);  // 同一种原子可能出现很多次，要累加
        }
    }
    where = i;
    return ans;
    // 原库是"遇到下一个原子时，再结算上一个"，和前两题的写法统一。
    // 这里数字总是紧跟在原子或括号的后面，所以当场读完、当场结算，更容易写对
}

string countOfAtoms(string formula) {
    s = formula;
    string ans;
    for (auto& [name, cnt] : f(0)) {
        ans += name;
        if (cnt > 1) ans += to_string(cnt);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    string str;
    cin >> str;
    cout << countOfAtoms(str) << "\n";
    return 0;
}
