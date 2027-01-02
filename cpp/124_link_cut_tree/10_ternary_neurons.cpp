// n 个细胞连成一棵树，1 号是根。每个细胞有 3 个输入，每个输入是另一个细胞，或者是外面来的信号（0 或者 1）
// 3 个输入里，1 多就往上输出 1，0 多就往上输出 0
// 每次有一个外面的信号变了（0 变 1，1 变 0），问根现在输出什么
// 对应原库：class202/Code03_TrigeminalTree1.java、class202/Code03_TrigeminalTree2.java
// 测试链接：https://www.luogu.com.cn/problem/P4332
//
// 输入：第一行 n（最大 5*10^5）；后面 n 行，第 i 行是细胞 i 的 3 个输入：1～n 是细胞，n+1～3n+1 是外面的信号
//       再一行 2n+1 个数，每个信号开始是 0 还是 1；再一行 q（最大 5*10^5）；后面 q 行，每行是哪个信号变了
// 输出：q 行，每次变完以后根的输出
// 样例输入：
// 3
// 2 3 4
// 5 6 7
// 8 9 10
// 0 0 0 0 1 1 1
// 5
// 4
// 4
// 5
// 6
// 8
// 样例输出：
// 1
// 0
// 0
// 1
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;

int n, q;
int kid[N][3], pa[N * 3];  // 每个细胞的 3 个输入；每个细胞、每个信号，输出给谁
int sig[N * 3];            // 外面的信号，现在是 0 还是 1
int cnt[N];                // 细胞 x 的 3 个输入里，有几个 1。大于等于 2，就输出 1

// 根是定死的，所以没有翻的标记
int ch[N][2], fa[N], stk[N];
int no1[N], no2[N];  // 以 x 为头的这一段里，最深的、cnt 不是 1 的点；最深的、cnt 不是 2 的点。没有就是 0
bool tag[N];         // 懒标记：两个孩子欠着换一次（1 换成 2，2 换成 1）

void up(int x) {
    int l = ch[x][0], r = ch[x][1];  // 右边的更深，所以先看右边，再看自己，最后看左边
    no1[x] = no1[r] ? no1[r] : cnt[x] != 1 ? x : no1[l];
    no2[x] = no2[r] ? no2[r] : cnt[x] != 2 ? x : no2[l];
}

// 这一段的 cnt 全是 1，要全变成 2；或者全是 2，要全变成 1。别的时候不能用
void turn(int x) {
    cnt[x] = 3 - cnt[x];
    swap(no1[x], no2[x]);  // 原来没有"不是 1 的"，换完就没有"不是 2 的"
    tag[x] = !tag[x];
}

void down(int x) {
    if (!tag[x]) return;
    turn(ch[x][0]);
    turn(ch[x][1]);
    tag[x] = false;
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        for (int &x : kid[i]) {
            cin >> x;
            pa[x] = i;
            if (x <= n) fa[x] = i;  // 开始每个细胞自己是一条链
        }
    }
    for (int i = n + 1; i <= 3 * n + 1; i++) {
        cin >> sig[i];
        cnt[pa[i]] += sig[i];
    }
    vector<int> order = {1};  // 从根开始一层一层排好，倒着算，孩子就都在父亲前面算完
    for (int i = 0; i < n; i++)
        for (int x : kid[order[i]])
            if (x <= n) order.push_back(x);
    for (int i = n - 1; i >= 0; i--) {
        int x = order[i];
        cnt[pa[x]] += cnt[x] >= 2;
        up(x);
    }
    int out = cnt[1] >= 2;
    cin >> q;
    while (q--) {
        int s;
        cin >> s;
        sig[s] ^= 1;
        int x = pa[s];
        access(x);
        splay(x);                          // 根到 x 的路，都在这棵辅助树里
        int z = sig[s] ? no1[x] : no2[x];  // 变成 1：往上走，cnt 是 1 的都会跟着变，到第一个不是 1 的停下
        if (z) {
            splay(z);
            turn(ch[z][1]);             // z 下面的，全都跟着变
            cnt[z] += sig[s] ? 1 : -1;  // z 自己只多一个 1（或者少一个），它的输出不变
            up(z);
        } else {
            turn(x);  // 一路变到了根
            out ^= 1;
        }
        cout << out << "\n";
    }
    return 0;
}
