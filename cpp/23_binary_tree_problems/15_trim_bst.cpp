// 修剪搜索二叉树：只留下值在 [low, high] 里的节点，剩下的节点相对位置不变
// 对应原库：class037/Code06_TrimBinarySearchTree.java
// 测试链接：https://leetcode.cn/problems/trim-a-binary-search-tree/
//
// 输入：第一行按层写出一棵搜索二叉树，空位置写 null；第二行 low high
// 输出：修剪之后的树，格式相同
// 样例输入：
// 3 0 4 null 2 null null 1
// 1 3
// 样例输出：
// 3 2 null 1

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
// 修剪以 root 为头的子树，返回修剪之后的头
TreeNode* trimBST(TreeNode* root, int low, int high) {
    if (!root) return nullptr;
    // root 太小，那么它的左子树更小，全都不要，答案只可能在右子树里
    if (root->val < low) return trimBST(root->right, low, high);
    if (root->val > high) return trimBST(root->left, low, high);
    // root 要留下，左右各自修剪，再接回来。返回值就是新的孩子，所以一定要赋值
    root->left = trimBST(root->left, low, high);
    root->right = trimBST(root->right, low, high);
    return root;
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

// 按同样的格式输出一棵树，末尾多余的 null 不输出
void printTree(TreeNode* root) {
    vector<string> a;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();
        a.push_back(cur ? to_string(cur->val) : "null");
        if (cur) q.push(cur->left), q.push(cur->right);
    }
    while (a.size() > 1 && a.back() == "null") a.pop_back();
    for (auto& s : a) cout << s << " ";
    cout << "\n";
}

int main() {
    TreeNode* root = readTree();
    int low, high;
    cin >> low >> high;
    printTree(trimBST(root, low, high));
    return 0;
}
