// n 个洞穴，开始一条通道也没有，随便什么时候，两个洞穴之间最多只有一条路。一共 3 种操作
// Connect u v：出现了一条通道（保证原来没有）
// Destroy u v：这条通道没了（保证原来有）
// Query u v：u、v 现在通不通
// 对应原库：class201/Code03_CaveSurvey1.java、class201/Code03_CaveSurvey2.java
// 测试链接：https://www.luogu.com.cn/problem/P2147
//
// 输入：第一行 n（最大 10^4）、m（最大 2*10^5）；后面 m 行，每行一个操作
// 输出：每个 Query，打印一行 Yes 或者 No
// 样例输入：
// 3 5
// Connect 1 2
// Connect 3 1
// Query 2 3
// Destroy 1 3
// Query 2 3
// 样例输出：
// Yes
// No

#include <bits/stdc++.h>
using namespace std;

const int N = 10005;

int ch[N][2], fa[N], stk[N];  // 只问通不通，不用记权值，所以也没有 up
bool rev[N];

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
        ch[x][1] = y;
    }
}

void makeRoot(int x) {
    access(x);
    splay(x);
    flip(x);
}

int findRoot(int x) {
    access(x);
    splay(x);
    while (ch[x][0]) down(x = ch[x][0]);
    splay(x);
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    while (m--) {
        string op;
        int u, v;
        cin >> op >> u >> v;
        if (op[0] == 'C') {
            makeRoot(u);
            fa[u] = v;  // 题目保证连上去也没有环，不用先看通不通
        } else if (op[0] == 'D') {
            makeRoot(u);
            access(v);
            splay(v);
            ch[v][0] = fa[u] = 0;  // 题目保证有这条边，所以链上只有 u、v 两个点，直接断
        } else {
            cout << (findRoot(u) == findRoot(v) ? "Yes" : "No") << "\n";  // 根一样，就是一棵树
        }
    }
    return 0;
}
