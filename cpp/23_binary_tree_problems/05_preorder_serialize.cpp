// 二叉树的序列化和反序列化，先序方式：把树变成字符串，再从字符串还原成树
// 对应原库：class036/Code05_PreorderSerializeAndDeserialize.java
// 测试链接：https://leetcode.cn/problems/serialize-and-deserialize-binary-tree/
//
// 输入：一行，按层写出一棵树，空位置写 null
// 输出：第一行是序列化的结果，第二行是还原出来的树（格式和输入相同）
// 样例输入：
// 1 2 3 null null 4 5
// 样例输出：
// 1 2 # # 3 4 # # 5 # #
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
    // 就是先序遍历，只是遇到空也要写下一个 #。
    // 有了 #，才知道一棵子树到哪里结束，还原时才不会有歧义
    void f(TreeNode* u, string& s) {
        if (!u) {
            s += "# ";
            return;
        }
        s += to_string(u->val) + " ";
        f(u->left, s);
        f(u->right, s);
    }

    string serialize(TreeNode* root) {
        string s;
        f(root, s);
        return s;
    }

    // 写的时候是"头、左、右"，读的时候也按"头、左、右"，一个一个地取，正好对应上。
    // in 一定要用引用：所有的递归函数共用同一个读取位置，左子树读完，右子树接着往后读
    TreeNode* g(stringstream& in) {
        string w;
        in >> w;
        if (w == "#") return nullptr;
        TreeNode* u = new TreeNode(stoi(w));
        // 这两句必须分开写，保证先左后右。
        // 如果写成 build(g(in), g(in)) 这样放在同一个函数的参数里，C++ 不保证先算哪一个（Java 保证从左到右）
        u->left = g(in);
        u->right = g(in);
        return u;
    }

    TreeNode* deserialize(string data) {
        stringstream in(data);  // 把字符串变成一个输入流，就能像 cin 一样用 >> 按空格读
        return g(in);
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
