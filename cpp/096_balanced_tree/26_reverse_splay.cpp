// 题目和 19 一样：1～n 排成一排，每次把第 l 个到第 r 个倒过来。最后打印这一排数
// 这个文件用 Splay 来做：把第 l - 1 个提到最上面，第 r + 1 个提到它的下面，中间那一段就在一棵树里了
// 对应原库：class153/Code03_LiteraryTree1.java、class153/Code03_LiteraryTree2.java
// 测试链接：https://www.luogu.com.cn/problem/P3391
//
// 输入：第一行 n m（最大 10^5）。后面 m 行，每行 l r
// 输出：一行 n 个数
// 样例输入：
// 5 3
// 1 3
// 1 3
// 1 4
// 样例输出：
// 4 3 2 1 5

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int ch[N][2];  // ch[i][0]：左孩子，ch[i][1]：右孩子，0 表示没有
int fa[N];     // 父亲是第几个点。最上面的点，父亲是 0
int sz[N];     // 以 i 为头的这棵树，一共有几个点
bool rev[N];   // 懒标记：以 i 为头的这棵树，还欠着翻一次
int root;

void up(int i) { sz[i] = sz[ch[i][0]] + sz[ch[i][1]] + 1; }

// i 是父亲的左孩子（0），还是右孩子（1）
int side(int i) { return ch[fa[i]][1] == i; }

// 把 x 挂到 f 的下面，k 说的是左边还是右边。两头都要记：f 记孩子，x 记父亲
void attach(int f, int k, int x) {
    ch[f][k] = x;
    if (x) fa[x] = f;
}

// i 升一层，它的父亲 f 降一层。i 是左孩子就是右转，是右孩子就是左转，写在一起
void rotate(int i) {
    int f = fa[i], g = fa[f], k = side(i), kf = side(f);
    attach(f, k, ch[i][!k]);  // i 的另一边，让给 f
    attach(i, !k, f);         // f 降下来，当 i 的孩子
    attach(g, kf, i);         // i 站到 f 原来的位置。g 是 0 也没关系，0 号点的孩子没有人看
    up(f);                    // f 现在在下面，要先算
    up(i);
}

// 提：把 i 一直往上升，升到 goal 的下面为止。goal 是 0，就是升到最上面
void splay(int i, int goal) {
    while (fa[i] != goal) {
        int f = fa[i];
        if (fa[f] != goal) {                    // 上面还有两层，一次升两层
            if (side(i) == side(f)) rotate(f);  // 三个点在一条直线上：父亲先升
            else rotate(i);                     // 拐了一个弯：自己先升
        }
        rotate(i);
    }
    if (!goal) root = i;
}

// 欠着的，现在还：自己的左右孩子换过来，再让两个孩子各欠一次
void down(int i) {
    if (!rev[i]) return;
    swap(ch[i][0], ch[i][1]);
    rev[ch[i][0]] = !rev[ch[i][0]];
    rev[ch[i][1]] = !rev[ch[i][1]];
    rev[i] = false;
}

// 从前往后第 k 个，是哪个点
int find(int k) {
    int i = root;
    while (true) {
        down(i);  // 要看左右孩子了，先还。所以走完，这条路上都不欠了，后面提的时候不用再管
        int s = sz[ch[i][0]] + 1;
        if (k == s) return i;
        if (k < s) i = ch[i][0];
        else k -= s, i = ch[i][1];
    }
}

// 把第 l 个到第 r 个聚到一棵树里，返回这棵树的头
// 最前面多放了一个点，所以第 l - 1 个，是树里的第 l 个；第 r + 1 个，是树里的第 r + 2 个
int range(int l, int r) {
    splay(find(l), 0);
    splay(find(r + 2), root);
    return ch[ch[root][1]][0];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    // 前后各多放一个点，这样 l - 1 和 r + 1 总是有的。第 i 个点，放的数是 i - 1
    // 直接连成一条链。不用先建得很平：走一次，它就短一半
    for (int i = 1; i <= n + 2; i++) {
        attach(i, 0, i - 1);
        up(i);
    }
    root = n + 2;
    while (m--) {
        int l, r;
        cin >> l >> r;
        int i = range(l, r);
        rev[i] = !rev[i];
    }
    // 不用递归来打印：树可能有很多很多层。一个一个找，一个一个提
    for (int i = 1; i <= n; i++) {
        splay(find(i + 1), 0);
        cout << root - 1 << " ";
    }
    cout << "\n";
    return 0;
}
