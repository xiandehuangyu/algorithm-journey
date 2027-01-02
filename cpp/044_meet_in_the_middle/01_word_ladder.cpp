// 从 beginWord 变到 endWord，每次改一个字母，变出来的每个单词都必须在 wordList 里。
// 最短的变法一共经过几个单词（头尾都算）？变不成返回 0
// 对应原库：class063/Code01_WordLadder.java
// 测试链接：https://leetcode.cn/problems/word-ladder/
//
// 输入：第一行 beginWord endWord n；第二行 n 个单词（长度都相同，最长 10，1 <= n <= 5000，互不相同）
// 输出：经过几个单词
// 样例输入：
// hit cog 6
// hot dot dog lot log cog
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
    unordered_set<string> rest(wordList.begin(), wordList.end());  // 两边都还没有走到过的单词
    if (!rest.count(endWord)) return 0;
    // 从两头同时往中间走。a 和 b 是两边各自最外面的一圈，不用再记谁是起点那边、谁是终点那边，因为路是双向的
    unordered_set<string> a{beginWord}, b{endWord};
    rest.erase(beginWord);
    rest.erase(endWord);
    for (int len = 2; !a.empty(); len++) {  // 头尾直接相连时，就是 2 个单词
        if (a.size() > b.size()) swap(a, b);  // 总是让少的那一边往外走一圈，走出来的单词也会少
        unordered_set<string> nxt;
        for (string w : a)  // 不能写成引用：下面要改 w
            for (char& c : w) {
                char old = c;
                for (c = 'a'; c <= 'z'; c++) {
                    if (b.count(w)) return len;        // 碰到了另一边，两边接上了
                    if (rest.erase(w)) nxt.insert(w);  // erase 返回删掉了几个。删掉了 1 个，说明是第一次走到
                }
                c = old;
            }
        a = move(nxt);
    }
    return 0;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string a, b;
    int n;
    cin >> a >> b >> n;
    vector<string> w(n);
    for (string& s : w) cin >> s;
    cout << ladderLength(a, b, w) << "\n";
    return 0;
}
