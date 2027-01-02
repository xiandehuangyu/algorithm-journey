// 字符串的全部子序列，去掉重复的
// 对应原库：class038/Code01_Subsequences.java
// 测试链接：https://www.nowcoder.com/practice/92e6247998294f2c933906fdedbc6e6a
//
// 输入：一个字符串
// 输出：第一行是子序列的个数，接下来每行一个，按字典序排。空的子序列输出 (空)
// 样例输入：
// aab
// 样例输出：
// 6
// (空)
// a
// aa
// aab
// ab
// b

#include <bits/stdc++.h>
using namespace std;

// 写法 1：共用一个 path，用完恢复现场
// ===== 提交区1开始 =====
string s, path;
set<string> st;  // 题目要求去重

// 来到 i 位置，前面选了哪些，都在 path 里
void f(int i) {
    if (i == (int)s.size()) {
        st.insert(path);
        return;
    }
    path.push_back(s[i]);  // 要当前字符
    f(i + 1);
    path.pop_back();  // 恢复现场：刚才放进去的拿出来，否则"不要"的那条路上也会带着它
    f(i + 1);         // 不要当前字符
}

vector<string> generatePermutation(string str) {
    s = str, path = "", st.clear();
    f(0);
    return vector<string>(st.begin(), st.end());
}
// ===== 提交区1结束 =====

// 写法 2：path 用数组加长度。长度 size 是参数，每层递归有自己的一份，不需要恢复：
// 回来之后 size 还是原来的，后面的内容会被直接覆盖
char arr[20];
void f2(int i, int size, set<string>& res) {
    if (i == (int)s.size()) {
        res.insert(string(arr, size));
        return;
    }
    arr[size] = s[i];
    f2(i + 1, size + 1, res);
    f2(i + 1, size, res);
}

// 写法 3：不用递归，用二进制枚举，竞赛里最常用。
// n 个字符，每个要或者不要，正好对应 n 位二进制的 1 和 0，所以从 0 枚举到 2^n - 1，就是全部的选法
set<string> f3() {
    set<string> res;
    int n = s.size();
    for (int mask = 0; mask < (1 << n); mask++) {
        string cur;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) cur += s[i];
        }
        res.insert(cur);
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string str;
    cin >> str;
    vector<string> ans = generatePermutation(str);
    cout << ans.size() << "\n";
    for (auto& x : ans) cout << (x.empty() ? "(空)" : x) << "\n";
    set<string> r2;
    f2(0, 0, r2);
    if (r2 != st || f3() != st) cout << "三种写法结果不同，出错了\n";
    return 0;
}
