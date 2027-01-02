// 从 beginWord 变到 endWord，每次改一个字母，变出来的每个单词都必须在 wordList 里。
// 找出所有最短的变法，每种写出经过的所有单词。变不成就返回空
// 对应原库：class062/Code06_WordLadderII.java
// 测试链接：https://leetcode.cn/problems/word-ladder-ii/
//
// 输入：第一行 beginWord endWord n；第二行 n 个单词（长度都相同，最长 5，1 <= n <= 500，互不相同）
// 输出：第一行是有几种变法；接下来每行一种。这里按字典序排好再输出，提交时任意顺序都可以
// 样例输入：
// hit cog 6
// hot dot dog lot log cog
// 样例输出：
// 2
// hit hot dot dog cog
// hit hot lot log cog

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
unordered_map<string, int> dist;  // 每个单词最少变几次能到 endWord。-1 表示还不知道
vector<vector<string>> ans;
vector<string> path;

// 改 w 的一个字母，能变成的所有在表里的单词。每个位置试 26 个字母，比和表里的单词一个一个比较快
vector<string> around(string w) {
    vector<string> res;
    for (char& c : w) {
        char old = c;
        for (c = 'a'; c <= 'z'; c++)
            if (c != old && dist.count(w)) res.push_back(w);
        c = old;  // c 是引用，w 被改掉了，要恢复，再去改下一个位置
    }
    return res;
}

void dfs(const string& w) {
    path.push_back(w);
    if (dist[w] == 0) ans.push_back(path);
    else
        for (auto& y : around(w))
            if (dist[y] == dist[w] - 1) dfs(y);  // 只走离终点更近一步的，所以每条路都一定能走到终点，不会白走
    path.pop_back();
}

vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
    dist.clear(), ans.clear(), path.clear();
    for (auto& w : wordList) dist[w] = -1;
    if (!dist.count(endWord)) return ans;
    dist[beginWord] = -1;  // 起点可能不在表里，也要加进来
    // 从终点开始量距离，不是从起点。这样后面从起点出发找路时，才知道往哪边走是对的
    queue<string> q;
    dist[endWord] = 0;
    q.push(endWord);
    while (!q.empty()) {
        string w = q.front();
        q.pop();
        for (auto& y : around(w))
            if (dist[y] == -1) dist[y] = dist[w] + 1, q.push(y);
    }
    if (dist[beginWord] != -1) dfs(beginWord);
    return ans;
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
    auto res = findLadders(a, b, w);
    sort(res.begin(), res.end());
    cout << res.size() << "\n";
    for (auto& v : res)
        for (int i = 0; i < (int)v.size(); i++) cout << v[i] << " \n"[i + 1 == (int)v.size()];
    return 0;
}
