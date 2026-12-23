// 二叉树的先序、中序、后序遍历：不用递归，自己用栈实现
// 对应原库：class018/BinaryTreeTraversalIteration.java
// 测试链接：
//   先序 https://leetcode.cn/problems/binary-tree-preorder-traversal/
//   中序 https://leetcode.cn/problems/binary-tree-inorder-traversal/
//   后序 https://leetcode.cn/problems/binary-tree-postorder-traversal/
//
// 输入：和 01_traversal_recursion.cpp 相同，节点的值就是它的编号
// 输出：四行，依次是先序、中序、后序（两个栈）、后序（一个栈）
// 样例输入：
// 7
// 2 3
// 4 5
// 6 7
// 0 0
// 0 0
// 0 0
// 0 0
// 样例输出：
// 1 2 4 5 3 6 7
// 4 2 5 1 6 3 7
// 4 5 2 6 7 3 1
// 4 5 2 6 7 3 1

#include <bits/stdc++.h>
using namespace std;

// 力扣的树题统一用指针节点
struct TreeNode {
    int val;
    TreeNode *left = nullptr, *right = nullptr;
    TreeNode(int v) : val(v) {}
};

// ===== 提交区开始（后序两个版本，提交时选一个，改名为 postorderTraversal） =====

// 先序：中 左 右
vector<int> preorderTraversal(TreeNode* root) {
    vector<int> ans;
    if (!root) return ans;
    stack<TreeNode*> st;
    st.push(root);
    while (!st.empty()) {
        TreeNode* cur = st.top();
        st.pop();
        ans.push_back(cur->val);
        // 为什么先压右、再压左？栈是后进先出，想让左边先被处理，就要让它后进去
        if (cur->right) st.push(cur->right);
        if (cur->left) st.push(cur->left);
    }
    return ans;
}

// 中序：左 中 右
vector<int> inorderTraversal(TreeNode* root) {
    vector<int> ans;
    stack<TreeNode*> st;
    TreeNode* cur = root;
    // 为什么条件是"或"？
    // 栈空但 cur 不空：刚开始，或者刚转去根的右子树，还有节点没处理
    // cur 空但栈不空：左边走到头了，还有祖先等着处理
    while (!st.empty() || cur) {
        if (cur) {
            // 只要还有左孩子，就一路往左走，沿途的节点先存起来，等左边处理完再回来找它们
            st.push(cur);
            cur = cur->left;
        } else {
            // 左边没了，栈顶就是"左子树已经全部处理完"的节点，轮到它了，然后去它的右子树
            cur = st.top();
            st.pop();
            ans.push_back(cur->val);
            cur = cur->right;
        }
    }
    return ans;
}

// 后序：左 右 中。两个栈的写法，好写，但是额外空间 O(n)
vector<int> postorderTwoStacks(TreeNode* root) {
    vector<int> ans;
    if (!root) return ans;
    // 先序是"中左右"，把压栈顺序左右对调，就得到"中右左"，再整体倒过来，正好是"左右中"。
    // collect 这个栈的作用就是倒过来
    stack<TreeNode*> st, collect;
    st.push(root);
    while (!st.empty()) {
        TreeNode* cur = st.top();
        st.pop();
        collect.push(cur);
        if (cur->left) st.push(cur->left);
        if (cur->right) st.push(cur->right);
    }
    while (!collect.empty()) ans.push_back(collect.top()->val), collect.pop();
    return ans;
}

// 后序：一个栈的写法，额外空间只有 O(树高)
vector<int> postorderOneStack(TreeNode* root) {
    vector<int> ans;
    if (!root) return ans;
    stack<TreeNode*> st;
    st.push(root);
    // 难点：看到栈顶节点时，怎么知道它的左右子树处理过没有？
    // 办法：用 last 记住"上一个处理完的节点"，看它是不是栈顶的左孩子或右孩子。
    //
    // last 初始值为什么是 root，不是 nullptr？
    // 下面要判断 last != cur->right。如果 last 是 nullptr，而 cur 恰好没有右孩子，
    // 就会误以为"右子树已经处理过"，从而漏掉整棵左子树。
    // root 不是任何节点的孩子，拿它当初始值绝不会误判。
    TreeNode* last = root;
    while (!st.empty()) {
        TreeNode* cur = st.top();  // 只看，不弹
        if (cur->left && last != cur->left && last != cur->right) {
            // 有左树，并且左树没处理过。
            // 为什么还要排除 last == cur->right？右树都处理完了，左树肯定早就处理完了
            st.push(cur->left);
        } else if (cur->right && last != cur->right) {
            // 有右树，并且右树没处理过
            st.push(cur->right);
        } else {
            // 左右都没有，或者都处理完了，轮到自己
            ans.push_back(cur->val);
            last = cur;
            st.pop();
        }
    }
    return ans;
}
// ===== 提交区结束 =====

void print(const vector<int>& a) {
    for (int x : a) cout << x << " ";
    cout << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<TreeNode*> node(n + 1, nullptr);  // node[0] 是空，正好对应"0 表示没有孩子"
    for (int i = 1; i <= n; i++) node[i] = new TreeNode(i);
    for (int i = 1, l, r; i <= n; i++) {
        cin >> l >> r;
        node[i]->left = node[l];
        node[i]->right = node[r];
    }
    TreeNode* root = n ? node[1] : nullptr;
    print(preorderTraversal(root));
    print(inorderTraversal(root));
    print(postorderTwoStacks(root));
    print(postorderOneStack(root));
    return 0;
}
