// 一棵 n 个点的树，每个点有一种颜色，一共 2 种操作
// C a b c：a 到 b 的路上，每个点都染成颜色 c
// Q a b：a 到 b 的路上有几段颜色（挨着的、一样的颜色算一段，112221 是 3 段）
// 第 102 章的题目 5 用树链剖分做过，这里用 LCT 来做
// 对应原库：class202/Code02_Coloring1.java、class202/Code02_Coloring2.java
// 测试链接：https://www.luogu.com.cn/problem/P2486
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数，每个点的颜色（最大 10^9）
//       后面 n-1 行，每行一条边；再后面 m 行，每行一个操作
// 输出：每个 Q，打印一行答案
// 样例输入：
// 6 5
// 2 2 1 2 1 1
// 1 2
// 1 3
// 2 4
// 2 5
// 2 6
// Q 3 5
// C 2 1 1
// Q 3 5
// C 5 1 2
// Q 3 5
// 样例输出：
// 3
// 1
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int ch[N][2], fa[N], stk[N];
bool rev[N];
int col[N];                // 每个点的颜色
int lc[N], rc[N], cnt[N];  // 以 x 为头的这一段：最左边的颜色、最右边的颜色、一共几段
int to[N];                 // 懒标记：两个孩子都要染成什么颜色，0 表示没有欠

void up(int x) {
    int l = ch[x][0], r = ch[x][1];
    lc[x] = l ? lc[l] : col[x];
    rc[x] = r ? rc[r] : col[x];
    cnt[x] = cnt[l] + 1 + cnt[r];
    if (l && rc[l] == col[x]) cnt[x]--;  // 左边最后一个和自己一样，是同一段，多数了一次
    if (r && lc[r] == col[x]) cnt[x]--;
}

// 翻过来以后，最左边的颜色和最右边的颜色也要换
void flip(int x) {
    swap(ch[x][0], ch[x][1]);
    swap(lc[x], rc[x]);
    rev[x] = !rev[x];
}

void paint(int x, int c) {
    if (!x) return;  // 0 表示没有点，它的 cnt 要一直是 0
    col[x] = lc[x] = rc[x] = to[x] = c;
    cnt[x] = 1;
}

void down(int x) {
    int l = ch[x][0], r = ch[x][1];
    if (rev[x]) {
        flip(l);
        flip(r);
        rev[x] = false;
    }
    if (to[x]) {
        paint(l, to[x]);
        paint(r, to[x]);
        to[x] = 0;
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
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> col[i];
        up(i);
    }
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        makeRoot(u);
        fa[u] = v;
    }
    while (m--) {
        char op;
        int a, b, c;
        cin >> op >> a >> b;
        split(a, b);
        if (op == 'C') {
            cin >> c;
            paint(b, c);
        } else {
            cout << cnt[b] << "\n";
        }
    }
    return 0;
}
