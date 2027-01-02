// 一棵 n 个点的树，每个点的权值开始都是 1，一共 4 种操作
// + u v c：u 到 v 的路上，每个点都加 c
// - a b c d：断开 a、b 之间的边，再连上 c、d（保证连完还是一棵树）
// * u v c：u 到 v 的路上，每个点都乘 c
// / u v：u 到 v 的路上，权值一共是多少，对 51061 取模
// 对应原库：class202/Code01_DynamicAddMul1.java、class202/Code01_DynamicAddMul2.java
// 测试链接：https://www.luogu.com.cn/problem/P1501
//
// 输入：第一行 n、q（最大都是 10^5）；后面 n-1 行，每行一条边；再后面 q 行，每行一个操作（c 最大 10^4）
// 输出：每个 / 操作，打印一行答案
// 样例输入：
// 3 2
// 1 2
// 2 3
// * 1 3 4
// / 1 1
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005, MOD = 51061;  // 两个小于 MOD 的数乘起来，int 就放不下了，所以都用 long long

int ch[N][2], fa[N], stk[N];
bool rev[N];
ll val[N], sum[N], sz[N];  // 权值；以 x 为头的这棵辅助树里，权值的和、有几个点
ll mul[N], add[N];         // 懒标记：孩子还欠着，先乘 mul，再加 add

void up(int x) {
    int l = ch[x][0], r = ch[x][1];
    sum[x] = (sum[l] + val[x] + sum[r]) % MOD;
    sz[x] = sz[l] + 1 + sz[r];
}

void flip(int x) {
    swap(ch[x][0], ch[x][1]);
    rev[x] = !rev[x];
}

// 整棵辅助树里，每个点都先乘 m，再加 a。自己马上算好，下面的先欠着
void lazy(int x, ll m, ll a) {
    val[x] = (val[x] * m + a) % MOD;
    sum[x] = (sum[x] * m + a * sz[x]) % MOD;
    mul[x] = mul[x] * m % MOD;
    add[x] = (add[x] * m + a) % MOD;  // 以前欠着要加的，现在也要乘 m
}

void down(int x) {
    int l = ch[x][0], r = ch[x][1];
    if (rev[x]) {
        flip(l);
        flip(r);
        rev[x] = false;
    }
    if (mul[x] != 1 || add[x] != 0) {
        lazy(l, mul[x], add[x]);
        lazy(r, mul[x], add[x]);
        mul[x] = 1, add[x] = 0;
    }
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; i++) val[i] = sum[i] = sz[i] = mul[i] = 1;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        makeRoot(u);
        fa[u] = v;
    }
    while (q--) {
        char op;
        int u, v, c, d;
        cin >> op >> u >> v;
        split(u, v);  // 4 种操作，都要先把 u 到 v 的路取出来
        if (op == '+') {
            cin >> c;
            lazy(v, 1, c);
        } else if (op == '*') {
            cin >> c;
            lazy(v, c, 0);
        } else if (op == '/') {
            cout << sum[v] << "\n";
        } else {
            ch[v][0] = fa[u] = 0;  // 保证有这条边，链上只有 u、v 两个点，直接断
            up(v);
            cin >> c >> d;
            makeRoot(c);
            fa[c] = d;
        }
    }
    return 0;
}
