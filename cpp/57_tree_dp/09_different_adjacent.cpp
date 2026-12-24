// 一棵树，每个节点有一个字母。找一条最长的路，相邻的两个节点字母都不一样，有几个节点
// 对应原库：class079/Code02_LongestPathWithDifferentAdjacent.java
// 测试链接：https://leetcode.cn/problems/longest-path-with-different-adjacent-characters/
//
// 输入：第一行 n 和 n 个字母连成的字符串，第二行 n 个数，是每个节点的父亲，头节点 0 的父亲是 -1
// 输出：最长的有几个节点
// 样例输入：
// 6 abacbe
// -1 0 0 1 1 2
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
// 返回从 u 往下走，相邻都不一样，最多几个节点（包括 u）
int f(int u, vector<vector<int>>& son, string& s, int& ans) {
    int best = 0, second = 0;  // 能接在 u 下面的，最长的和第二长的
    for (int v : son[u]) {
        int x = f(v, son, s, ans);  // 就算接不上，也要进去算，里面可能有答案
        if (s[v] == s[u]) continue;
        if (x > best) second = best, best = x;
        else second = max(second, x);
    }
    ans = max(ans, best + second + 1);  // 在 u 这里拐弯
    return best + 1;
}

int longestPath(vector<int>& parent, string s) {
    int n = parent.size(), ans = 0;
    vector<vector<int>> son(n);
    for (int i = 1; i < n; i++) son[parent[i]].push_back(i);
    f(0, son, s, ans);
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    string s;
    cin >> n >> s;
    vector<int> parent(n);
    for (int& x : parent) cin >> x;
    cout << longestPath(parent, s) << "\n";
    return 0;
}
