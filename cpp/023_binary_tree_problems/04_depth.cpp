// 二叉树的最大深度、最小深度
// 对应原库：class036/Code04_DepthOfBinaryTree.java
// 测试链接：https://leetcode.cn/problems/maximum-depth-of-binary-tree/
//           https://leetcode.cn/problems/minimum-depth-of-binary-tree/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：一行两个数，最大深度、最小深度
// 样例输入：
// 2 null 3 null 4
// 样例输出：
// 3 3

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区1开始 =====
int maxDepth(TreeNode* root) {
    return root ? max(maxDepth(root->left), maxDepth(root->right)) + 1 : 0;
}
// ===== 提交区1结束 =====

// 最小深度：根到最近的叶子，经过多少个节点。叶子是左右孩子都没有的节点
// ===== 提交区2开始 =====
int minDepth(TreeNode* root) {
    if (!root) return 0;
    // 只有一个孩子时，另一边的 0 不能参与比较：那边是空的，根本没有叶子，不是一条合格的路。
    // 所以不能直接把上面的 max 改成 min
    if (!root->left) return minDepth(root->right) + 1;
    if (!root->right) return minDepth(root->left) + 1;
    return min(minDepth(root->left), minDepth(root->right)) + 1;
    // 叶子节点会进入第一个 if，得到 0 + 1 = 1，也是对的，不需要单独判断
}
// ===== 提交区2结束 =====

// 读入一棵树。格式和力扣例子一样：从上到下、从左到右，空的位置写 null，只是逗号换成了空格
TreeNode* readTree() {
    string line, w;
    getline(cin, line);
    stringstream ss(line);
    if (!(ss >> w) || w == "null") return nullptr;
    TreeNode* root = new TreeNode(stoi(w));
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();
        if (ss >> w && w != "null") q.push(cur->left = new TreeNode(stoi(w)));
        if (ss >> w && w != "null") q.push(cur->right = new TreeNode(stoi(w)));
    }
    return root;
}

int main() {
    TreeNode* root = readTree();
    cout << maxDepth(root) << " " << minDepth(root) << "\n";
    return 0;
}
