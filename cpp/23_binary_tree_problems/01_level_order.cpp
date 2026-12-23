// 二叉树的层序遍历：一层一层地收集
// 对应原库：class036/Code01_LevelOrderTraversal.java
// 测试链接：https://leetcode.cn/problems/binary-tree-level-order-traversal/
//
// 输入：一行，按层写出一棵树，空位置写 null（空树就写 null）
// 输出：每一层占一行
// 样例输入：
// 3 9 20 null null 15 7
// 样例输出：
// 3
// 9 20
// 15 7

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> ans;
    queue<TreeNode*> q;
    if (root) q.push(root);
    while (!q.empty()) {
        // 每轮开始时，队列里正好是完整的一层。先记下有几个，这一轮就只处理这几个，
        // 后面进来的都是下一层的。
        // 必须提前存成变量：循环里队列一直在变，写成 i < q.size() 就错了
        int size = q.size();
        vector<int> level;
        for (int i = 0; i < size; i++) {
            TreeNode* cur = q.front();
            q.pop();
            level.push_back(cur->val);
            if (cur->left) q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
        ans.push_back(level);
    }
    return ans;
    // 原库还有一种写法：用哈希表记录每个节点在第几层。多用了空间，又慢，所以这里不写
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
    for (auto& level : levelOrder(readTree())) {
        for (int x : level) cout << x << " ";
        cout << "\n";
    }
    return 0;
}
