// 有 n 门课，编号 0 到 n - 1。[a, b] 表示学 a 之前必须先学 b。给出一种学完所有课的顺序，做不到就返回空数组
// 对应原库：class059/Code02_TopoSortDynamicLeetcode.java
// 测试链接：https://leetcode.cn/problems/course-schedule-ii/
//
// 输入：第一行 n m；接下来 m 行，每行 a b（1 <= n <= 2000，没有重复的行）
// 输出：一种顺序；做不到就输出空行。有多种时，输出任意一种都算对
// 样例输入：
// 4 4
// 1 0
// 2 0
// 3 1
// 3 2
// 样例输出：
// 0 1 2 3

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
    int n = numCourses;
    vector<vector<int>> g(n);
    vector<int> in(n), q;  // in[x]：x 的入度，也就是 x 还有几门先修课没有学
    for (auto& p : prerequisites) {
        g[p[1]].push_back(p[0]);  // 先学 p[1]，再学 p[0]，所以箭头是 p[1] 指向 p[0]，不要反了
        in[p[0]]++;
    }
    for (int x = 0; x < n; x++)
        if (in[x] == 0) q.push_back(x);
    // q 既是队列，也是答案：进队的顺序，就是一种正确的顺序。
    // 循环里会往 q 里加东西，所以用下标，不能用 for (int x : q)
    for (int i = 0; i < (int)q.size(); i++)
        for (int y : g[q[i]])
            if (--in[y] == 0) q.push_back(y);  // 减到 0 的那一刻才进队，每个点最多进一次
    if ((int)q.size() < n) q.clear();  // 有环，环上的课互相等，入度永远减不到 0
    return q;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> a(m, vector<int>(2));
    for (auto& v : a) cin >> v[0] >> v[1];
    vector<int> ans = findOrder(n, a);
    for (int i = 0; i < (int)ans.size(); i++) cout << (i ? " " : "") << ans[i];
    cout << "\n";
    return 0;
}
