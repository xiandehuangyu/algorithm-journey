// n 个部落连成一棵树，一共 3 种操作
// C p q：相邻的 p、q 开战了，中间的路走不了。这是第几场战争，按顺序编号
// U x：第 x 场战争结束了，那条路又能走了
// Q p q：从 p 能不能走到 q
// 对应原库：class201/Code04_Conflict1.java、class201/Code04_Conflict2.java
// 测试链接：https://www.luogu.com.cn/problem/P3950
//
// 输入：第一行 n、m（最大 3*10^5）；后面 n-1 行，每行一条边；再后面 m 行，每行一个操作
// 输出：每个 Q，打印一行 Yes 或者 No
// 样例输入：
// 5 9
// 1 2
// 2 3
// 3 4
// 4 5
// Q 1 4
// C 2 1
// C 4 3
// Q 3 1
// Q 1 5
// U 1
// U 2
// C 4 3
// Q 3 4
// 样例输出：
// Yes
// No
// No
// No

#include <bits/stdc++.h>
using namespace std;

const int N = 300005;

int ch[N][2], fa[N], stk[N];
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

// 连的时候保证没有环，断的时候保证有这条边，所以都不用判断
void link(int x, int y) {
    makeRoot(x);
    fa[x] = y;
}

void cut(int x, int y) {
    makeRoot(x);
    access(y);
    splay(y);
    ch[y][0] = fa[x] = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i < n; i++) {
        int p, q;
        cin >> p >> q;
        link(p, q);
    }
    vector<pair<int, int>> war = {{0, 0}};  // 第 i 场战争断的是哪条边，结束的时候要接回去
    while (m--) {
        char op;
        int p, q;
        cin >> op >> p;
        if (op == 'U') {
            link(war[p].first, war[p].second);
            continue;
        }
        cin >> q;
        if (op == 'C') {
            cut(p, q);
            war.push_back({p, q});
        } else {
            cout << (findRoot(p) == findRoot(q) ? "Yes" : "No") << "\n";
        }
    }
    return 0;
}
