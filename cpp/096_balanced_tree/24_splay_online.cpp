// 题目和 02 一样：一开始有 n 个数，再做 m 次操作，每次的 x 要先异或上一次的答案
// 这个文件用 Splay 来做。树的部分和 22 一模一样，只是数组开大了，main 换了
// 对应原库：class153/FollowUp1.java、class153/FollowUp2.java
// 测试链接：https://www.luogu.com.cn/problem/P6136
//
// 输入：第一行 n m（n 最大 10^5，m 最大 10^6）。第二行 n 个数。后面 m 行，每行两个数 op x
// 输出：所有 3、4、5、6 操作的答案，全部异或起来是多少
// 样例输入：
// 6 7
// 1 1 4 5 1 4
// 2 1
// 1 9
// 4 1
// 5 8
// 3 13
// 6 7
// 1 4
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;

const int N = 1100005;  // 一开始的，加上后来的

int key[N];    // 第 i 个点放的数。每个数自己占一个点，一样的也不合在一起
int ch[N][2];  // ch[i][0]：左孩子，ch[i][1]：右孩子，0 表示没有
int fa[N];     // 父亲是第几个点。最上面的点，父亲是 0
int sz[N];     // 以 i 为头的这棵树，一共有几个点
int root, tot;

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

// 比 x 小的有几个，再加 1
int getRank(int x) {
    int i = root, c = 0, last = 0;
    while (i) {
        last = i;
        if (key[i] < x) {
            c += sz[ch[i][0]] + 1;
            i = ch[i][1];
        } else {
            i = ch[i][0];
        }
    }
    splay(last);  // 只是问，也要把最后走到的点提上去，不然下次还要走这么深
    return c + 1;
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

int getKth(int k) {
    if (k < 1) return INT_MIN;
    if (k > sz[root]) return INT_MAX;
    splay(find(k));
    return key[root];
}

void erase(int x) {
    int k = getRank(x);
    if (getRank(x + 1) == k) return;  // 没有 x，不用删
    splay(find(k));                   // 第 k 个就是 x，提到最上面
    int i = root;
    if (!ch[i][1]) {  // 没有比它大的：左边的顶上来
        root = ch[i][0];
        fa[root] = 0;
        return;
    }
    // 下一个也提到最上面。i 和它中间没有别的数，所以 i 就是它的左孩子，i 的右边是空的
    splay(find(k + 1));
    attach(root, 0, ch[i][0]);  // i 不要了，i 的左边接上来
    up(root);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    while (n--) {
        int x;
        cin >> x;
        insert(x);
    }
    int last = 0, ans = 0;
    while (m--) {
        int op, x;
        cin >> op >> x;
        x ^= last;
        if (op == 1) {
            insert(x);
        } else if (op == 2) {
            erase(x);
        } else {
            if (op == 3) last = getRank(x);
            else if (op == 4) last = getKth(x);
            else if (op == 5) last = getKth(getRank(x) - 1);
            else last = getKth(getRank(x + 1));
            ans ^= last;
        }
    }
    cout << ans << "\n";
    return 0;
}
