// Morris 遍历：不用递归，也不用栈，写出一棵二叉树的后序。两种写法
// 对应原库：class124/Code02_MorrisPostorder.java（原库是写法 2）
// 测试链接：https://leetcode.cn/problems/binary-tree-postorder-traversal/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：两行，分别是两种写法的结果
// 样例输入：
// 1 2 3 4 5 6 7
// 样例输出：
// 4 5 2 6 7 3 1
// 4 5 2 6 7 3 1

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// 写法 1：按"自己、右边、左边"写下来，最后整个倒过来，就是后序
// ===== 提交区1开始 =====
vector<int> postorderTraversal(TreeNode* root) {
    vector<int> ans;
    TreeNode* cur = root;
    while (cur) {
        if (cur->right) {  // 和先序一模一样，只是左右都反过来
            TreeNode* t = cur->right;
            while (t->left && t->left != cur) t = t->left;  // 右子树里，最左边的节点
            if (!t->left) {
                ans.push_back(cur->val);
                t->left = cur;
                cur = cur->right;
                continue;
            }
            t->left = nullptr;
        } else {
            ans.push_back(cur->val);
        }
        cur = cur->left;
    }
    reverse(ans.begin(), ans.end());
    return ans;
}
// ===== 提交区1结束 =====

// 写法 2：走的时候，就按后序一个一个写下来，不用最后倒过来
// 提交时改名为 postorderTraversal
// ===== 提交区2开始 =====
// cur 的左子树里，最右边的节点。它的右边要么是空的，要么是一根连回 cur 的线
TreeNode* rightmost(TreeNode* cur) {
    TreeNode* t = cur->left;
    while (t->right && t->right != cur) t = t->right;  // 碰到连回 cur 的线，就要停
    return t;
}

// 从 u 开始，一直往右的一串，倒过来。和第 06 章反转链表一样，只是走的是 right
TreeNode* reverseRight(TreeNode* u) {
    TreeNode* pre = nullptr;
    while (u) {
        TreeNode* next = u->right;
        u->right = pre;
        pre = u;
        u = next;
    }
    return pre;
}

// 从 u 开始，一直往右的一串，从下往上写下来
void collect(TreeNode* u, vector<int>& ans) {
    TreeNode* last = reverseRight(u);
    for (TreeNode* v = last; v; v = v->right) ans.push_back(v->val);
    reverseRight(last);  // 再倒一次，就恢复原样了
}

vector<int> postorderTraversal2(TreeNode* root) {
    vector<int> ans;
    TreeNode* cur = root;
    while (cur) {
        if (cur->left) {
            TreeNode* t = rightmost(cur);
            if (!t->right) {
                t->right = cur;
                cur = cur->left;
                continue;
            }
            t->right = nullptr;       // 要先拆线，再写。不然顺着线，会把 cur 也写进去
            collect(cur->left, ans);  // 左边走完了，写下左子树最右边的一串
        }
        cur = cur->right;
    }
    collect(root, ans);  // 最后剩下整棵树最右边的一串
    return ans;
}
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

void print(const vector<int>& a) {
    for (int x : a) cout << x << " ";
    cout << "\n";
}

int main() {
    TreeNode* root = readTree();
    print(postorderTraversal(root));
    print(postorderTraversal2(root));
    return 0;
}
