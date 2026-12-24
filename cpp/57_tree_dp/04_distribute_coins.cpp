// n 个节点的二叉树，一共有 n 枚硬币放在各个节点上。每次把一枚硬币移到相邻的节点，最少移几次，能让每个节点正好一枚
// 对应原库：class078/Code04_DistributeCoins.java
// 测试链接：https://leetcode.cn/problems/distribute-coins-in-binary-tree/
//
// 输入：一行，按层写出一棵树，空位置写 null，节点的值是硬币数
// 输出：最少移几次
// 样例输入：
// 0 3 0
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
// 返回这棵子树多出几枚硬币（负的就是缺几枚）
int extra(TreeNode* u, int& ans) {
    if (!u) return 0;
    int a = extra(u->left, ans), b = extra(u->right, ans);
    ans += abs(a) + abs(b);  // 多的要送上来，缺的要送下去，都要经过 u 和孩子之间的这条边
    return a + b + u->val - 1;
}

int distributeCoins(TreeNode* root) {
    int ans = 0;
    extra(root, ans);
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
    cout << distributeCoins(readTree()) << "\n";
    return 0;
}
