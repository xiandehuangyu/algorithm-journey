// n 个地点，每个地点有一些刷卡机，开始一条跑道也没有。一共 3 种操作
// 1 a b：a、b 之间修一条跑道
// 2 a b：a 地点的刷卡机变成 b 台
// 3 a b：给每条跑道定一个方向（只管这一次），从 a 跑到 b，最多能刷几次卡。每台只能刷一次。跑不到打印 -1
// 对应原库：class202/Code06_Running1.java、class202/Code06_Running2.java
// 测试链接：https://www.luogu.com.cn/problem/P10658
//
// 输入：第一行 n（最大 1.5*10^5）、m（最大 5n）；第二行 n 个数，每个地点有几台；后面 m 行，每行一个操作
// 输出：每个 3 操作，打印一行答案
// 样例输入：
// 9 31
// 10 20 30 40 50 60 70 80 90
// 3 1 2
// 1 1 3
// 1 1 2
// 1 8 9
// 1 2 4
// 1 2 5
// 1 4 6
// 1 4 7
// 3 1 8
// 3 8 8
// 1 8 9
// 3 8 8
// 3 7 5
// 3 7 3
// 1 4 1
// 3 7 5
// 3 7 3
// 1 5 7
// 3 6 5
// 3 3 6
// 1 2 4
// 1 5 5
// 3 3 6
// 2 8 180
// 3 8 8
// 2 9 190
// 3 9 9
// 2 5 150
// 3 3 6
// 2 1 210
// 3 3 6
// 样例输出：
// -1
// -1
// 80
// 170
// 180
// 170
// 190
// 170
// 250
// 280
// 280
// 270
// 370
// 380
// 580

#include <bits/stdc++.h>
using namespace std;

const int N = 150005;

int a[N];    // 每个地点有几台
int dsu[N];  // 并查集：在一个边双里的点，缩成一个点

int find(int x) {
    while (dsu[x] != x) x = dsu[x] = dsu[dsu[x]];
    return x;
}

int ch[N][2], fa[N], stk[N];
bool rev[N];
int val[N], sum[N];  // 代表 x 的这个边双，一共几台；以 x 为头的这棵辅助树里，一共几台

void up(int x) { sum[x] = sum[ch[x][0]] + val[x] + sum[ch[x][1]]; }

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
        fa[x] = find(fa[x]);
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

void merge(int x, int r) {
    if (!x) return;
    dsu[x] = r;
    val[r] += val[x];
    merge(ch[x][0], r);
    merge(ch[x][1], r);
}

void addEdge(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return;
    makeRoot(x);
    if (findRoot(y) != x) {
        fa[x] = y;
        return;
    }
    merge(ch[x][1], x);
    ch[x][1] = 0;
    up(x);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        dsu[i] = i;
        val[i] = sum[i] = a[i];
    }
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1) {
            addEdge(x, y);
        } else if (op == 2) {
            int r = find(x);
            splay(r);
            val[r] += y - a[x];  // 这个边双一共多了几台
            a[x] = y;
            up(r);
        } else {
            x = find(x), y = find(y);
            makeRoot(x);
            if (findRoot(y) != x) cout << "-1\n";
            else cout << sum[x] << "\n";  // 找完根，x 在最上面，这棵辅助树正好就是 x 到 y 的路
        }
    }
    return 0;
}
