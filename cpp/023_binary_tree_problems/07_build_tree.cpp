// 根据先序遍历和中序遍历，还原二叉树（没有重复的值）
// 对应原库：class036/Code07_PreorderInorderBuildBinaryTree.java
// 测试链接：https://leetcode.cn/problems/construct-binary-tree-from-preorder-and-inorder-traversal/
//
// 输入：第一行 n，第二行先序遍历，第三行中序遍历
// 输出：还原出来的树，按层写，空位置写 null
// 样例输入：
// 5
// 3 9 20 15 7
// 9 3 15 20 7
// 样例输出：
// 3 9 20 null null 15 7

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
unordered_map<int, int> pos;  // 值 -> 它在中序里的下标。不用每次都在中序里从头找，否则最坏 O(n^2)

// 用 pre[l1..] 和 in[l2..r2] 这一段还原一棵树，返回它的头。
// 先序那一段的右边界不用传：长度和中序那一段一样，而代码里也用不到它
TreeNode* f(vector<int>& pre, int l1, int l2, int r2) {
    if (l2 > r2) return nullptr;
    TreeNode* head = new TreeNode(pre[l1]);  // 先序的第一个，一定是头
    int k = pos[pre[l1]];                    // 头在中序的位置，它左边是左子树，右边是右子树
    int left = k - l2;                       // 左子树的节点个数。有了它，就能在先序里也切开
    // pre : l1 [左子树，left 个] [右子树]
    // in  : [左子树，left 个] k [右子树]
    head->left = f(pre, l1 + 1, l2, k - 1);
    head->right = f(pre, l1 + 1 + left, k + 1, r2);
    return head;
}

TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
    pos.clear();
    int n = inorder.size();
    for (int i = 0; i < n; i++) pos[inorder[i]] = i;
    return f(preorder, 0, 0, n - 1);
}
// ===== 提交区结束 =====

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
    int n;
    cin >> n;
    vector<int> pre(n), in(n);
    for (int& x : pre) cin >> x;
    for (int& x : in) cin >> x;
    printTree(buildTree(pre, in));
    return 0;
}
