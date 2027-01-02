// 一棵二叉树和一条链表。能不能在树里找到一条一直向下的路，上面的数正好和链表一样
// 对应原库：class101/Code03_LinkedListInBinaryTree.java
// 测试链接：https://leetcode.cn/problems/linked-list-in-binary-tree/
//
// 输入：第一行是链表；第二行按层写出一棵树，空位置写 null
// 输出：能输出 1，不能输出 0
// 样例输入：
// 1 2 1 3
// 1 2 null 1 3 2 3
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int v = 0, ListNode* nx = nullptr) : val(v), next(nx) {}
};

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
};

// ===== 提交区开始 =====
vector<int> t, nxt;  // t 是链表里的数

// 走到节点 u 之前，对上了 j 个。返回从这里往下，能不能全部对上
bool dfs(TreeNode* u, int j) {
    if (!u) return false;
    while (j > 0 && u->val != t[j]) j = nxt[j];
    if (u->val == t[j]) j++;
    if (j == (int)t.size()) return true;
    // 两个孩子拿到的是同一个 j。j 是各自的一份，左边怎么改，都不影响右边
    return dfs(u->left, j) || dfs(u->right, j);
}

bool isSubPath(ListNode* head, TreeNode* root) {
    t.clear();  // 力扣会用同一份代码跑很多组数据，要先清空
    for (; head; head = head->next) t.push_back(head->val);
    int m = t.size();
    nxt.assign(m + 1, 0);  // next 数组，讲解在 01_kmp.cpp
    for (int i = 1, j = 0; i < m; i++) {
        while (j > 0 && t[i] != t[j]) j = nxt[j];
        if (t[i] == t[j]) j++;
        nxt[i + 1] = j;
    }
    return dfs(root, 0);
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
    string line;
    getline(cin, line);
    stringstream ss(line);
    ListNode dummy, *tail = &dummy;
    for (int x; ss >> x;) tail = tail->next = new ListNode(x);
    TreeNode* root = readTree();
    cout << isSubPath(dummy.next, root) << "\n";
    return 0;
}
