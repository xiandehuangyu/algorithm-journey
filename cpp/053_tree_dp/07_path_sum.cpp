// 二叉树里，从上往下走的一段路（不用从头开始，也不用到叶子），节点的和正好是 targetSum，有几条
// 对应原库：class078/Code07_PathSumIII.java
// 测试链接：https://leetcode.cn/problems/path-sum-iii/
//
// 输入：第一行，按层写出一棵树，空位置写 null；第二行是 targetSum
// 输出：有几条
// 样例输入：
// 10 5 -3 3 2 null 11 3 -2 null 1
// 8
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
// sum 是从头到 u 的父亲，一共多少。cnt[x]：现在这条路上，从头开始的前缀和，是 x 的有几个
void f(TreeNode* u, long long sum, int target, unordered_map<long long, int>& cnt, int& ans) {
    if (!u) return;
    sum += u->val;
    auto it = cnt.find(sum - target);  // 以 u 结尾的一段是 target，说明前面有一个前缀和是 sum - target
    if (it != cnt.end()) ans += it->second;
    cnt[sum]++;
    f(u->left, sum, target, cnt, ans);
    f(u->right, sum, target, cnt, ans);
    cnt[sum]--;  // 离开 u，要去别的分支了，把 u 的前缀和擦掉
}

int pathSum(TreeNode* root, int targetSum) {
    unordered_map<long long, int> cnt;
    cnt[0] = 1;  // 一个都没走的时候，和是 0
    int ans = 0;
    f(root, 0, targetSum, cnt, ans);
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
    int target;
    cin >> target;
    cout << pathSum(root, target) << "\n";
    return 0;
}
