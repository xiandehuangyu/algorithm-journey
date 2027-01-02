// 给一个字母网格和很多个单词，返回能在网格里走出来的单词。每次走到上下左右相邻的格子，同一个格子在一个单词里只能用一次
// 对应原库：class045/Code03_WordSearchII.java
// 测试链接：https://leetcode.cn/problems/word-search-ii/
//
// 输入：第一行 n m；接下来 n 行，每行 m 个小写字母（中间没有空格）；然后是单词个数 k；接下来 k 行，每行一个单词（互不相同）
//       1 <= n, m <= 12，1 <= k <= 3e4，单词长度 1 ~ 10
// 输出：第一行是找到了几个；接下来按字典序，每行一个
// 样例输入：
// 4 4
// oaan
// etae
// ihkr
// iflv
// 4
// oath
// pea
// eat
// rain
// 样例输出：
// 2
// eat
// oath

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 总字符数最多 3e4 * 10 = 30 万。原库开的是 10001，对现在的测试数据够用，但是按数据范围算是不够的
// 加 static inline，是为了能整段粘贴进 class Solution：普通的成员数组这么大，对象放在栈上会爆栈；
// static 的数组不属于某个对象，放在全局的空间里
static const int N = 300005;
static inline int tr[N][26], pass_[N], word_[N];  // word_[u]：在 u 结束的是第几个单词，-1 表示没有
int cnt;
vector<string> res;

int newNode() {
    cnt++;
    memset(tr[cnt], 0, sizeof(tr[cnt]));
    pass_[cnt] = 0;
    word_[cnt] = -1;
    return cnt;
}

// 从 (i, j) 出发，前缀树上已经走到了 u（还没有走 (i, j) 这个字符）。返回这次一共收集到了几个单词
int dfs(vector<vector<char>>& g, vector<string>& words, int i, int j, int u) {
    if (i < 0 || i == (int)g.size() || j < 0 || j == (int)g[0].size() || g[i][j] == 0) return 0;
    char c = g[i][j];
    u = tr[u][c - 'a'];
    // 剪枝 1：没有单词是这样开头的。剪枝 2：有，但是都已经找到了，不用再来。
    // 没有路时 u 是 0，pass_[0] 也是 0，所以一句话判断了两件事
    if (pass_[u] == 0) return 0;
    int got = 0;
    if (word_[u] != -1) {
        res.push_back(words[word_[u]]);
        word_[u] = -1;  // 同一个单词可能有很多种走法，只收集一次
        got++;
    }
    g[i][j] = 0;  // 标记成走过了，这条路上不能再来
    got += dfs(g, words, i - 1, j, u);
    got += dfs(g, words, i + 1, j, u);
    got += dfs(g, words, i, j - 1, u);
    got += dfs(g, words, i, j + 1, u);
    g[i][j] = c;  // 恢复现场
    pass_[u] -= got;  // 找到的单词，相当于从前缀树里删掉了
    return got;
}

vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
    cnt = 0;
    newNode();
    res.clear();
    for (int k = 0; k < (int)words.size(); k++) {
        int u = 1;
        pass_[u]++;
        for (char ch : words[k]) {
            int& to = tr[u][ch - 'a'];
            if (!to) to = newNode();
            u = to;
            pass_[u]++;
        }
        word_[u] = k;
    }
    for (int i = 0; i < (int)board.size(); i++)
        for (int j = 0; j < (int)board[0].size(); j++) dfs(board, words, i, j, 1);
    return res;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m;
    vector<vector<char>> g(n, vector<char>(m));
    for (auto& row : g)
        for (char& c : row) cin >> c;
    cin >> k;
    vector<string> words(k);
    for (auto& w : words) cin >> w;
    auto ans = findWords(g, words);
    sort(ans.begin(), ans.end());
    cout << ans.size() << "\n";
    for (auto& w : ans) cout << w << "\n";
    return 0;
}
