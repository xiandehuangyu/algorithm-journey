// 有 n 本书排成一排，编号 1～n。一共 5 种操作：
// Top s：把编号 s 的书放到最前面
// Bottom s：把编号 s 的书放到最后面
// Insert s t：t 是 -1、0、1。编号 s 的书前面有几本，操作以后就多 t 本
// Ask s：编号 s 的书，前面有几本
// Query s：第 s 本是几号
// 对应原库：class153/Code04_Bookcase1.java、class153/Code04_Bookcase2.java
// 测试链接：https://www.luogu.com.cn/problem/P2596
//
// 输入：第一行 n m（最大 8 × 10^4）。第二行 n 个数，从前往后是几号。后面 m 行，每行一个操作
// 输出：每个 Ask 和 Query，打印一行
// 样例输入：
// 10 10
// 1 3 2 7 5 8 10 4 9 6
// Query 3
// Top 5
// Ask 6
// Bottom 3
// Ask 3
// Top 6
// Insert 4 -1
// Query 5
// Query 2
// Ask 2
// 样例输出：
// 2
// 9
// 9
// 7
// 5
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 80005;

// 编号 s 的书，就放在第 s 个点。前后各多放一个点，是 n + 1 和 n + 2
int ch[N][2];  // ch[i][0]：左孩子，ch[i][1]：右孩子，0 表示没有
int fa[N];     // 父亲是第几个点。最上面的点，父亲是 0
int sz[N];     // 以 i 为头的这棵树，一共有几个点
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

// 从前往后第 k 个，是哪个点
int find(int k) {
    int i = root;
    while (true) {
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

// range 以后，把那一段换成 x 这棵树。x 是 0，就是拿掉
void put(int x) {
    int j = ch[root][1];
    attach(j, 0, x);
    up(j);
    up(root);
}

// 编号 s 的书，是第几本。最前面多放的那个点也在它的左边，所以左边有几个点，就是第几本
int where(int s) {
    splay(s, 0);
    return sz[ch[s][0]];
}

// 编号 s 的书，放到第 to 本的位置
void moveTo(int s, int to) {
    int p = where(s);
    range(p, p);        // 这一段里，只有 s 自己
    put(0);             // 拿出来
    range(to, to - 1);  // 第 to - 1 本和第 to 本中间，是空的
    put(s);             // 放进去
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    up(root = n + 1);
    for (int i = 1; i <= n + 1; i++) {  // 直接连成一条链
        int s = n + 2;
        if (i <= n) cin >> s;
        attach(s, 0, root);
        up(s);
        root = s;
    }
    while (m--) {
        string op;
        int s, t;
        cin >> op >> s;
        if (op == "Top") {
            moveTo(s, 1);
        } else if (op == "Bottom") {
            moveTo(s, n);
        } else if (op == "Insert") {
            cin >> t;
            moveTo(s, where(s) + t);
        } else if (op == "Ask") {
            cout << where(s) - 1 << "\n";
        } else {
            splay(find(s + 1), 0);
            cout << root << "\n";
        }
    }
    return 0;
}
