// 有 n 个数，这是第 0 版。一开始当前是第 0 版。一共 m 个操作，有四种：
// C l r d：在当前版的下一版里，第 l 个到第 r 个都加上 d。当前变成下一版
// Q l r：打印当前版里，第 l 个到第 r 个的和
// H l r t：打印第 t 版里，第 l 个到第 r 个的和
// B t：当前回到第 t 版。后面的版本都不要了，再用 C，得到的是新的第 t + 1 版
// 对应原库：class157/Code03_RangePersistentClassic1.java、class157/Code03_RangePersistentClassic2.java
// 测试链接：https://www.luogu.com.cn/problem/SP11470
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数，每个数在 -10^9 到 10^9 之间；
//       后面 m 行，每行一个操作（d 在 -10^4 到 10^4 之间）
// 输出：每个 Q、H，打印一行
// 样例输入：
// 10 5
// 1 2 3 4 5 6 7 8 9 10
// Q 4 4
// Q 1 10
// Q 2 4
// C 3 6 3
// Q 2 4
// 样例输出：
// 4
// 55
// 9
// 15

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005, T = N * 70;  // 第 0 版有 2 × n 个点。以后每次操作，问也算，最多新建 67 个

int a[N];
int root[N];
int ls[T], rs[T], tot;
ll sum[T], tag[T];  // 和第 70 章一样：sum 是这一段的和；tag 是欠孩子的，这一段每个数都要加 tag
int old;            // 这次操作以前，用到了第几个点。比它大的，都是这次刚抄出来的

// 要改 i，先抄一份，改抄出来的
int copyNode(int i) {
    if (i > old) return i;  // 这次刚抄出来的，别的版本都没有用到，直接改就行
    int j = ++tot;
    ls[j] = ls[i], rs[j] = rs[i], sum[j] = sum[i], tag[j] = tag[i];
    return j;
}

void lazy(int i, int len, ll v) {
    sum[i] += v * len;
    tag[i] += v;
}

// 还给两个孩子。孩子也要改，而且别的版本可能还在用，所以孩子也要先抄
void down(int i, int l, int r) {
    if (tag[i] == 0) return;
    int mid = (l + r) / 2;
    ls[i] = copyNode(ls[i]);
    rs[i] = copyNode(rs[i]);
    lazy(ls[i], mid - l + 1, tag[i]);
    lazy(rs[i], r - mid, tag[i]);
    tag[i] = 0;
}

int build(int l, int r) {
    int i = ++tot;
    if (l == r) {
        sum[i] = a[l];
        return i;
    }
    int mid = (l + r) / 2;
    ls[i] = build(l, mid);
    rs[i] = build(mid + 1, r);
    sum[i] = sum[ls[i]] + sum[rs[i]];
    return i;
}

int add(int i, int l, int r, int x, int y, ll v) {
    int j = copyNode(i);
    if (x <= l && r <= y) {
        lazy(j, r - l + 1, v);
        return j;
    }
    down(j, l, r);
    int mid = (l + r) / 2;
    if (x <= mid) ls[j] = add(ls[j], l, mid, x, y, v);
    if (y > mid) rs[j] = add(rs[j], mid + 1, r, x, y, v);
    sum[j] = sum[ls[j]] + sum[rs[j]];
    return j;
}

ll query(int i, int l, int r, int x, int y) {
    if (x <= l && r <= y) return sum[i];
    down(i, l, r);  // 问的时候也要还，所以问也会新建点
    int mid = (l + r) / 2;
    ll ans = 0;
    if (x <= mid) ans += query(ls[i], l, mid, x, y);
    if (y > mid) ans += query(rs[i], mid + 1, r, x, y);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    root[0] = build(1, n);
    int now = 0;  // 当前是第几版
    while (m--) {
        char op;
        int l, r, t;
        cin >> op;
        old = tot;
        if (op == 'C') {
            cin >> l >> r >> t;
            root[now + 1] = add(root[now], 1, n, l, r, t);
            now++;
        } else if (op == 'Q') {
            cin >> l >> r;
            cout << query(root[now], 1, n, l, r) << "\n";
        } else if (op == 'H') {
            cin >> l >> r >> t;
            cout << query(root[t], 1, n, l, r) << "\n";
        } else cin >> now;  // 只是换一个头，什么都不用改
    }
    return 0;
}
