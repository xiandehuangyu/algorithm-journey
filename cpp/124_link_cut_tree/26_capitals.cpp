// n 个点，开始没有边。一棵树的首都，是到别的点的距离加起来最小的点，也就是重心，有两个就取编号小的
// A x y：连上 x、y（保证原来不通）
// Q x：x 所在的树，首都是谁
// Xor：所有的树的首都，编号异或起来是多少
// 对应原库：class204/Code05_Capital1.java、class204/Code05_Capital2.java
// 测试链接：https://www.luogu.com.cn/problem/P4299
//
// 输入：第一行 n（最大 10^5）、m（最大 2*10^5）；后面 m 行，每行一个操作
// 输出：每个 Q、Xor，打印一行答案
// 样例输入：
// 10 10
// Xor
// Q 1
// A 10 1
// A 1 4
// Q 4
// Q 10
// A 7 6
// Xor
// Q 7
// Xor
// 样例输出：
// 11
// 1
// 1
// 1
// 2
// 6
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int dsu[N];  // 并查集：一棵树的代表，就是它的首都

int find(int x) {
    while (dsu[x] != x) x = dsu[x] = dsu[dsu[x]];
    return x;
}

int ch[N][2], fa[N], stk[N];
bool rev[N];
int vir[N], sz[N];  // 虚着挂在 x 下面的有几个点；以 x 为头的这棵辅助树，连同虚着挂的，有几个点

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

// a、b 是两个老的重心，已经连在一棵树里了。新的重心在它们中间的路上
int center(int a, int b) {
    split(a, b);
    int half = sz[b] / 2, ans = INT_MAX;
    int x = b, deep = b;
    int left = 0, right = 0;  // 走到 x 的时候，这棵小辅助树外面，左边、右边各有几个点
    while (x) {
        deep = x;
        down(x);
        int l = left + sz[ch[x][0]], r = right + sz[ch[x][1]];  // 去掉 x，两边各有几个点
        if (l <= half && r <= half) ans = min(ans, x);          // 是重心。可能有两个，都看一下
        if (l > r) right = r + 1 + vir[x], x = ch[x][0];        // 往点多的那边走，x 和它右边的都算到右边去
        else left = l + 1 + vir[x], x = ch[x][1];
    }
    splay(deep);  // 走了多深，就要提多深，不然下次还要走这么多步
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, all = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        dsu[i] = i;
        sz[i] = 1;
        all ^= i;
    }
    while (m--) {
        string op;
        int x, y;
        cin >> op;
        if (op == "A") {
            cin >> x >> y;
            link(x, y);
            int a = find(x), b = find(y), c = center(a, b);
            dsu[a] = dsu[b] = dsu[c] = c;
            all ^= a ^ b ^ c;  // 少了两个首都，多了一个
        } else if (op == "Q") {
            cin >> x;
            cout << find(x) << "\n";
        } else {
            cout << all << "\n";
        }
    }
    return 0;
}
