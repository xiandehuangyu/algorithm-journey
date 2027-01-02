// n 个弹力装置排成一排，编号 0～n-1。羊到了第 i 个装置，会往后弹 k[i] 步。后面没有装置了，就是弹飞了
// 1 j：从第 j 个装置出发，弹几次会飞出去
// 2 j k：第 j 个装置的弹力改成 k
// 对应原库：class201/Code06_Bounce1.java、class201/Code06_Bounce2.java
// 测试链接：https://www.luogu.com.cn/problem/P3203
//
// 输入：第一行 n（最大 2*10^5）；第二行 n 个弹力；第三行 m（最大 10^5）；后面 m 行，每行一个操作
// 输出：每个 1 操作，打印一行答案
// 样例输入：
// 4
// 1 2 1 1
// 3
// 1 1
// 2 1 1
// 1 1
// 样例输出：
// 2
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

// 第 i 个装置的父亲，就是它弹过去的那一个。弹出去的，父亲都是 n + 1 号点，它当根
// 方向是定死的，不用换根，所以和题目 2 一样，没有翻的标记
int ch[N][2], fa[N];
int sz[N];  // 以 x 为头的这棵辅助树里，有几个点

void up(int x) { sz[x] = sz[ch[x][0]] + 1 + sz[ch[x][1]]; }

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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n;
    for (int i = 1; i <= n; i++) {  // 编号都加 1，因为 0 表示没有
        int k;
        cin >> k;
        fa[i] = min(i + k, n + 1);  // 开始每个点自己是一条链，只记父亲就行，不用一条一条 link
        sz[i] = 1;
    }
    sz[n + 1] = 1;
    cin >> m;
    while (m--) {
        int op, x, k;
        cin >> op >> x;
        x++;
        access(x);
        splay(x);
        if (op == 1) {
            cout << sz[x] - 1 << "\n";  // 路上有几个点，减 1 就是几条边，也就是弹几次
        } else {
            cin >> k;
            fa[ch[x][0]] = 0;  // 左边是 x 所有的祖先，整个断开
            ch[x][0] = 0;
            up(x);
            fa[x] = min(x + k, n + 1);  // 换一个父亲
        }
    }
    return 0;
}
