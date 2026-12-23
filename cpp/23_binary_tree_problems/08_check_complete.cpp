// 判断是不是完全二叉树：除了最后一层，每层都是满的；最后一层的节点全都靠左，中间没有空
// 对应原库：class036/Code08_CompletenessOfBinaryTree.java
// 测试链接：https://leetcode.cn/problems/check-completeness-of-a-binary-tree/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：是输出 1，不是输出 0
// 样例输入：
// 1 2 3 4 5 null 7
// 样例输出：
// 0

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
bool isCompleteTree(TreeNode* root) {
    queue<TreeNode*> q;
    if (root) q.push(root);
    // 一层层、从左到右地走，完全二叉树应该是：一开始的节点都有两个孩子，
    // 从某个节点开始孩子不全了，那么它后面的全都必须是叶子
    bool leaf = false;  // 有没有遇到过孩子不全的节点。遇到过，后面就只能是叶子
    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();
        if (!cur->left && cur->right) return false;         // 有右没有左，中间空了一个
        if (leaf && (cur->left || cur->right)) return false;  // 前面已经缺了孩子，后面却又有孩子
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
        if (!cur->left || !cur->right) leaf = true;
    }
    return true;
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
    cout << isCompleteTree(readTree()) << "\n";
    return 0;
}
