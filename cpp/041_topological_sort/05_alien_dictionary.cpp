// 火星文也用 26 个小写字母，但是字母的先后顺序不一样。给出一些单词，已经按火星文的字典序排好了，
// 求字母的一种顺序（只包括出现过的字母）。如果不可能是排好的，返回空字符串
// 对应原库：class059/Code04_AlienDictionary.java
// 测试链接：https://leetcode.cn/problems/Jf1JuT/ （LCR 114，和会员题 269 一样）
//
// 输入：第一行 n；接下来 n 行，每行一个单词（1 <= n <= 100，单词长度最多 100）
// 输出：一种顺序；不可能就输出空行。有多种时，输出任意一种都算对
// 样例输入：
// 5
// wrt
// wrf
// er
// ett
// rftt
// 样例输出：
// wertf

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
string alienOrder(vector<string>& words) {
    vector<int> g[26];
    int in[26];
    fill(in, in + 26, -1);  // -1 表示这个字母没有出现过
    int kinds = 0;
    for (auto& w : words)
        for (char c : w)
            if (in[c - 'a'] == -1) in[c - 'a'] = 0, kinds++;
    for (int i = 0; i + 1 < (int)words.size(); i++) {
        string &a = words[i], &b = words[i + 1];
        size_t k = 0;
        while (k < a.size() && k < b.size() && a[k] == b[k]) k++;
        if (k < a.size() && k < b.size()) {
            // 第一个不同的位置，决定了谁排在前面。再往后的字母，说明不了任何问题，不能用
            g[a[k] - 'a'].push_back(b[k] - 'a');
            in[b[k] - 'a']++;
        } else if (a.size() > b.size()) {
            return "";  // b 是 a 的开头一部分，短的应该在前面，现在却是长的在前面
        }
    }
    string q;  // 和课程表一样，既是队列，也是答案
    for (int c = 0; c < 26; c++)
        if (in[c] == 0) q += char('a' + c);
    for (int i = 0; i < (int)q.size(); i++)
        for (int y : g[q[i] - 'a'])
            if (--in[y] == 0) q += char('a' + y);
    return (int)q.size() == kinds ? q : "";
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<string> a(n);
    for (string& s : a) cin >> s;
    cout << alienOrder(a) << "\n";
    return 0;
}
