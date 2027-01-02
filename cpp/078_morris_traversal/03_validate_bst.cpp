// 判断是不是搜索二叉树，不用递归，也不用栈
// 对应原库：class124/Code03_MorrisCheckBST.java
// 测试链接：https://leetcode.cn/problems/validate-binary-search-tree/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：是输出 1，不是输出 0
// 样例输入：
// 5 3 8 1 2 7 9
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
// cur 的左子树里，最右边的节点。它的右边要么是空的，要么是一根连回 cur 的线
TreeNode* rightmost(TreeNode* cur) {
    TreeNode* t = cur->left;
    while (t->right && t->right != cur) t = t->right;  // 碰到连回 cur 的线，就要停
    return t;
}

bool isValidBST(TreeNode* root) {
    bool ok = true;
    TreeNode *cur = root, *pre = nullptr;  // pre：中序里的上一个
    while (cur) {
        if (cur->left) {
            TreeNode* t = rightmost(cur);
            if (!t->right) {
                t->right = cur;
                cur = cur->left;
                continue;
            }
            t->right = nullptr;
        }
        // 中序轮到 cur 了。不能在这里直接 return：还有线没有拆掉
        if (pre && pre->val >= cur->val) ok = false;
        pre = cur;
        cur = cur->right;
    }
    return ok;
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
    cout << isValidBST(readTree()) << "\n";
    return 0;
}
