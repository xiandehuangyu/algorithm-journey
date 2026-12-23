// 判断是不是搜索二叉树：每个节点，左子树上所有的值都比它小，右子树上所有的值都比它大
// 对应原库：class037/Code05_ValidateBinarySearchTree.java
// 测试链接：https://leetcode.cn/problems/validate-binary-search-tree/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：两行，分别是两种写法的结果。是输出 1，不是输出 0
// 样例输入：
// 5 1 7 null null 4 8
// 样例输出：
// 0
// 0

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// 写法 1：搜索二叉树的中序遍历，一定是严格递增的
// ===== 提交区1开始 =====
bool isValidBST(TreeNode* root) {
    stack<TreeNode*> st;
    TreeNode* pre = nullptr;  // 中序遍历的上一个节点。用指针而不是值，就不用纠结"第一个之前"该设成多少
    // 第 08 章的中序遍历非递归，走法一样，只是把"打印"换成了"和上一个比较"
    while (!st.empty() || root) {
        if (root) st.push(root), root = root->left;
        else {
            root = st.top();
            st.pop();
            if (pre && pre->val >= root->val) return false;  // 相等也不行
            pre = root;
            root = root->right;
        }
    }
    return true;
}
// ===== 提交区1结束 =====

// 写法 2：向左右子树要信息，再合成自己的信息
// 提交时改名为 isValidBST，注意只改最后那个函数，f 不用改
// ===== 提交区2开始 =====
struct Info {
    bool ok;            // 是不是搜索二叉树
    long long mn, mx;   // 整棵树的最小值、最大值
};

Info f(TreeNode* u) {
    // 空树：最小值设成无穷大，最大值设成无穷小，这样和谁比较都不会出错。
    // 必须用 long long：节点的值可能正好就是 int 的最大值、最小值，用 int 的话就分不清了
    if (!u) return {true, LLONG_MAX, LLONG_MIN};
    Info l = f(u->left), r = f(u->right);
    return {l.ok && r.ok && l.mx < u->val && u->val < r.mn,
            min({l.mn, r.mn, (long long)u->val}),
            max({l.mx, r.mx, (long long)u->val})};
}

bool isValidBST2(TreeNode* root) { return f(root).ok; }
// ===== 提交区2结束 =====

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
    TreeNode* root = readTree();
    cout << isValidBST(root) << "\n" << isValidBST2(root) << "\n";
    return 0;
}
