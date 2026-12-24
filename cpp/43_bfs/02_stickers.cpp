// 每张贴纸上有一个单词，可以剪下其中的字母来用，每种贴纸有无数张。拼出 target 最少要几张，拼不出来返回 -1
// 对应原库：class062/Code02_StickersToSpellWord.java
// 测试链接：https://leetcode.cn/problems/stickers-to-spell-word/
//
// 输入：第一行 n；接下来 n 行，每行一个单词；最后一行是 target（1 <= n <= 50，单词最长 10，target 最长 15）
// 输出：最少的张数
// 样例输入：
// 3
// with
// example
// science
// thehat
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 还缺 t 里的字母，用掉一张贴纸 s，还剩下哪些。两个都已经排好序，从前往后对一遍就行
string cut(const string& t, const string& s) {
    string rest;
    size_t j = 0;
    for (char c : t) {
        while (j < s.size() && s[j] < c) j++;  // 贴纸上比 c 小的，后面也用不上了
        if (j < s.size() && s[j] == c) j++;
        else rest += c;
    }
    return rest;
}

int minStickers(vector<string>& stickers, string target) {
    // 先后顺序不重要，只看还缺哪些字母，所以全部排序。这样"缺 ab"和"缺 ba"就是同一个状态
    for (auto& s : stickers) sort(s.begin(), s.end());
    sort(target.begin(), target.end());
    unordered_map<string, int> dist;  // 状态是字符串，不能当数组下标，用哈希表记录距离
    queue<string> q;
    dist[target] = 0;
    q.push(target);
    while (!q.empty()) {
        string t = q.front();
        q.pop();
        if (t.empty()) return dist[t];
        for (auto& s : stickers) {
            // 剪枝：第一个字母早晚要有一张贴纸来补，用贴纸的先后没有影响，那就规定现在补它
            if (s.find(t[0]) == string::npos) continue;
            string rest = cut(t, s);
            if (dist.count(rest)) continue;
            dist[rest] = dist[t] + 1;
            q.push(rest);
        }
    }
    return -1;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<string> a(n);
    for (string& s : a) cin >> s;
    string t;
    cin >> t;
    cout << minStickers(a, t) << "\n";
    return 0;
}
