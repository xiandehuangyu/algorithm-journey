// 有 n 个数对，每个是 [a, b]，a 和 b 不一样，也没有两个一模一样的。
// 把它们排成一排，前一个的 b，要等于后一个的 a。一定排得成，有好几种排法的，哪一种都行
// 对应原库：class188/Code03_Arrangement1.java、class188/Code03_Arrangement2.java
// 测试链接：https://leetcode.cn/problems/valid-arrangement-of-pairs/
//
// 输入：第一行 n（最大 10 万）；后面 n 行，每行 a b（0 到 10^9）
// 输出：n 行，排好以后的样子
// 样例输入：
// 4
// 5 1
// 4 5
// 11 9
// 9 4
// 样例输出：
// 11 9
// 9 4
// 4 5
// 5 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
    unordered_map<int, vector<int>> g;  // 数字最大 10^9，不能当下标，放进哈希表
    unordered_map<int, int> d;          // 出去几条，减去进来几条
    for (auto& p : pairs) g[p[0]].push_back(p[1]), d[p[0]]++, d[p[1]]--;

    int s = pairs[0][0];  // 每个数进出都一样多，走完会绕回来，从哪里开始都行
    for (auto [x, c] : d)
        if (c == 1) s = x;

    vector<int> st = {s}, path;
    while (!st.empty()) {
        int u = st.back();
        auto& to = g[u];
        if (to.empty()) {
            path.push_back(u);
            st.pop_back();
        } else {
            st.push_back(to.back());  // 哪一种都行，就不用排序，从最后面拿，拿走就不会再走一次
            to.pop_back();
        }
    }

    vector<vector<int>> ans;
    for (int i = path.size() - 1; i > 0; i--) ans.push_back({path[i], path[i - 1]});
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> pairs(n, vector<int>(2));
    for (auto& p : pairs) cin >> p[0] >> p[1];
    for (auto& p : validArrangement(pairs)) cout << p[0] << " " << p[1] << "\n";
    return 0;
}
