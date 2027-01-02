// 在二叉树的节点上装摄像头，一个摄像头能看到自己、父亲和两个孩子。要看到所有的节点，最少装几个
// 对应原库：class078/Code06_BinaryTreeCameras.java
// 测试链接：https://leetcode.cn/problems/binary-tree-cameras/
//
// 输入：一行，按层写出一棵树，空位置写 null（值没有用）
// 输出：最少几个
// 样例输入：
// 0 0 null 0 0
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
// 处理好 u 下面的所有节点，尽量少装，能往上推就往上推。返回 u 自己的情况：
// 0：u 没有被看到（等父亲来看）；1：u 被看到了，但是没有装；2：u 装了
int f(TreeNode* u, int& ans) {
    if (!u) return 1;  // 空的不用看，也没有装
    int a = f(u->left, ans), b = f(u->right, ans);
    if (a == 0 || b == 0) {  // 有孩子没有被看到，只能靠 u 了，必须装
        ans++;
        return 2;
    }
    if (a == 2 || b == 2) return 1;  // 有孩子装了，看得到 u
    return 0;                        // 孩子都不用管，也都没装。先不装，让父亲来装，父亲能看到更多
}

int minCameraCover(TreeNode* root) {
    int ans = 0;
    if (f(root, ans) == 0) ans++;  // 头节点没有父亲，只能自己装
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
    cout << minCameraCover(readTree()) << "\n";
    return 0;
}
