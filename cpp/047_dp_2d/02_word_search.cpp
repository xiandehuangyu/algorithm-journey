// n * m 的格子，每格有一个字母。从任意一格出发，每次走到上下左右相邻的格子，同一格不能走两次，能不能走出单词 word
// 这道题不能改成动态规划，放在这里是为了对比
// 对应原库：class067/Code02_WordSearch.java
// 测试链接：https://leetcode.cn/problems/word-search/
//
// 输入：第一行 n m word；接下来 n 行，每行一个长度是 m 的字符串（1 <= n, m <= 6，word 长度 1 到 15，只有大小写字母）
// 输出：能走出来输出 true，否则输出 false
// 样例输入：
// 3 4 ABCCED
// ABCE
// SFCS
// ADEE
// 样例输出：
// true

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 现在在 (i, j)，要和 word[k] 对上，能不能把 word 从第 k 个开始的部分走完。
// 答案不只由 i、j、k 决定，还要看哪些格子走过了，这个信息在 b 里面。所以不能只用 (i, j, k) 来记答案
bool f(vector<vector<char>>& b, string& word, int i, int j, int k) {
    if (k == (int)word.size()) return true;
    if (i < 0 || i == (int)b.size() || j < 0 || j == (int)b[0].size() || b[i][j] != word[k]) return false;
    b[i][j] = '#';  // 走过的格子改成 #，和任何字母都不一样，就不会再走进来了，不用另外开数组
    bool ans = f(b, word, i - 1, j, k + 1) || f(b, word, i + 1, j, k + 1) || f(b, word, i, j - 1, k + 1) ||
               f(b, word, i, j + 1, k + 1);
    b[i][j] = word[k];  // 恢复现场。原来的字母一定就是 word[k]，不用另外存
    return ans;
}

bool exist(vector<vector<char>>& board, string word) {
    for (int i = 0; i < (int)board.size(); i++)
        for (int j = 0; j < (int)board[0].size(); j++)
            if (f(board, word, i, j, 0)) return true;
    return false;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    string word;
    cin >> n >> m >> word;
    vector<vector<char>> b(n, vector<char>(m));
    for (auto& row : b)
        for (char& c : row) cin >> c;
    cout << (exist(b, word) ? "true" : "false") << "\n";
    return 0;
}
