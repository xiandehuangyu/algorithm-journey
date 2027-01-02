// 一棵二叉树，在所有本身是搜索二叉树的子树里，节点值的和最大是多少。都是负数就选空的，是 0
// 对应原库：class078/Code02_MaximumSumBst.java
// 测试链接：https://leetcode.cn/problems/maximum-sum-bst-in-binary-tree/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：最大的和
// 样例输入：
// 4 3 null 1 2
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
struct Info {
    bool bst;       // 整棵是不是搜索二叉树
    int low, high;  // 最小值、最大值
    int sum;        // 整棵的和
};

Info f(TreeNode* u, int& ans) {
    if (!u) return {true, INT_MAX, INT_MIN, 0};
    Info a = f(u->left, ans), b = f(u->right, ans);
    Info c;
    c.low = min({u->val, a.low, b.low});
    c.high = max({u->val, a.high, b.high});
    c.sum = a.sum + b.sum + u->val;
    c.bst = a.bst && b.bst && a.high < u->val && u->val < b.low;
    if (c.bst) ans = max(ans, c.sum);  // 答案不用往上交，直接记在外面的变量里
    return c;
}

int maxSumBST(TreeNode* root) {
    int ans = 0;
    f(root, ans);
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
    cout << maxSumBST(readTree()) << "\n";
    return 0;
}
