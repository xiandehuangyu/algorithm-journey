// 无向图有 n 个点。每个询问 [p, q, limit]：能不能从 p 走到 q，而且经过的每条边都严格小于 limit
// 对应原库：class061/Code04_CheckingExistenceOfEdgeLengthLimit.java
// 测试链接：https://leetcode.cn/problems/checking-existence-of-edge-length-limited-paths/
//
// 输入：第一行 n m k；接下来 m 行，每行 u v 长度；接下来 k 行，每行 p q limit
//       点从 0 开始编号，2 <= n <= 100000，1 <= m, k <= 100000，可能有重复的边
// 输出：k 行，每行 true 或者 false
// 样例输入：
// 3 4 2
// 0 1 2
// 1 2 4
// 2 0 8
// 1 0 16
// 0 1 2
// 0 2 5
// 样例输出：
// false
// true

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int fa[100005];
int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

vector<bool> distanceLimitedPathsExist(int n, vector<vector<int>>& edgeList, vector<vector<int>>& queries) {
    int m = edgeList.size(), k = queries.size();
    for (int i = 0; i < n; i++) fa[i] = i;
    sort(edgeList.begin(), edgeList.end(), [](const vector<int>& a, const vector<int>& b) { return a[2] < b[2]; });
    // 询问也从小到大处理，这样能用的边只会越来越多，不用每个询问都重新来一遍。
    // 答案要按原来的顺序放，所以不直接给 queries 排序，而是给编号排序
    vector<int> id(k);
    iota(id.begin(), id.end(), 0);  // 0、1、2……
    sort(id.begin(), id.end(), [&](int a, int b) { return queries[a][2] < queries[b][2]; });
    vector<bool> ans(k);
    int j = 0;  // 前 j 条边已经加进来了
    for (int i : id) {
        for (; j < m && edgeList[j][2] < queries[i][2]; j++)
            fa[find(edgeList[j][0])] = find(edgeList[j][1]);
        ans[i] = find(queries[i][0]) == find(queries[i][1]);
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<int>> e(m, vector<int>(3)), q(k, vector<int>(3));
    for (auto& v : e) cin >> v[0] >> v[1] >> v[2];
    for (auto& v : q) cin >> v[0] >> v[1] >> v[2];
    for (bool x : distanceLimitedPathsExist(n, e, q)) cout << (x ? "true" : "false") << "\n";
    return 0;
}
