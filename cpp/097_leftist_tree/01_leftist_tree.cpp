// n 个数，一开始每个数自己是一堆。后面做 m 次操作，有两种：
// 1 x y：第 x 个数在的那一堆，和第 y 个数在的那一堆，合成一堆
//        （有一个已经删掉了，或者本来就在同一堆，就什么都不做）
// 2 x：打印第 x 个数在的那一堆里最小的数，再把这个最小的数删掉
//      （有好几个一样小，删最先输入的那个；第 x 个数已经删掉了，就打印 -1）
// 对应原库：class154/Code01_LeftistTree1.java、class154/Code01_LeftistTree2.java
// 测试链接：https://www.luogu.com.cn/problem/P3377
//
// 输入：第一行 n、m（最大 10^5）。第二行 n 个数。后面 m 行，每行一个操作
// 输出：每个操作 2，打印一行
// 样例输入：
// 5 5
// 1 5 4 2 3
// 1 1 5
// 1 2 5
// 2 2
// 1 4 2
// 2 2
// 样例输出：
// 1
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int val[N];        // 第 i 个数。每个数自己占一个点，第 i 个数就是 i 号点
int ls[N], rs[N];  // 左孩子、右孩子，0 表示没有
int dist[N];       // 从 i 出发一直往右走，还能走几步。没有点，算 -1
int fa[N];         // 并查集。顺着它一直走，能走到这一堆的头。它不是树上的父亲
bool gone[N];      // 已经删掉了

// i 在的那一堆，头是谁
int find(int i) {
    // 一边走，一边让 i 直接指向上级的上级，路越走越短。不用递归：路最长有 n 步，n 到了几十万就会爆栈
    while (fa[i] != i) i = fa[i] = fa[fa[i]];
    return i;
}

// 头是 i 的一堆，和头是 j 的一堆，合成一堆，返回新的头
int merge(int i, int j) {
    if (!i || !j) return i + j;  // 有一堆是空的，答案就是另一堆
    // 小的当头。一样小，就让编号小的当头，题目要先删它
    if (val[i] > val[j] || (val[i] == val[j] && i > j)) swap(i, j);
    rs[i] = merge(rs[i], j);                            // i 的左边不动，右边去和 j 合
    if (dist[ls[i]] < dist[rs[i]]) swap(ls[i], rs[i]);  // 右边变长了，就左右交换
    dist[i] = dist[rs[i]] + 1;
    fa[ls[i]] = fa[rs[i]] = i;
    return i;
}

// i 是头。删掉它，返回新的头，删空了返回 0
int pop(int i) {
    int r = merge(ls[i], rs[i]);  // 头没有了，剩下左右两堆，合起来
    fa[i] = fa[r] = r;            // r 是新的头。别的点可能还指着 i，所以 i 也要指过去
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> val[i], fa[i] = i;
    dist[0] = -1;  // 这样，右边没有点的时候，dist 正好是 0，不用另外判断
    while (m--) {
        int op, x, y;
        cin >> op >> x;
        if (op == 1) {
            cin >> y;
            if (gone[x] || gone[y]) continue;
            x = find(x), y = find(y);
            if (x != y) merge(x, y);  // 已经在一堆了，不能自己和自己合，会接成一个圈
        } else if (gone[x]) {
            cout << "-1\n";
        } else {
            x = find(x);
            cout << val[x] << "\n";
            gone[x] = true;
            pop(x);
        }
    }
}
