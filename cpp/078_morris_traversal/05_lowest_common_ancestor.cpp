// 两个节点的最近公共祖先，不用递归，也不用栈
// 对应原库：class124/Code05_MorrisLCS.java（原库是另一种写法，要先看一个是不是另一个的祖先，长一些）
// 测试链接：https://leetcode.cn/problems/lowest-common-ancestor-of-a-binary-tree/
//
// 输入：第一行按层写出一棵树，空位置写 null，没有重复的值；第二行两个不一样的数，p 和 q 的值
// 输出：最近公共祖先的值
// 样例输入：
// 3 5 1 6 2 0 8 null null 7 4
// 7 0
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
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    TreeNode *cur = root, *ans = nullptr;
    int level = 0, best = INT_MAX;  // level：上一个到的节点在第几层；best：ans 在第几层
    int seen = 0;                   // 中序里，p 和 q 已经出现了几个
    while (cur) {
        if (cur->left) {
            TreeNode* t = cur->left;
            int len = 1;
            while (t->right && t->right != cur) t = t->right, len++;
            if (!t->right) {
                level++;
                t->right = cur;
                cur = cur->left;
                continue;
            }
            t->right = nullptr;
            level -= len;  // 和题目 4 一样：顺着线从 t 回来，cur 在 t 上面 len 层
        } else {
            level++;
        }
        // 中序轮到 cur 了。p 和 q 中间的这一段（两头也算），最浅的就是答案
        bool hit = cur == p || cur == q;
        if ((seen == 1 || hit) && level < best) best = level, ans = cur;
        seen += hit;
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

// 找值是 v 的节点。树可能很深，所以按层找，不用递归
TreeNode* findNode(TreeNode* root, int v) {
    queue<TreeNode*> q;
    q.push(root);
    while (true) {
        TreeNode* u = q.front();
        q.pop();
        if (u->val == v) return u;
        if (u->left) q.push(u->left);
        if (u->right) q.push(u->right);
    }
}

int main() {
    TreeNode* root = readTree();
    int p, q;
    cin >> p >> q;
    cout << lowestCommonAncestor(root, findNode(root, p), findNode(root, q))->val << "\n";
    return 0;
}
