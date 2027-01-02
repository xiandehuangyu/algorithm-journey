// 二叉树上的打家劫舍：每个节点有一些钱，不能同时偷相邻（父子）的两个节点，最多偷多少
// 对应原库：class037/Code07_HouseRobberIII.java
// 测试链接：https://leetcode.cn/problems/house-robber-iii/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：最多能偷多少
// 样例输入：
// 3 2 3 null 3 null 1
// 样例输出：
// 7

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
// 返回两个数：{偷 u 时，这棵子树的最大收益, 不偷 u 时，这棵子树的最大收益}
// 为什么要两个：父亲能不能偷，取决于 u 偷了没有。只返回一个最大值，父亲就不知道 u 是偷了还是没偷
pair<int, int> f(TreeNode* u) {
    if (!u) return {0, 0};
    auto [ly, ln] = f(u->left);  // y 是偷，n 是不偷
    auto [ry, rn] = f(u->right);
    // 偷 u：两个孩子都不能偷
    // 不偷 u：孩子偷不偷都可以，各自选大的。注意不是"一定要偷孩子"
    return {u->val + ln + rn, max(ly, ln) + max(ry, rn)};
    // 原库用两个全局变量来返回，因为 Java 返回两个数要新建对象。C++ 用 pair 更清楚，也不慢
}

int rob(TreeNode* root) {
    auto [y, n] = f(root);
    return max(y, n);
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
    cout << rob(readTree()) << "\n";
    return 0;
}
