// n 个星球，开始有 m 条隧道，后面再一条一条地加 p 条
// 两个星球之间，要是有两条路，一条隧道也不共用，它们就在一个联盟里
// 每加一条，就问这条隧道连着的两个星球，在不在一个联盟里。在，就打印这个联盟有几个星球；不在，就打印 No
// 对应原库：class202/Code05_Alliance1.java、class202/Code05_Alliance2.java
// 测试链接：https://www.luogu.com.cn/problem/P10657
//
// 输入：第一行 n、m、p（最大都是 2*10^5）；后面 m 行，开始就有的隧道；再后面 p 行，按顺序加的隧道
// 输出：p 行，每加一条打印一行
// 样例输入：
// 5 3 4
// 1 2
// 4 3
// 4 5
// 2 3
// 1 3
// 4 5
// 2 4
// 样例输出：
// No
// 3
// 2
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

// 并查集：一个联盟缩成一个点，dsu 找的是它的代表
int dsu[N], cnt[N];  // cnt[x]：代表 x 的这个联盟，有几个星球

int find(int x) {
    while (dsu[x] != x) x = dsu[x] = dsu[dsu[x]];
    return x;
}

// LCT 里只有代表。别的点已经并掉了，不再用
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
        fa[x] = find(fa[x]);  // 上面那个点可能已经并掉了，换成它的代表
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

// 以 x 为头的这棵辅助树里，所有点都并到 r 里去
void merge(int x, int r) {
    if (!x) return;
    dsu[x] = r;
    cnt[r] += cnt[x];
    merge(ch[x][0], r);
    merge(ch[x][1], r);
}

// 加一条边。返回 x、y 所在的联盟有几个点，不在一个联盟里就返回 0
int addEdge(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return cnt[x];
    makeRoot(x);
    if (findRoot(y) != x) {  // 还不通，只是接上，没有环
        fa[x] = y;
        return 0;
    }
    merge(ch[x][1], x);  // 通了，有了一个环。x 在最上面，右边就是路上别的点，都并给 x
    ch[x][1] = 0;
    return cnt[x];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, p;
    cin >> n >> m >> p;
    for (int i = 1; i <= n; i++) dsu[i] = i, cnt[i] = 1;
    for (int i = 1; i <= m + p; i++) {
        int x, y;
        cin >> x >> y;
        int k = addEdge(x, y);
        if (i <= m) continue;
        if (k) cout << k << "\n";
        else cout << "No\n";
    }
    return 0;
}
