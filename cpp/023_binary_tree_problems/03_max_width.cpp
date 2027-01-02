// 二叉树的最大宽度：每一层，从最左边的节点到最右边的节点，中间的空位也算，一共多少个位置
// 对应原库：class036/Code03_WidthOfBinaryTree1.java、Code03_WidthOfBinaryTree2.java
// 测试链接：https://leetcode.cn/problems/maximum-width-of-binary-tree/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：最大宽度
// 样例输入：
// 1 3 2 5 null null 9 6 null 7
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
int widthOfBinaryTree(TreeNode* root) {
    // 给每个节点编号：根是 1，编号 i 的左孩子是 i * 2，右孩子是 i * 2 + 1（和堆的道理一样，只是根从 1 开始）
    // 空位也占编号，所以一层的宽度就是：最右的编号 - 最左的编号 + 1，不需要真的把空节点放进队列
    queue<pair<TreeNode*, long long>> q;
    if (root) q.push({root, 1});
    long long ans = 0;
    while (!q.empty()) {
        int size = q.size();
        long long base = q.front().second;  // 这一层最左边的编号
        ans = max(ans, q.back().second - base + 1);
        for (int i = 0; i < size; i++) {
            auto [cur, id] = q.front();
            q.pop();
            // 每层都减去最左边的编号，重新从 0 开始编。
            // 不减的话，每深一层编号翻一倍，树深 64 层以上时 long long 也装不下。
            // 宽度只看差，一起减去同一个数，差不变；而题目保证宽度在 int 范围内，所以减完一定装得下
            id -= base;
            if (cur->left) q.push({cur->left, id * 2});
            if (cur->right) q.push({cur->right, id * 2 + 1});
        }
    }
    return ans;
    // 原库的 C++ 版不减 base，而是用 unsigned long long，溢出后自动回绕，差仍然是对的。
    // 注意不能用 long long 来回绕：有符号数溢出，在 C++ 里是未定义行为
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
    cout << widthOfBinaryTree(readTree()) << "\n";
    return 0;
}
