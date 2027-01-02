// 一棵树，每个节点有一个数。去掉两条边，变成三块，每块求异或和。三个异或和里，最大的减最小的，最小能是多少
// 对应原库：class079/Code04_MinimumScoreAfterRemovals.java
// 测试链接：https://leetcode.cn/problems/minimum-score-after-removals-on-a-tree/
//
// 输入：第一行 n，第二行 n 个数，接下来 n - 1 行，每行一条边
// 输出：最小是多少
// 样例输入：
// 5
// 1 5 5 4 11
// 0 1
// 1 2
// 1 3
// 3 4
// 样例输出：
// 9

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<int> sz, sum;  // 下标是走到的次序：子树有几个节点、子树的异或和
int cnt;

int dfs(int u, int fa, vector<vector<int>>& g, vector<int>& nums) {  // 返回 u 是第几个走到的
    int i = ++cnt;
    sz[i] = 1;
    sum[i] = nums[u];
    for (int v : g[u]) {
        if (v == fa) continue;
        int j = dfs(v, u, g, nums);
        sz[i] += sz[j];
        sum[i] ^= sum[j];
    }
    return i;
}

int minimumScore(vector<int>& nums, vector<vector<int>>& edges) {
    int n = nums.size(), ans = INT_MAX;
    vector<vector<int>> g(n);
    for (auto& e : edges) {
        g[e[0]].push_back(e[1]);
        g[e[1]].push_back(e[0]);
    }
    sz.assign(n + 1, 0);
    sum.assign(n + 1, 0);
    cnt = 0;
    dfs(0, -1, g, nums);
    // 去掉一条边，就是把下面的那棵子树切下来。除了头，每个节点上面都正好有一条边，
    // 所以选两条边，就是选两个次序 a < b
    for (int a = 2; a <= n; a++)
        for (int b = a + 1; b <= n; b++) {
            int x = sum[b], y, z;
            if (b < a + sz[a]) {  // b 在 a 的子树里面
                y = sum[a] ^ sum[b];
                z = sum[1] ^ sum[a];
            } else {  // 两棵子树没有关系
                y = sum[a];
                z = sum[1] ^ sum[a] ^ sum[b];
            }
            ans = min(ans, max({x, y, z}) - min({x, y, z}));
        }
    return ans;
}
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    vector<vector<int>> edges(n - 1, vector<int>(2));
    for (auto& e : edges) cin >> e[0] >> e[1];
    cout << minimumScore(nums, edges) << "\n";
    return 0;
}
