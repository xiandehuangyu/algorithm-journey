// Morris 遍历：不用递归，也不用栈，写出一棵二叉树的先序和中序
// 对应原库：class124/Code01_MorrisPreorderInorder.java
// 测试链接：https://leetcode.cn/problems/binary-tree-preorder-traversal/
// 测试链接：https://leetcode.cn/problems/binary-tree-inorder-traversal/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：两行，先序和中序
// 样例输入：
// 1 2 3 4 5 6 7
// 样例输出：
// 1 2 4 5 3 6 7
// 4 2 5 1 6 3 7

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

vector<int> preorderTraversal(TreeNode* root) {
    vector<int> ans;
    TreeNode* cur = root;
    while (cur) {
        if (cur->left) {
            TreeNode* t = rightmost(cur);
            if (!t->right) {              // 还没有线，是第一次到 cur
                ans.push_back(cur->val);  // 先序：第一次到，就写下来
                t->right = cur;           // 拉一根线，走完左边，就能从 t 回到 cur
                cur = cur->left;
                continue;
            }
            t->right = nullptr;  // 有线，是第二次到 cur，左边走完了。拆掉线，树就和原来一样
        } else {
            ans.push_back(cur->val);  // 没有左边的，只会到一次
        }
        cur = cur->right;  // 去右孩子，或者顺着线回到上面
    }
    return ans;
}

vector<int> inorderTraversal(TreeNode* root) {
    vector<int> ans;
    TreeNode* cur = root;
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
        ans.push_back(cur->val);  // 中序：没有左边，或者左边走完了，才写下来
        cur = cur->right;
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

void print(const vector<int>& a) {
    for (int x : a) cout << x << " ";
    cout << "\n";
}

int main() {
    TreeNode* root = readTree();
    print(preorderTraversal(root));
    print(inorderTraversal(root));  // 先序走完，树已经恢复原样，可以接着用
    return 0;
}
