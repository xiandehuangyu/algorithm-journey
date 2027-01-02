// 二叉树里，任意两个节点之间最长的路，有几条边。不一定经过头节点
// 对应原库：class078/Code03_DiameterOfBinaryTree.java
// 测试链接：https://leetcode.cn/problems/diameter-of-binary-tree/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：最长的有几条边
// 样例输入：
// 1 2 3 4 5
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
// 返回高度（有几层），顺便更新答案
int height(TreeNode* u, int& ans) {
    if (!u) return 0;
    int a = height(u->left, ans), b = height(u->right, ans);
    ans = max(ans, a + b);  // 在 u 这里拐弯的路：左边往下 a 条边，右边往下 b 条边
    return max(a, b) + 1;
}

int diameterOfBinaryTree(TreeNode* root) {
    int ans = 0;
    height(root, ans);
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
    cout << diameterOfBinaryTree(readTree()) << "\n";
    return 0;
}
