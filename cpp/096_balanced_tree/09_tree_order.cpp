// 给一个 1～n 的排列，依次插进一棵搜索二叉树，不管它歪不歪
// 换一个顺序来插，也可能得到一模一样的树。在这些顺序里，找字典序最小的
// 对应原库：class151/Code03_TreeOrder.java
// 测试链接：https://www.luogu.com.cn/problem/P1377
//
// 输入：第一行 n（最大 10^5）。第二行 n 个数，1～n 每个一次
// 输出：一行 n 个数，字典序最小的顺序
// 样例输入：
// 4
// 1 3 4 2
// 样例输出：
// 1 3 2 4

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int t[N];          // t[x]：数 x 是第几个来的
int ls[N], rs[N];  // 点的编号，就是数本身
int st[N], top;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1, x; i <= n; i++) cin >> x, t[x] = i;
    // 看数，左小右大；看来的时间，头最早。这就是笛卡尔树
    for (int i = 1; i <= n; i++) {
        int last = 0;
        while (top && t[st[top]] > t[i]) last = st[top--];
        ls[i] = last;
        if (top) rs[st[top]] = i;
        st[++top] = i;
    }
    // 先打印自己，再左边，再右边。树可能是 10 万层的一条链，不用递归，用栈
    int root = st[1];  // 最下面的那个，从来没有被弹出去过，就是头
    top = 0;
    st[++top] = root;
    while (top) {
        int i = st[top--];
        cout << i << " ";
        if (rs[i]) st[++top] = rs[i];  // 右边先放进去，左边才会先拿出来
        if (ls[i]) st[++top] = ls[i];
    }
    cout << "\n";
    return 0;
}
