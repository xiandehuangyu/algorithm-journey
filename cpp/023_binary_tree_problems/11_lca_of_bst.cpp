// 搜索二叉树上，两个节点的最近公共祖先
// 对应原库：class037/Code02_LowestCommonAncestorBinarySearch.java
// 测试链接：https://leetcode.cn/problems/lowest-common-ancestor-of-a-binary-search-tree/
//
// 输入：第一行按层写出一棵搜索二叉树，空位置写 null；第二行两个数，p 和 q 的值
// 输出：最近公共祖先的值
// 样例输入：
// 6 2 8 0 4 7 9 null null 3 5
// 2 4
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    int mn = min(p->val, q->val), mx = max(p->val, q->val);
    // 搜索二叉树能直接看出 p、q 在哪一边，不需要像普通二叉树那样两边都找
    while (true) {
        if (root->val < mn) root = root->right;      // 两个都比 root 大，都在右边
        else if (root->val > mx) root = root->left;  // 两个都比 root 小，都在左边
        else return root;  // 在中间，说明从这里分开；或者等于其中一个，说明另一个在它下面。都是答案
    }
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
