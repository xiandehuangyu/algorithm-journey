// 一棵二叉树，里面最大的、本身是搜索二叉树的子树，有几个节点（子树要包含下面的全部节点）
// 对应原库：class078/Code01_LargestBstSubtree.java、class078/Code01_LargestBstSubtreeNowcoder.java
// 测试链接：https://www.nowcoder.com/practice/380d49d7f99242709ab4b91c36bf2acc （整个文件直接提交）
//          https://leetcode.cn/problems/largest-bst-subtree/ （会员题，提交区可以直接用）
//
// 输入：第一行 n 和头节点的编号，接下来 n 行，每行三个编号：一个节点、它的左孩子、右孩子，没有就是 0。节点的值就是编号
// 输出：最大的有几个节点
// 样例输入：
// 3 2
// 2 1 3
// 1 0 0
// 3 0 0
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
struct Info {
    bool bst;             // 整棵是不是搜索二叉树
    long long low, high;  // 最小值、最大值
    int size;             // 里面最大的搜索二叉树，有几个节点
};

Info f(TreeNode* u) {
    // 空树：最小值设成最大，最大值设成最小，这样和谁比都不会影响
    if (!u) return {true, LLONG_MAX, LLONG_MIN, 0};
    Info a = f(u->left), b = f(u->right);
    Info c;
    c.low = min({(long long)u->val, a.low, b.low});
    c.high = max({(long long)u->val, a.high, b.high});
    c.bst = a.bst && b.bst && a.high < u->val && u->val < b.low;  // 左边最大的 < 自己 < 右边最小的
    c.size = c.bst ? a.size + b.size + 1 : max(a.size, b.size);
    return c;
}

int largestBSTSubtree(TreeNode* root) { return f(root).size; }
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, root;
    cin >> n >> root;
    vector<TreeNode> nodes(n + 1);
    for (int i = 1; i <= n; i++) nodes[i].val = i;
    for (int i = 0; i < n; i++) {
        int u, l, r;
        cin >> u >> l >> r;
        if (l) nodes[u].left = &nodes[l];
        if (r) nodes[u].right = &nodes[r];
    }
    cout << largestBSTSubtree(&nodes[root]) << "\n";
    return 0;
}
