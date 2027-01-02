// 一棵树有 n 个点，编号 0 到 n - 1，根是 0。parent[i] 是 i 的父亲，parent[0] 是 -1。写一个类：
//   TreeAncestor(n, parent)   先准备好
//   getKthAncestor(node, k)   从 node 往上走 k 步，到的是谁？走出了这棵树，就返回 -1
// 对应原库：class118/Code01_KthAncestor.java
// 测试链接：https://leetcode.cn/problems/kth-ancestor-of-a-tree-node/
//
// 输入：第一行 n、m；第二行是 parent；下面 m 行，每行 node k
// 输出：m 行
// 样例输入：
// 9 4
// -1 0 0 1 1 2 3 3 6
// 8 3
// 8 4
// 8 5
// 4 1
// 样例输出：
// 1
// 0
// -1
// 1

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
class TreeAncestor {
    static const int H = 16;   // k 最大 5 万，比 2 的 16 次方小，一共 16 种就够了
    vector<array<int, H>> to;  // to[u][p]：从 u 往上跳 2 的 p 次方步，到谁

public:
    // 编号都加 1，空出来的 0 号，表示"树的外面"。to[0] 里全是 0：到了外面，再怎么跳，还是在外面
    TreeAncestor(int n, vector<int>& parent) : to(n + 1) {
        for (int i = 0; i < n; i++) to[i + 1][0] = parent[i] + 1;
        // 跳 8 步，就是先跳 4 步，再跳 4 步
        for (int p = 1; p < H; p++)
            for (int u = 1; u <= n; u++) to[u][p] = to[to[u][p - 1]][p - 1];
    }

    int getKthAncestor(int node, int k) {
        int u = node + 1;
        // 看 k 的二进制，哪一位是 1，就跳哪一种
        for (int p = 0; p < H; p++)
            if (k >> p & 1) u = to[u][p];
        return u - 1;  // 编号减回去。在树的外面是 0，减 1 正好是 -1
    }
};
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<int> parent(n);
    for (int& x : parent) cin >> x;
    TreeAncestor t(n, parent);
    while (m--) {
        int node, k;
        cin >> node >> k;
        cout << t.getKthAncestor(node, k) << "\n";
    }
    return 0;
}
