// n 个点，开始没有边，一条一条地加，一直是一片森林。一共 2 种操作
// A x y：连上 x、y（保证原来不通）
// Q x y：有几对点，它们之间的路要经过 x–y 这条边（保证有这条边）
// 第 106 章的题目 4 用线段树分治离线做过，这里来一个问题就答一个
// 对应原库：class204/Code01_GreatIntegration1.java、class204/Code01_GreatIntegration2.java
// 测试链接：https://www.luogu.com.cn/problem/P4219
//
// 输入：第一行 n、q（最大都是 10^5）；后面 q 行，每行一个操作
// 输出：每个 Q，打印一行答案
// 样例输入：
// 8 6
// A 2 3
// A 3 4
// A 3 8
// A 8 7
// A 6 5
// Q 3 8
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int ch[N][2], fa[N], stk[N];
bool rev[N];
int vir[N];  // 虚着挂在 x 下面的那些，一共有几个点
int sz[N];   // 以 x 为头的这棵辅助树里的点，连同虚着挂在它们下面的，一共有几个

void up(int x) { sz[x] = sz[ch[x][0]] + 1 + vir[x] + sz[ch[x][1]]; }

void flip(int x) {
    swap(ch[x][0], ch[x][1]);
    rev[x] = !rev[x];
}

void down(int x) {
    if (!rev[x]) return;
    flip(ch[x][0]);
    flip(ch[x][1]);
    rev[x] = false;
}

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
    up(f);
    up(x);
}

void splay(int x) {
    int y = x, top = 0;
    stk[top++] = y;
    while (!isTop(y)) stk[top++] = y = fa[y];
    while (top) down(stk[--top]);
    while (!isTop(x)) {
        int f = fa[x];
        if (!isTop(f)) rotate(side(x) == side(f) ? f : x);
        rotate(x);
    }
}

void access(int x) {
    for (int y = 0; x; y = x, x = fa[x]) {
        splay(x);
        vir[x] += sz[ch[x][1]] - sz[y];  // 右边断开，变成虚着挂的；y 接上，不再是虚着挂的
        ch[x][1] = y;
        up(x);
    }
}

void makeRoot(int x) {
    access(x);
    splay(x);
    flip(x);
}

void split(int x, int y) {
    makeRoot(x);
    access(y);
    splay(y);
}

// x、y 现在不通，接上
void link(int x, int y) {
    makeRoot(x);
    access(y);
    splay(y);  // y 也要提到最上面，这样多了一个虚着挂的，只用改它自己
    fa[x] = y;
    vir[y] += sz[x];
    up(y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; i++) sz[i] = 1;
    while (q--) {
        char op;
        int x, y;
        cin >> op >> x >> y;
        if (op == 'A') {
            link(x, y);
        } else {
            split(x, y);  // y 在最上面，sz[y] 是整棵树；左边只有 x，sz[x] 是边的这一头
            cout << 1LL * sz[x] * (sz[y] - sz[x]) << "\n";
        }
    }
    return 0;
}
