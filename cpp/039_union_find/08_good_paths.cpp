// 一棵树有 n 个节点，每个节点有一个值。好路径：两头的值相等，而且路上所有的值都不超过它。
// 一共有几条好路径（正着走、反着走算同一条，单独一个节点也算一条）
// 对应原库：class057/Code03_NumberOfGoodPaths.java
// 测试链接：https://leetcode.cn/problems/number-of-good-paths/
//
// 输入：第一行 n；第二行 n 个整数，每个节点的值；接下来 n - 1 行，每行一条边（1 <= n <= 3e4，0 <= 值 <= 1e5，节点从 0 开始）
// 输出：好路径的条数
// 样例输入：
// 5
// 1 3 2 1 3
// 0 1
// 0 2
// 2 3
// 2 4
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int fa[30005];   // 规定：代表元素必须是集合里值最大的节点
int cnt[30005];  // 集合的标签：等于最大值的节点有几个
int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

int numberOfGoodPaths(vector<int>& vals, vector<vector<int>>& edges) {
    int n = vals.size(), ans = n;  // 每个节点自己，都是一条
    for (int i = 0; i < n; i++) fa[i] = i, cnt[i] = 1;
    // 边的大小，看两头较大的那个值。从小到大加进来，这样两个集合连起来的时候，
    // 里面所有的值都不超过这条边，最大值相等的两个节点之间，路上就一定没有更大的
    auto w = [&](const vector<int>& e) { return max(vals[e[0]], vals[e[1]]); };
    sort(edges.begin(), edges.end(), [&](const vector<int>& a, const vector<int>& b) { return w(a) < w(b); });
    for (auto& e : edges) {
        int x = find(e[0]), y = find(e[1]);  // 树里没有环，x 和 y 一定不同
        if (vals[x] < vals[y]) swap(x, y);   // 让 x 是较大的，由它当代表
        if (vals[x] == vals[y]) {
            // 两边的最大值相等：左边任选一个，右边任选一个，都是一条新的好路径
            ans += cnt[x] * cnt[y];  // 总数最多是 n * (n + 1) / 2，大约 4.5e8，int 放得下
            cnt[x] += cnt[y];
        }
        fa[y] = x;  // 不相等时，较小的那些以后不可能再当端点了，cnt[x] 不变
    }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    vector<vector<int>> e(n - 1, vector<int>(2));
    for (auto& v : e) cin >> v[0] >> v[1];
    cout << numberOfGoodPaths(a, e) << "\n";
    return 0;
}
