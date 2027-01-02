// 二叉树的锯齿形层序遍历：第 1 层从左往右，第 2 层从右往左，交替进行
// 对应原库：class036/Code02_ZigzagLevelOrderTraversal.java
// 测试链接：https://leetcode.cn/problems/binary-tree-zigzag-level-order-traversal/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：每一层占一行
// 样例输入：
// 3 9 20 null null 15 7
// 样例输出：
// 3
// 20 9
// 15 7

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
    vector<vector<int>> ans;
    queue<TreeNode*> q;
    if (root) q.push(root);
    bool rev = false;  // 这一层是不是从右往左
    while (!q.empty()) {
        int size = q.size();
        vector<int> level(size);
        for (int i = 0; i < size; i++) {
            TreeNode* cur = q.front();
            q.pop();
            // 走的顺序永远是从左往右，只改变"写到哪个格子"。
            // 如果去改进队的顺序，下一层的顺序也会跟着乱，很容易写错
            level[rev ? size - 1 - i : i] = cur->val;
            if (cur->left) q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
        ans.push_back(level);
        rev = !rev;
    }
    return ans;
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
    for (auto& level : zigzagLevelOrder(readTree())) {
        for (int x : level) cout << x << " ";
        cout << "\n";
    }
    return 0;
}
