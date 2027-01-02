// 一棵二叉树，每个节点的值是 1 到 n，都不一样。每次询问：去掉以 x 为头的整棵子树，剩下的树高度是多少（几条边）。询问互相没有影响
// 对应原库：class079/Code03_HeightRemovalQueries.java
// 测试链接：https://leetcode.cn/problems/height-of-binary-tree-after-subtree-removal-queries/
//
// 输入：第一行，按层写出一棵树，空位置写 null；第二行，每次询问的值
// 输出：每次询问的答案
// 样例输入：
// 5 8 9 2 1 3 7 4 6
// 3 2 4 8
// 样例输出：
// 3 2 3 2

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
vector<int> dfn, sz, deep;  // dfn[值]：第几个走到它。sz、deep 的下标是走到的次序：子树有几个、离头几条边
int cnt;

int dfs(TreeNode* u, int d) {
    if (!u) return 0;
    int i = dfn[u->val] = ++cnt;
    deep[i] = d;
    return sz[i] = 1 + dfs(u->left, d + 1) + dfs(u->right, d + 1);
}

vector<int> treeQueries(TreeNode* root, vector<int>& queries) {
    const int N = 100005;
    dfn.assign(N, 0);
    sz.assign(N, 0);
    deep.assign(N, 0);
    cnt = 0;
    dfs(root, 0);
    // 去掉一棵子树，就是在次序里去掉连续的一段，看剩下的左边和右边，谁最深
    vector<int> pre(cnt + 2), suf(cnt + 2);
    for (int i = 1; i <= cnt; i++) pre[i] = max(pre[i - 1], deep[i]);
    for (int i = cnt; i >= 1; i--) suf[i] = max(suf[i + 1], deep[i]);
    vector<int> ans;
    for (int x : queries) {
        int i = dfn[x];
        ans.push_back(max(pre[i - 1], suf[i + sz[i]]));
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

int main() {
    TreeNode* root = readTree();
    vector<int> queries;
    for (int x; cin >> x;) queries.push_back(x);
    for (int x : treeQueries(root, queries)) cout << x << " ";
    cout << "\n";
    return 0;
}
