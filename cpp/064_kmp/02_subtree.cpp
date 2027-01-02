// 两棵树 root 和 subRoot，问 root 里有没有一个节点，它下面的整棵树和 subRoot 一模一样
// 对应原库：class100/Code02_SubtreeOfAnotherTree.java
// 测试链接：https://leetcode.cn/problems/subtree-of-another-tree/
//
// 输入：两行，每行按层写出一棵树，空位置写 null
// 输出：有输出 1，没有输出 0
// 样例输入：
// 3 4 5 1 2
// 4 1 2
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
const int EMPTY = 1e9;  // 空的位置也要写下来，用一个不会出现的数

// 先序：先写自己，再写左边，再写右边。这样，一棵子树就是连着的一段
void serialize(TreeNode* u, vector<int>& a) {
    if (!u) {
        a.push_back(EMPTY);
        return;
    }
    a.push_back(u->val);
    serialize(u->left, a);
    serialize(u->right, a);
}

bool isSubtree(TreeNode* root, TreeNode* subRoot) {
    vector<int> s, t;
    serialize(root, s);
    serialize(subRoot, t);
    // 下面就是 KMP，在 s 里找 t，只是字符换成了数字
    int n = s.size(), m = t.size();
    vector<int> nxt(m + 1);  // next 数组，讲解在 01_kmp.cpp
    for (int i = 1, j = 0; i < m; i++) {
        while (j > 0 && t[i] != t[j]) j = nxt[j];
        if (t[i] == t[j]) j++;
        nxt[i + 1] = j;
    }
    for (int i = 0, j = 0; i < n; i++) {
        while (j > 0 && s[i] != t[j]) j = nxt[j];
        if (s[i] == t[j]) j++;
        if (j == m) return true;
    }
    return false;
}
// ===== 提交区结束 =====

// 读入一棵树：从上到下、从左到右，空的位置写 null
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
    TreeNode* a = readTree();
    TreeNode* b = readTree();
    cout << isSubtree(a, b) << "\n";
    return 0;
}
