// 公司里一开始没有人，工资不能低于 low。一共 4 种操作：
// I x：来了一个人，工资是 x。比 low 还低，就不要，也不算走的人
// A x：每个人的工资都加 x
// S x：每个人的工资都减 x。减完比 low 低的，马上就走
// F x：第 x 多的工资是多少，没有这么多人就打印 -1
// 最后再打印，一共走了几个人
// 对应原库：class153/Code02_FrustratedCashier1.java、class153/Code02_FrustratedCashier2.java
// 测试链接：https://www.luogu.com.cn/problem/P1486
//
// 输入：第一行 n low（n 最大 3 × 10^5，low 最大 10^9）。后面 n 行，每行一个字母和一个数
//       I 和 F 都不超过 10^5 次，A 和 S 一共不超过 100 次
// 输出：每个 F，打印一行。最后一行，打印走了几个人
// 样例输入：
// 9 10
// I 60
// I 70
// S 50
// F 2
// I 30
// S 15
// A 5
// F 1
// F 2
// 样例输出：
// 10
// 20
// -1
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 300005;

int key[N];    // 存的是：工资 - add
int ch[N][2];  // ch[i][0]：左孩子，ch[i][1]：右孩子，0 表示没有
int fa[N];     // 父亲是第几个点。最上面的点，父亲是 0
int sz[N];     // 以 i 为头的这棵树，一共有几个点
int root, tot;
int add;  // 每个人都要加上的数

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

// 提：把 i 一直往上升，升到最上面
void splay(int i) {
    while (fa[i]) {
        int f = fa[i];
        if (fa[f]) {                            // 上面还有两层，一次升两层
            if (side(i) == side(f)) rotate(f);  // 三个点在一条直线上：父亲先升
            else rotate(i);                     // 拐了一个弯：自己先升
        }
        rotate(i);
    }
    root = i;
}

void insert(int x) {
    int i = root, f = 0;
    while (i) {
        f = i;
        i = ch[i][key[i] <= x];  // 不比 x 大，往右走；比 x 大，往左走
    }
    i = ++tot;
    key[i] = x;
    sz[i] = 1;
    attach(f, key[f] <= x, i);
    splay(i);  // 路上每个点的 sz 都要加 1。不用自己加，提的时候会重新算
}

// 从小到大第 k 个，是哪个点。只找，不提
int find(int k) {
    int i = root;
    while (true) {
        int s = sz[ch[i][0]] + 1;  // 在 i 这棵树里，i 自己是第 s 个
        if (k == s) return i;
        if (k < s) i = ch[i][0];
        else k -= s, i = ch[i][1];
    }
}

// 存的数比 x 小的，全部拿掉
void removeLess(int x) {
    int i = root, j = 0;  // j：留下来的里面，最小的那个
    while (i) {
        if (key[i] >= x) j = i, i = ch[i][0];
        else i = ch[i][1];
    }
    if (!j) {
        root = 0;  // 一个都不留
        return;
    }
    splay(j);
    ch[j][0] = 0;  // 比它小的，都在它的左边，整棵不要了
    up(j);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, low, come = 0;  // come：一共收了几个人
    cin >> n >> low;
    while (n--) {
        char op;
        int x;
        cin >> op >> x;
        if (op == 'I') {
            if (x >= low) insert(x - add), come++;
        } else if (op == 'A') {
            add += x;
        } else if (op == 'S') {
            add -= x;
            removeLess(low - add);  // 工资比 low 小，就是存的数比 low - add 小
        } else if (x > sz[root]) {
            cout << "-1\n";
        } else {
            splay(find(sz[root] - x + 1));  // 第 x 多的，从小到大是第 sz - x + 1 个
            cout << key[root] + add << "\n";
        }
    }
    cout << come - sz[root] << "\n";
    return 0;
}
