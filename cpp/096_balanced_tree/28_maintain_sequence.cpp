// 有一排数，一共 6 种操作：
// INSERT p t c1 c2 …… ct：在第 p 个数的后面，插入 t 个数。p 是 0，就是放在最前面
// DELETE p t：从第 p 个数开始，删掉 t 个
// MAKE-SAME p t c：从第 p 个数开始，t 个数都改成 c
// REVERSE p t：从第 p 个数开始，t 个数倒过来
// GET-SUM p t：从第 p 个数开始，t 个数的和
// MAX-SUM：连着的一段（至少一个数），和最大是多少
// 对应原库：class153/Code05_MaintainSequence1.java、class153/Code05_MaintainSequence2.java
// 测试链接：https://www.luogu.com.cn/problem/P2042
//
// 输入：第一行 n m（m 最大 2 × 10^4）。第二行 n 个数。后面 m 行，每行一个操作
//       什么时候都有 1～5 × 10^5 个数，每个数在 -1000～1000 里。插进来的数，一共最多 4 × 10^6 个
// 输出：每个 GET-SUM 和 MAX-SUM，打印一行
// 样例输入：
// 9 8
// 2 -6 3 5 1 -5 -3 6 3
// GET-SUM 5 4
// MAX-SUM
// INSERT 8 3 -5 7 2
// DELETE 12 1
// MAKE-SAME 3 3 2
// REVERSE 3 6
// GET-SUM 5 4
// MAX-SUM
// 样例输出：
// -1
// 10
// 1
// 10

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;

int key[N];    // 第 i 个点放的数
int ch[N][2];  // ch[i][0]：左孩子，ch[i][1]：右孩子，0 表示没有
int fa[N];     // 父亲是第几个点。最上面的点，父亲是 0
int sz[N];     // 以 i 为头的这棵树，一共有几个点
// 以 i 为头的这棵树，就是连着的一段数
int sum[N];            // 这一段的和
int pre[N], suf[N];    // 从最左边开始、从最右边开始，连着的几个，和最大是多少。可以一个都不要
int best[N];           // 中间连着的几个，和最大是多少。至少要一个
bool same[N], rev[N];  // 懒标记：孩子们还欠着，都改成 key[i]；孩子们还欠着，倒过来
int root, tot;
int bin[N], top;  // 不要的点，放在这里，下次先用它们
int a[N];

void up(int i) {
    int l = ch[i][0], r = ch[i][1];
    sz[i] = sz[l] + sz[r] + 1;
    sum[i] = sum[l] + key[i] + sum[r];
    pre[i] = max(pre[l], sum[l] + key[i] + pre[r]);  // 只在左边，或者左边全要、再往右
    suf[i] = max(suf[r], suf[l] + key[i] + sum[r]);
    best[i] = max({best[l], best[r], suf[l] + key[i] + pre[r]});
}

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

void setSame(int i, int x) {
    if (!i) return;
    key[i] = x;
    sum[i] = x * sz[i];
    pre[i] = suf[i] = max(sum[i], 0);  // 都是一样的数：要么全要，要么不要
    best[i] = max(sum[i], x);          // 至少要一个
    same[i] = true;
}

// 自己马上倒好，只欠孩子的。pre 和 suf，上面的点 up 的时候就要用，不能也欠着
void setRev(int i) {
    if (!i) return;
    swap(ch[i][0], ch[i][1]);
    swap(pre[i], suf[i]);
    rev[i] = !rev[i];
}

void down(int i) {
    for (int k = 0; k < 2; k++) {
        if (same[i]) setSame(ch[i][k], key[i]);
        if (rev[i]) setRev(ch[i][k]);
    }
    same[i] = rev[i] = false;
}

// 从前往后第 k 个，是哪个点
int find(int k) {
    int i = root;
    while (true) {
        down(i);  // 要看左右孩子了，先还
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

// a[l] 到 a[r]，建成一棵树，正中间的当头，返回头
int build(int l, int r) {
    if (l > r) return 0;
    int m = (l + r) / 2, i = top ? bin[top--] : ++tot;
    key[i] = a[m];
    same[i] = rev[i] = false;
    attach(i, 0, build(l, m - 1));
    attach(i, 1, build(m + 1, r));
    up(i);
    return i;
}

// i 这棵树都不要了，点收回来
void recycle(int i) {
    if (!i) return;
    bin[++top] = i;
    recycle(ch[i][0]);
    recycle(ch[i][1]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 2; i <= n + 1; i++) cin >> a[i];
    best[0] = -1e9;          // 空的一段，不能当答案
    root = build(1, n + 2);  // a[1] 和 a[n + 2] 是 0，就是前后多放的那两个
    while (m--) {
        string op;
        int p, t, c;
        cin >> op;
        if (op == "MAX-SUM") {
            cout << best[range(1, sz[root] - 2)] << "\n";
            continue;
        }
        cin >> p >> t;
        if (op == "INSERT") {
            for (int i = 1; i <= t; i++) cin >> a[i];
            range(p + 1, p);  // 第 p 个和第 p + 1 个中间，是空的
            put(build(1, t));
            continue;
        }
        int i = range(p, p + t - 1);
        if (op == "GET-SUM") {
            cout << sum[i] << "\n";
        } else if (op == "DELETE") {
            recycle(i);
            put(0);
        } else if (op == "REVERSE") {
            setRev(i);
            put(i);  // 还是它自己，上面两个点重新算
        } else {
            cin >> c;
            setSame(i, c);
            put(i);
        }
    }
    return 0;
}
