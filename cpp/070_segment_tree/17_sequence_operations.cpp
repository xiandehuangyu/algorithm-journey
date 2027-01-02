// n 个数，都是 0 或者 1。五种操作：一段都改成 0；一段都改成 1；一段全部反过来；问一段里有几个 1；问一段里，连着的 1 最长有多长
// 对应原库：class113/Code01_SequenceOperation.java
// 测试链接：https://www.luogu.com.cn/problem/P2572
//
// 输入：第一行 n 和 m（最大都是 100000）；第二行 n 个数；下面 m 行，每行 op x y，op 是 0 到 4，就是上面说的五种。位置从 0 开始数
// 输出：op 是 3 或者 4 的时候，输出一行
// 样例输入：
// 8 6
// 0 1 1 1 1 1 0 1
// 4 0 7
// 2 3 4
// 4 0 7
// 3 0 7
// 1 0 2
// 4 0 7
// 样例输出：
// 5
// 2
// 4
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, m, a[N];

// 一段的信息。len[0]、pre[0]、suf[0] 说的是连着的 0，len[1]、pre[1]、suf[1] 说的是连着的 1
struct Node {
    int n, sum;                  // 一共几个数；有几个 1
    int len[2], pre[2], suf[2];  // 最长有多长；从左头开始有多长；到右头为止有多长
} t[N << 2];
int to[N << 2];     // 欠孩子的：都改成 to，-1 表示没有欠
bool flip[N << 2];  // 欠孩子的：全部反过来。约定先改成，再反过来

// 左边一段 p，右边一段 q，紧紧挨着，合成一段
Node merge(const Node& p, const Node& q) {
    Node c;
    c.n = p.n + q.n;
    c.sum = p.sum + q.sum;
    for (int k = 0; k < 2; k++) {
        c.len[k] = max({p.len[k], q.len[k], p.suf[k] + q.pre[k]});  // 在左边，在右边，或者跨过中间
        c.pre[k] = p.pre[k] == p.n ? p.n + q.pre[k] : p.pre[k];     // 左边整段都是，才能接到右边去
        c.suf[k] = q.suf[k] == q.n ? q.n + p.suf[k] : q.suf[k];
    }
    return c;
}

// 整段都改成 v
void lazySet(int i, int v) {
    Node& c = t[i];
    c.sum = v * c.n;
    c.len[v] = c.pre[v] = c.suf[v] = c.n;
    c.len[!v] = c.pre[!v] = c.suf[!v] = 0;
    to[i] = v;
    flip[i] = false;  // 以前欠的都被盖掉了
}

// 整段反过来：0 的信息和 1 的信息交换。这就是为什么连着的 0 也要记
void lazyFlip(int i) {
    Node& c = t[i];
    c.sum = c.n - c.sum;
    swap(c.len[0], c.len[1]);
    swap(c.pre[0], c.pre[1]);
    swap(c.suf[0], c.suf[1]);
    flip[i] = !flip[i];
}

void down(int i) {
    if (to[i] >= 0) {
        lazySet(i << 1, to[i]);
        lazySet(i << 1 | 1, to[i]);
        to[i] = -1;
    }
    if (flip[i]) {
        lazyFlip(i << 1);
        lazyFlip(i << 1 | 1);
        flip[i] = false;
    }
}

void build(int i, int l, int r) {
    to[i] = -1;
    if (l == r) {
        t[i].n = 1;
        lazySet(i, a[l]);  // 只有一个数，就当作整段都改成 a[l]。最下面的格子没有孩子，欠着也不要紧
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    t[i] = merge(t[i << 1], t[i << 1 | 1]);
}

// op：0 和 1 是改成 0 和 1，2 是反过来
void update(int i, int l, int r, int x, int y, int op) {
    if (x <= l && r <= y) {
        if (op == 2) lazyFlip(i);
        else lazySet(i, op);
        return;
    }
    int mid = (l + r) >> 1;
    down(i);
    if (x <= mid) update(i << 1, l, mid, x, y, op);
    if (y > mid) update(i << 1 | 1, mid + 1, r, x, y, op);
    t[i] = merge(t[i << 1], t[i << 1 | 1]);
}

// 拿回来的是一整段的信息，不是一个数，因为拼的时候还要用
Node query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[i];
    int mid = (l + r) >> 1;
    down(i);
    if (y <= mid) return query(i << 1, l, mid, x, y);
    if (x > mid) return query(i << 1 | 1, mid + 1, r, x, y);
    return merge(query(i << 1, l, mid, x, y), query(i << 1 | 1, mid + 1, r, x, y));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    build(1, 1, n);
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        x++, y++;  // 题目从 0 开始数，线段树从 1 开始
        if (op <= 2) {
            update(1, 1, n, x, y, op);
        } else {
            Node c = query(1, 1, n, x, y);
            cout << (op == 3 ? c.sum : c.len[1]) << "\n";
        }
    }
    return 0;
}
