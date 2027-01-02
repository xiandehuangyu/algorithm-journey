// 模板题：n 个点，每个点有一个权值，开始一条边也没有，一共 4 种操作
// 0 x y：x 到 y 的路上，所有点的权值异或起来是多少（保证 x、y 是通的）
// 1 x y：x、y 之间连一条边。本来就通，就不连
// 2 x y：断开 x、y 之间的边。没有这条边，就不管
// 3 x y：点 x 的权值改成 y
// 对应原库：class201/Code01_LCT1.java、class201/Code01_LCT2.java
// 测试链接：https://www.luogu.com.cn/problem/P3690
//
// 输入：第一行 n（最大 10^5）、m（最大 3*10^5）；后面 n 行，每行一个权值；再后面 m 行，每行一个操作
// 输出：每个 0 操作，打印一行答案
// 样例输入：
// 3 3
// 1
// 2
// 3
// 1 1 2
// 0 1 2
// 0 1 1
// 样例输出：
// 3
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int ch[N][2];  // 辅助树里的左孩子、右孩子，0 表示没有
int fa[N];     // 父亲是第几个点。辅助树最上面的点，记的是上面那条链里和它连着的点
bool rev[N];   // 懒标记：自己已经翻好了，两个孩子还欠着翻一次
int val[N];    // 点的权值
int sum[N];    // 以 x 为头的这棵辅助树里，权值的异或和
int stk[N];    // 提之前，用来从上往下放标记

void up(int x) { sum[x] = sum[ch[x][0]] ^ val[x] ^ sum[ch[x][1]]; }

// 整棵翻过来：左右孩子马上换好，下面的先欠着
void flip(int x) {
    swap(ch[x][0], ch[x][1]);
    rev[x] = !rev[x];
}

// 欠着的，现在让两个孩子去翻
void down(int x) {
    if (!rev[x]) return;
    flip(ch[x][0]);
    flip(ch[x][1]);
    rev[x] = false;
}

// x 是父亲的左孩子（0），还是右孩子（1）
int side(int x) { return ch[fa[x]][1] == x; }

// x 是不是一棵辅助树最上面的点：它记着父亲，父亲的两个孩子里却没有它
bool isTop(int x) { return ch[fa[x]][0] != x && ch[fa[x]][1] != x; }

// 把 x 挂到 f 的下面，k 说的是左边还是右边。f 记孩子，x 记父亲
void attach(int f, int k, int x) {
    ch[f][k] = x;
    if (x) fa[x] = f;
}

// x 升一层，它的父亲 f 降一层。和第 96 章的 Splay 比，只多了一个判断
void rotate(int x) {
    int f = fa[x], g = fa[f], k = side(x);
    if (!isTop(f)) ch[g][side(f)] = x;  // f 是最上面的点时，g 不认它，也就不能认 x
    fa[x] = g;                          // x 不管怎样都要记着 g：辅助树之间就靠这个连着
    attach(f, k, ch[x][!k]);
    attach(x, !k, f);
    up(f);  // f 现在在下面，要先算
    up(x);
}

// 提：把 x 一直往上升，升到它这棵辅助树的最上面
void splay(int x) {
    int y = x, top = 0;
    stk[top++] = y;
    while (!isTop(y)) stk[top++] = y = fa[y];  // 从 x 到最上面，路上有谁，都记下来
    while (top) down(stk[--top]);              // 再从上往下，把欠着的都还掉。还完才能转
    while (!isTop(x)) {
        int f = fa[x];
        if (!isTop(f)) rotate(side(x) == side(f) ? f : x);  // 一条直线，父亲先升；拐了弯，自己先升
        rotate(x);
    }
}

// 打通：从根到 x 的这条路，变成一条实链。x 下面原来接着的，断开
void access(int x) {
    for (int y = 0; x; y = x, x = fa[x]) {
        splay(x);
        ch[x][1] = y;  // 右边是比 x 深的点。不要原来的了，换成刚才做好的那一段
        up(x);
    }
}

// 换根：让 x 当它这棵树的根
void makeRoot(int x) {
    access(x);
    splay(x);
    flip(x);  // 这条链上下倒过来，x 就从最深的变成最浅的
}

// 找根：x 这棵树的根是谁
int findRoot(int x) {
    access(x);
    splay(x);
    while (ch[x][0]) down(x = ch[x][0]);  // 根最浅，所以在最左边
    splay(x);                             // 走下来多深都要提一次，下次就近了
    return x;
}

// 取路：x 到 y 的这条路，正好是一条实链，y 在最上面。所以 sum[y] 就是整条路的
void split(int x, int y) {
    makeRoot(x);
    access(y);
    splay(y);
}

void link(int x, int y) {
    makeRoot(x);
    if (findRoot(y) != x) fa[x] = y;  // y 的根不是 x，就是两棵树，可以接：x 记 y 当父亲，y 不认它
}

void cut(int x, int y) {
    split(x, y);
    if (ch[y][0] != x || ch[x][1]) return;  // 这条链上只有 x、y 两个点，才说明它们直接连着
    ch[y][0] = fa[x] = 0;
    up(y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> val[i];
        sum[i] = val[i];
    }
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 0) {
            split(x, y);
            cout << sum[y] << "\n";
        } else if (op == 1) {
            link(x, y);
        } else if (op == 2) {
            cut(x, y);
        } else {
            splay(x);  // 先提到最上面再改，这样只有它自己的 sum 要重算
            val[x] = y;
            up(x);
        }
    }
    return 0;
}
