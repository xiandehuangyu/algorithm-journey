// 二叉树的序列化和反序列化，按层的方式
// 对应原库：class036/Code06_LevelorderSerializeAndDeserialize.java
// 测试链接：https://leetcode.cn/problems/serialize-and-deserialize-binary-tree/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：第一行是序列化的结果，第二行是还原出来的树（格式和输入相同）
// 样例输入：
// 1 2 3 null null 4 5
// 样例输出：
// 1 2 3 # # 4 5 # # # #
// 1 2 3 null null 4 5

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
struct Codec {
    string serialize(TreeNode* root) {
        if (!root) return "#";
        string s = to_string(root->val) + " ";
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            TreeNode* cur = q.front();
            q.pop();
            // 每个节点出队时，写下它的两个孩子。空的孩子也写，但是不进队，因为它不会再有孩子
            for (TreeNode* c : {cur->left, cur->right}) {
                if (c) s += to_string(c->val) + " ", q.push(c);
                else s += "# ";
            }
        }
        return s;
    }

    TreeNode* deserialize(string data) {
        stringstream in(data);
        // 读下一个，变成节点。[&] 表示这个小函数可以直接使用外面的变量 in
        auto make = [&]() -> TreeNode* {
            string w;
            in >> w;
            return w == "#" ? nullptr : new TreeNode(stoi(w));
        };
        TreeNode* root = make();
        queue<TreeNode*> q;
        if (root) q.push(root);
        // 怎么写就怎么读：写的时候，每个节点出队时写两个孩子；读的时候，每个节点出队时读两个孩子
        while (!q.empty()) {
            TreeNode* cur = q.front();
            q.pop();
            cur->left = make();
            cur->right = make();
            if (cur->left) q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
        return root;
    }
};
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

// 按同样的格式输出一棵树，末尾多余的 null 不输出
void printTree(TreeNode* root) {
    vector<string> a;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        TreeNode* cur = q.front();
        q.pop();
        a.push_back(cur ? to_string(cur->val) : "null");
        if (cur) q.push(cur->left), q.push(cur->right);
    }
    while (a.size() > 1 && a.back() == "null") a.pop_back();
    for (auto& s : a) cout << s << " ";
    cout << "\n";
}

int main() {
    Codec c;
    string s = c.serialize(readTree());
    cout << s << "\n";
    printTree(c.deserialize(s));
    return 0;
}
