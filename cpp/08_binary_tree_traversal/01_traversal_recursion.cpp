// 二叉树的先序、中序、后序遍历：递归版，以及"递归序"
// 对应原库：class017/BinaryTreeTraversalRecursion.java
//
// 竞赛里存二叉树一般不用指针，而是用两个数组：
// 节点编号 1~n，ls[i]、rs[i] 是 i 号节点的左、右孩子编号，0 表示没有。
//
// 输入：第一行 n；接下来 n 行，第 i 行是 i 号节点的左、右孩子编号（没有写 0）。根是 1 号
// 输出：四行，依次是递归序、先序、中序、后序
// 样例输入（1 的孩子是 2、3；2 的孩子是 4、5；3 的孩子是 6、7）：
// 7
// 2 3
// 4 5
// 6 7
// 0 0
// 0 0
// 0 0
// 0 0
// 样例输出：
// 1 2 4 4 4 2 5 5 5 2 1 3 6 6 6 3 7 7 7 3 1
// 1 2 4 5 3 6 7
// 4 2 5 1 6 3 7
// 4 5 2 6 7 3 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, ls[N], rs[N];

// 递归序：每个节点会被经过 3 次
void f(int u) {
    if (!u) return;  // 0 号表示空。用 0 表示空的好处：数组默认就是 0，不用额外初始化
    cout << u << " ";  // 第 1 次：刚来到这个节点
    f(ls[u]);
    cout << u << " ";  // 第 2 次：左子树走完，回到这个节点
    f(rs[u]);
    cout << u << " ";  // 第 3 次：右子树走完，回到这个节点
}

// 下面三个函数和 f 完全一样，只是分别留下第 1、2、3 次的打印，
// 所以三种遍历本质上是同一件事，只是"在什么时机处理这个节点"不同
void preOrder(int u) {
    if (!u) return;
    cout << u << " ";
    preOrder(ls[u]);
    preOrder(rs[u]);
}

void inOrder(int u) {
    if (!u) return;
    inOrder(ls[u]);
    cout << u << " ";
    inOrder(rs[u]);
}

void posOrder(int u) {
    if (!u) return;
    posOrder(ls[u]);
    posOrder(rs[u]);
    cout << u << " ";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> ls[i] >> rs[i];
    int root = n ? 1 : 0;
    f(root), cout << "\n";
    preOrder(root), cout << "\n";
    inOrder(root), cout << "\n";
    posOrder(root), cout << "\n";
    return 0;
}
