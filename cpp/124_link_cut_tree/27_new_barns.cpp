// 开始一个点也没有。一共 2 种操作
// B p：新建一个点，编号接着往下排，连到 p 上；p 是 -1 就谁也不连
// Q k：k 所在的树里，离 k 最远的点有多远（隔几条边）
// 第 75 章练习里用倍增做过，这里用 LCT 来量距离
// 对应原库：class204/Code06_NewBarns1.java、class204/Code06_NewBarns2.java
// 测试链接：https://www.luogu.com.cn/problem/P4271
//
// 输入：第一行 q（最大 10^5）；后面 q 行，每行一个操作
// 输出：每个 Q，打印一行答案
// 样例输入：
// 7
// B -1
// Q 1
// B 1
// B 2
// Q 3
// B 2
// Q 2
// 样例输出：
// 0
// 2
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int ch[N][2], fa[N], stk[N];
bool rev[N];
int sz[N];  // 以 x 为头的这棵辅助树里，有几个点

void up(int x) { sz[x] = sz[ch[x][0]] + 1 + sz[ch[x][1]]; }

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

int dist(int x, int y) {
    split(x, y);
    return sz[y] - 1;  // 路上有几个点，减 1 就是几条边
}

int tree[N];             // 每个点在第几棵树里
int a[N], b[N], len[N];  // 第 t 棵树的直径：两头是谁，有多长

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q, n = 0, cnt = 0;  // 现在有几个点、几棵树
    cin >> q;
    while (q--) {
        char op;
        int x;
        cin >> op >> x;
        if (op == 'Q') {
            int t = tree[x];
            cout << max(dist(x, a[t]), dist(x, b[t])) << "\n";  // 离谁最远，都是直径两头中的一个
            continue;
        }
        n++;
        sz[n] = 1;
        if (x == -1) {
            int t = tree[n] = ++cnt;
            a[t] = b[t] = n;
            continue;
        }
        fa[n] = x;  // 新点自己就是一棵树，直接挂上去
        int t = tree[n] = tree[x];
        int da = dist(n, a[t]), db = dist(n, b[t]);
        if (max(da, db) <= len[t]) continue;
        if (da > db) b[t] = n, len[t] = da;  // 直径要变，也只是有一头换成新点
        else a[t] = n, len[t] = db;
    }
    return 0;
}
