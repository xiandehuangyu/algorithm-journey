// 求完全二叉树的节点个数，要求比 O(n) 更快。这里是 O((log n)^2)
// 对应原库：class036/Code09_CountCompleteTreeNodes.java
// 测试链接：https://leetcode.cn/problems/count-complete-tree-nodes/
//
// 输入：一行，按层写出一棵完全二叉树
// 输出：节点个数
// 样例输入：
// 1 2 3 4 5 6
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
// 从 u 开始一直往左走，能走到第几层。u 在第 level 层
int mostLeft(TreeNode* u, int level) {
    while (u) u = u->left, level++;
    return level - 1;
}

// u 在第 level 层，整棵树一共 h 层，返回以 u 为头的子树有多少个节点
int f(TreeNode* u, int level, int h) {
    if (level == h) return 1;  // 已经在最后一层，只有自己
    // 高度为 k 的满二叉树有 2^k - 1 个节点，再加上头节点自己，正好是 2^k，所以下面不用减 1
    if (mostLeft(u->right, level + 1) == h) {
        // 右子树能到最后一层，说明左子树的最后一层已经填满了，左子树是满的，高度 h - level。
        // 直接算出左子树的个数，只需要继续数右子树
        return (1 << (h - level)) + f(u->right, level + 1, h);
    }
    // 右子树到不了最后一层，说明它少一层，而且是满的，高度 h - level - 1，只需要继续数左子树
    return (1 << (h - level - 1)) + f(u->left, level + 1, h);
}

int countNodes(TreeNode* root) {
    return root ? f(root, 1, mostLeft(root, 1)) : 0;
}
// ===== 提交区结束 =====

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
    cout << countNodes(readTree()) << "\n";
    return 0;
}
