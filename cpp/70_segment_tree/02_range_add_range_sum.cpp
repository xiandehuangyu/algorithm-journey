// 数组有 n 个数。两种操作：把第 x 个到第 y 个都加上 v；求第 x 个到第 y 个的和
// 对应原库：class110/Code01_SegmentTreeAddQuerySum.java
// 测试链接：https://www.luogu.com.cn/problem/P3372
//
// 输入：第一行 n 和 m（最大都是 100000）；第二行 n 个数；下面 m 行：1 x y v 是加，2 x y 是求和
// 输出：每次求和，输出一行，最大约 2 * 10^18
// 样例输入：
// 8 3
// 5 3 7 2 6 1 8 4
// 1 1 6 2
// 2 3 5
// 2 1 8
// 样例输出：
// 21
// 48

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;
int n, m, op;
ll a[N];
ll sum[N << 2];  // 这一段的和，总是对的
ll tag[N << 2];  // 欠孩子的账：这一段每个数都要加 tag，自己已经算过了，孩子还不知道

void up(int i) {
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
}

// 第 i 格这一整段，有 len 个数，每个都加上 v。自己的和马上算好，孩子先欠着
void lazy(int i, int len, ll v) {
    sum[i] += v * len;
    tag[i] += v;  // 以前欠的还没有还，加在一起
}

// 要往下走了，先把欠的还给两个孩子。只还一层：孩子记在自己的 tag 里，以后要用再往下还
void down(int i, int l, int r) {
    if (tag[i] == 0) return;
    int mid = (l + r) >> 1;
    lazy(i << 1, mid - l + 1, tag[i]);
    lazy(i << 1 | 1, r - mid, tag[i]);
    tag[i] = 0;
}

void build(int i, int l, int r) {
    if (l == r) {
        sum[i] = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    up(i);
}

void add(int i, int l, int r, int x, int y, ll v) {
    if (x <= l && r <= y) {
        lazy(i, r - l + 1, v);  // 整段都要加，停在这里，不再往下。快就快在这里
        return;
    }
    int mid = (l + r) >> 1;
    down(i, l, r);  // 孩子马上要变了，旧账要先还清
    if (x <= mid) add(i << 1, l, mid, x, y, v);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, v);
    up(i);
}

ll query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return sum[i];
    int mid = (l + r) >> 1;
    down(i, l, r);  // 要看孩子了，也要先还清，不然看到的是旧的
    ll ans = 0;
    if (x <= mid) ans += query(i << 1, l, mid, x, y);
    if (y > mid) ans += query(i << 1 | 1, mid + 1, r, x, y);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    build(1, 1, n);
    while (m--) {
        int x, y;
        cin >> op >> x >> y;
        if (op == 1) {
            ll v;
            cin >> v;
            add(1, 1, n, x, y, v);
        } else {
            cout << query(1, 1, n, x, y) << "\n";
        }
    }
    return 0;
}
