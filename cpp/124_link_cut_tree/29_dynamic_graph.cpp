// n 个点，开始没有边。一共 3 种操作
// 1 u v：连上 u、v
// 2 u v：u、v 之间的割边有几条：从 u 到 v，不管怎么走都要经过的边。不通打印 -1
// 3 u v：u、v 之间的割点有几个：从 u 到 v，不管怎么走都要经过的点，u、v 自己也算。不通打印 -1
// 对应原库：class204/Code08_DynamicGraph1.java、class204/Code08_DynamicGraph2.java
// 测试链接：https://www.luogu.com.cn/problem/P5489
//
// 输入：第一行 n（最大 10^5）、q（最大 3*10^5）；后面 q 行，每行一个操作
//       给出来的 u、v，要先异或上一个不是 -1 的答案（开始是 0），才是真的
// 输出：每个 2、3 操作，打印一行答案
// 样例输入：
// 5 10
// 1 1 2
// 1 2 3
// 2 1 3
// 3 0 1
// 1 3 1
// 1 1 6
// 2 3 7
// 1 6 7
// 1 7 1
// 3 3 6
// 样例输出：
// 2
// 2
// -1
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 400005;

int n, q;
int dsu[N];  // 并查集：只管通不通

int find(int x) {
    while (dsu[x] != x) x = dsu[x] = dsu[dsu[x]];
    return x;
}

// 两片森林放在一套数组里，编号不重复就行：
// 数割边的：1～n 是原来的点，另外每条边一个点，还是割边就是 1
// 数割点的：n+1～2n 是原来的点，都是 1；另外每个点双一个方点，是 0
int tot;
int ch[N][2], fa[N], stk[N];
bool rev[N], zero[N];  // 懒标记：孩子还欠着翻一次；孩子还欠着全变成 0
int val[N], sum[N];

void up(int x) { sum[x] = sum[ch[x][0]] + val[x] + sum[ch[x][1]]; }

void flip(int x) {
    swap(ch[x][0], ch[x][1]);
    rev[x] = !rev[x];
}

void clear(int x) {
    val[x] = sum[x] = 0;
    zero[x] = true;
}

void down(int x) {
    int l = ch[x][0], r = ch[x][1];
    if (rev[x]) {
        flip(l);
        flip(r);
        rev[x] = false;
    }
    if (zero[x]) {
        clear(l);
        clear(r);
        zero[x] = false;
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

void addEdge(int x, int y) {
    if (find(x) != find(y)) {  // 还不通，这条边是割边
        dsu[find(x)] = find(y);
        int e = ++tot;
        val[e] = sum[e] = 1;
        makeRoot(x);
        fa[x] = e;
        fa[e] = y;
        makeRoot(n + x);
        fa[n + x] = n + y;
        return;
    }
    split(x, y);  // 有了一个环，x 到 y 的路上，所有的边都不再是割边
    clear(y);

    x += n, y += n;
    split(x, y);
    if (sum[y] <= 2) return;  // 只有 x、y 两个圆点：本来就在一个点双里，或者只是多了一条重边
    int s = ++tot;            // 路上所有的点，合成一个点双，都挂到新的方点下面
    vector<int> road = {y};
    for (int i = 0; i < (int)road.size(); i++)
        for (int z : ch[road[i]])
            if (z) road.push_back(z);
    for (int z : road) {
        ch[z][0] = ch[z][1] = 0;
        rev[z] = false;
        fa[z] = s;
        up(z);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    tot = 2 * n;
    for (int i = 1; i <= n; i++) {
        dsu[i] = i;
        val[n + i] = sum[n + i] = 1;
    }
    int last = 0;
    while (q--) {
        int op, x, y;
        cin >> op >> x >> y;
        x ^= last, y ^= last;
        if (op == 1) {
            addEdge(x, y);
            continue;
        }
        int ans = -1;
        if (find(x) == find(y)) {
            if (op == 3) x += n, y += n;  // 换到数割点的那一片
            split(x, y);
            ans = last = sum[y];
        }
        cout << ans << "\n";
    }
    return 0;
}
