// 普通二叉树上，两个节点的最近公共祖先
// 对应原库：class037/Code01_LowestCommonAncestor.java
// 测试链接：https://leetcode.cn/problems/lowest-common-ancestor-of-a-binary-tree/
//
// 输入：第一行按层写出一棵树，空位置写 null，没有重复的值；第二行两个数，p 和 q 的值
// 输出：最近公共祖先的值
// 样例输入：
// 3 5 1 6 2 0 8 null null 7 4
// 6 4
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
// 这个函数的返回值有三种含义，一定要分清楚。在 root 这棵子树里：
// - p、q 都没有，返回空
// - 只有其中一个，返回那一个
// - 两个都有，返回它们的最近公共祖先
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    // 遇到 p 或 q 就直接返回，不用再往下找：
    // 如果另一个在它下面，那么它自己就是答案；如果不在它下面，上层会从别处找到另一个
    if (!root || root == p || root == q) return root;
    TreeNode* l = lowestCommonAncestor(root->left, p, q);
    TreeNode* r = lowestCommonAncestor(root->right, p, q);
    if (l && r) return root;  // 左边找到一个，右边找到一个，它们在 root 这里汇合
    return l ? l : r;         // 只有一边找到了，把结果往上传；都没找到，传的就是空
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

TreeNode* findNode(TreeNode* u, int v) {
    if (!u || u->val == v) return u;
    TreeNode* l = findNode(u->left, v);
    return l ? l : findNode(u->right, v);
}

int main() {
    TreeNode* root = readTree();
    int p, q;
    cin >> p >> q;
    cout << lowestCommonAncestor(root, findNode(root, p), findNode(root, q))->val << "\n";
    return 0;
}
