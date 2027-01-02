// 有 n 个人，[a, b] 表示 a 比 b 有钱。quiet[x] 越小，x 越安静。对每个人 x，
// 在能确定钱不比 x 少的人里（包括 x 自己），最安静的是谁
// 对应原库：class060/Code02_LoudAndRich.java
// 测试链接：https://leetcode.cn/problems/loud-and-rich/
//
// 输入：第一行 n m；第二行是 quiet 数组（0 到 n - 1，互不相同）；接下来 m 行，每行 a b（1 <= n <= 500，没有矛盾）
// 输出：n 个数，依次是每个人的答案
// 样例输入：
// 8 7
// 3 2 5 4 6 1 7 0
// 1 0
// 2 1
// 3 1
// 3 7
// 4 3
// 5 3
// 6 3
// 样例输出：
// 5 5 2 5 4 5 6 7

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> loudAndRich(vector<vector<int>>& richer, vector<int>& quiet) {
    int n = quiet.size();
    vector<vector<int>> g(n);
    vector<int> in(n), q, ans(n);
    for (auto& e : richer) g[e[0]].push_back(e[1]), in[e[1]]++;  // 有钱的指向没钱的，消息从有钱的往下传
    for (int x = 0; x < n; x++) {
        ans[x] = x;  // 一开始只知道自己
        if (in[x] == 0) q.push_back(x);
    }
    for (int i = 0; i < (int)q.size(); i++) {
        int x = q[i];
        for (int y : g[x]) {
            // 比 x 有钱的，也比 y 有钱。这些人里最安静的是 ans[x]，只要传这一个，不用把所有人都传过去
            if (quiet[ans[x]] < quiet[ans[y]]) ans[y] = ans[x];
            if (--in[y] == 0) q.push_back(y);
        }
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> quiet(n);
    for (int& x : quiet) cin >> x;
    vector<vector<int>> a(m, vector<int>(2));
    for (auto& v : a) cin >> v[0] >> v[1];
    vector<int> ans = loudAndRich(a, quiet);
    for (int i = 0; i < n; i++) cout << ans[i] << " \n"[i + 1 == n];
    return 0;
}
