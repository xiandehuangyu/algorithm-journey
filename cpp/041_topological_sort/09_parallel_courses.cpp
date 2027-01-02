// 有 n 门课，编号 1 到 n，第 i 门要学 time[i - 1] 个月。[a, b] 表示学完 a 才能开始学 b。
// 可以同时学任意多门。学完所有课，最少要几个月
// 对应原库：class060/Code03_ParallelCoursesIII.java
// 测试链接：https://leetcode.cn/problems/parallel-courses-iii/
//
// 输入：第一行 n m；第二行 n 个数，是每门课的时间；接下来 m 行，每行 a b（1 <= n <= 50000，没有环）
// 输出：最少几个月
// 样例输入：
// 5 7
// 1 2 3 4 5
// 1 5
// 2 5
// 3 5
// 3 4
// 4 5
// 1 2
// 2 3
// 样例输出：
// 15

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int minimumTime(int n, vector<vector<int>>& relations, vector<int>& time) {
    vector<vector<int>> g(n + 1);
    vector<int> in(n + 1), q;
    vector<int> start(n + 1);  // start[x]：x 最早什么时候能开始学，也就是最晚学完的那门先修课，学完的时间
    for (auto& e : relations) g[e[0]].push_back(e[1]), in[e[1]]++;
    for (int x = 1; x <= n; x++)
        if (in[x] == 0) q.push_back(x);
    int ans = 0;
    for (int i = 0; i < (int)q.size(); i++) {
        int x = q[i], finish = start[x] + time[x - 1];  // 课从 1 开始编号，time 从 0 开始
        ans = max(ans, finish);
        for (int y : g[x]) {
            start[y] = max(start[y], finish);  // 先修课要全部学完，所以取最大值，不是相加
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
    vector<int> t(n);
    for (int& x : t) cin >> x;
    vector<vector<int>> a(m, vector<int>(2));
    for (auto& v : a) cin >> v[0] >> v[1];
    cout << minimumTime(n, a, t) << "\n";
    return 0;
}
