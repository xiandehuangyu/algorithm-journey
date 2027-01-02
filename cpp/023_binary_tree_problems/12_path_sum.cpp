// 收集从根到叶子、累加和等于 targetSum 的所有路径
// 对应原库：class037/Code03_PathSumII.java
// 测试链接：https://leetcode.cn/problems/path-sum-ii/
//
// 输入：第一行按层写出一棵树，空位置写 null；第二行 targetSum
// 输出：第一行是路径的条数，接下来每行一条路径
// 样例输入：
// 5 4 8 11 null 13 4 7 2 null null 5 1
// 22
// 样例输出：
// 2
// 5 4 11 2
// 5 8 4 5

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
vector<vector<int>> ans;
vector<int> path;  // 从根到当前节点的路径，整个递归过程共用这一个

// 来到 u，还差 rest 才能凑够
void f(TreeNode* u, int rest) {
    if (!u) return;
    path.push_back(u->val);
    rest -= u->val;
    // 必须是叶子才算。只判断 rest == 0 是不够的，因为可能停在半路上。
    // 也不能因为 rest < 0 就提前停：节点的值可能是负数，后面还能加回来
    if (!u->left && !u->right && rest == 0) ans.push_back(path);  // C++ 的 push_back 会复制一份，Java 需要自己复制
    f(u->left, rest);
    f(u->right, rest);
    path.pop_back();  // 恢复现场：走的时候把自己拿掉，path 就和刚来的时候一样了，兄弟节点才能接着用
}

vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
    ans.clear(), path.clear();
    f(root, targetSum);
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
    int aim;
    cin >> aim;
    auto res = pathSum(root, aim);
    cout << res.size() << "\n";
    for (auto& p : res) {
        for (int x : p) cout << x << " ";
        cout << "\n";
    }
    return 0;
}
