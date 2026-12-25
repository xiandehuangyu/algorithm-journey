// 从根到最近的叶子，路上有几个节点。不用递归，也不用栈
// 对应原库：class124/Code04_MorrisMinimumDepth.java
// 测试链接：https://leetcode.cn/problems/minimum-depth-of-binary-tree/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：最小深度
// 样例输入：
// 1 2 3 4 5 null 6 7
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
int minDepth(TreeNode* root) {
    if (!root) return 0;
    int ans = INT_MAX, level = 0;           // level：上一个到的节点，在第几层
    TreeNode *cur = root, *last = nullptr;  // last：上一个到的节点
    while (cur) {
        if (cur->left) {
            TreeNode* t = cur->left;
            int len = 1;  // 从 cur 走到 t，要几步
            while (t->right && t->right != cur) t = t->right, len++;
            if (!t->right) {  // 第一次到 cur，是从上面走下来的
                level++;
                t->right = cur;
                cur = cur->left;
                continue;
            }
            t->right = nullptr;
            // 第二次到 cur，是顺着线，从 t 回来的。现在 level 还是 t 的层数
            if (!t->left) ans = min(ans, level);  // 线拆掉了，才看得出 t 是不是叶子
            level -= len;                         // cur 在 t 上面 len 层
        } else {
            level++;  // 没有左边的，只会到一次，也是从上面走下来的
        }
        last = cur;
        cur = cur->right;
    }
    if (!last->left) ans = min(ans, level);  // 整棵树最右边的节点，没有拉过线，单独看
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
    cout << minDepth(readTree()) << "\n";
    return 0;
}
