// 三种操作混着来：一段都改成 v；一段都加上 v；问一段里最大的数
// 对应原库：class110/Code06_SegmentTreeUpdateAddQueryMax.java
// 测试链接：https://www.luogu.com.cn/problem/P1253
//
// 输入：第一行 n 和 m（最大都是 1000000）；第二行 n 个数；下面 m 行：1 x y v 是改成，2 x y v 是加上，3 x y 是问最大的
// 输出：每次问，输出一行
// 样例输入：
// 6 6
// 1 1 4 5 1 4
// 1 1 2 6
// 2 3 4 2
// 3 1 4
// 3 2 3
// 1 1 6 -1
// 3 1 6
// 样例输出：
// 7
// 6
// -1

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 1000005;
int n, m, a[N];

// 一次要用到的几个数放在一起。内存挨着，读起来快一点，代码也好写
struct Node {
    ll mx, tag, to;  // 最大的数；欠孩子的：先改成 to，再加上 tag
    bool has;        // 有没有欠"改成"
} t[N << 2];

void up(int i) {
    t[i].mx = max(t[i << 1].mx, t[i << 1 | 1].mx);
}

void lazyAdd(int i, ll v) {
    t[i].mx += v;
    t[i].tag += v;
}

void lazySet(int i, ll v) {
    t[i] = {v, 0, v, true};  // tag 变成 0：以前要加的，全部被盖掉
}

void down(int i) {
    if (t[i].has) {
        lazySet(i << 1, t[i].to);
        lazySet(i << 1 | 1, t[i].to);
        t[i].has = false;
    }
    if (t[i].tag) {
        lazyAdd(i << 1, t[i].tag);
        lazyAdd(i << 1 | 1, t[i].tag);
        t[i].tag = 0;
    }
}

void build(int i, int l, int r) {
    if (l == r) {
        t[i].mx = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i);
}

// op = 1 是改成，op = 2 是加上
void update(int i, int l, int r, int x, int y, int op, ll v) {
    if (x <= l && r <= y) {
        if (op == 1) lazySet(i, v);
        else lazyAdd(i, v);
        return;
    }
    int mid = (l + r) >> 1;
    down(i);
    if (x <= mid) update(i << 1, l, mid, x, y, op, v);
    if (y > mid) update(i << 1 | 1, mid + 1, r, x, y, op, v);
    up(i);
}

ll query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return t[i].mx;
    int mid = (l + r) >> 1;
    down(i);
    ll ans = LLONG_MIN;
    if (x <= mid) ans = max(ans, query(i << 1, l, mid, x, y));
    if (y > mid) ans = max(ans, query(i << 1 | 1, mid + 1, r, x, y));
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    build(1, 1, n);
    while (m--) {
        int op, x, y, v;
        cin >> op >> x >> y;
        if (op == 3) {
            cout << query(1, 1, n, x, y) << "\n";
        } else {
            cin >> v;
            update(1, 1, n, x, y, op, v);
        }
    }
    return 0;
}
