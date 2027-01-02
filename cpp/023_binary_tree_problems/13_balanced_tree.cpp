// 判断是不是平衡二叉树：每个节点的左右子树，高度最多相差 1
// 对应原库：class037/Code04_BalancedBinaryTree.java
// 测试链接：https://leetcode.cn/problems/balanced-binary-tree/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：是输出 1，不是输出 0
// 样例输入：
// 1 2 2 3 3 null null 4 4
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
bool balance;

// 返回 u 的高度，顺便检查平不平衡。求高度本来就要走遍所有节点，顺手就检查了，不需要另外再走
int height(TreeNode* u) {
    if (!u || !balance) return 0;  // 已经发现不平衡了，后面返回什么都无所谓，赶紧结束
    int l = height(u->left);
    int r = height(u->right);
    if (abs(l - r) > 1) balance = false;
    return max(l, r) + 1;
}

bool isBalanced(TreeNode* root) {
    balance = true;  // 全局变量，力扣会用同一份代码跑很多组数据，每次都要重置
    height(root);
    return balance;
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
    cout << isBalanced(readTree()) << "\n";
    return 0;
}
