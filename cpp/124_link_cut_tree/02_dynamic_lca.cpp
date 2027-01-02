// n 个点，开始每个点自己是一棵树，自己就是根，一共 3 种操作
// link x y：让 x 当 y 的孩子（保证 x 是根，而且 x、y 不在一棵树里）
// cut x：断开 x 和它父亲之间的边（保证 x 不是根）
// lca x y：x 和 y 的最近公共祖先是谁（保证在一棵树里）
// 对应原库：class201/Code02_DynamicLCA1.java、class201/Code02_DynamicLCA2.java
// 测试链接：https://www.luogu.com.cn/problem/SP8791
//
// 输入：第一行 n、m（最大 10^5）；后面 m 行，每行一个操作
// 输出：每个 lca 操作，打印一行答案
// 样例输入：
// 5 9
// lca 1 1
// link 1 2
// link 3 2
// link 4 3
// lca 1 4
// lca 3 4
// cut 4
// link 5 3
// lca 1 5
// 样例输出：
// 1
// 2
// 3
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

// 谁是根，题目已经定好了，不能换。所以没有翻的标记，也没有 makeRoot
// 也不用问路上的和，所以没有 up
int ch[N][2], fa[N];

int side(int x) { return ch[fa[x]][1] == x; }
bool isTop(int x) { return ch[fa[x]][0] != x && ch[fa[x]][1] != x; }

void attach(int f, int k, int x) {
    ch[f][k] = x;
    if (x) fa[x] = f;
}

void rotate(int x) {
    int f = fa[x], g = fa[f], k = side(x);
    if (!isTop(f)) ch[g][side(f)] = x;
    fa[x] = g;
    attach(f, k, ch[x][!k]);
    attach(x, !k, f);
}

void splay(int x) {
    while (!isTop(x)) {
        int f = fa[x];
        if (!isTop(f)) rotate(side(x) == side(f) ? f : x);
        rotate(x);
    }
}

// 打通根到 x 的路。返回最后一次停下来的点：再往上，就全是原来那条链了
int access(int x) {
    int y = 0;
    for (; x; y = x, x = fa[x]) {
        splay(x);
        ch[x][1] = y;
    }
    return y;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    while (m--) {
        string op;
        int x, y;
        cin >> op >> x;
        if (op == "link") {
            cin >> y;
            splay(x);   // x 是根，提上来以后，左边是空的，上面也没有别的链
            fa[x] = y;  // x 记 y 当父亲，y 不认它
        } else if (op == "cut") {
            access(x);
            splay(x);          // 左边是比 x 浅的点，也就是它所有的祖先
            fa[ch[x][0]] = 0;  // 整个断开
            ch[x][0] = 0;
        } else {
            cin >> y;
            access(x);                  // 先打通根到 x 的路
            cout << access(y) << "\n";  // 从 y 往上走，走到这条路上的第一个点，就是答案
        }
    }
    return 0;
}
