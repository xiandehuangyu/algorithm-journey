// 和 03 是同一道题，只是内存给得少。欠孩子的账一直不还，就能少建很多点
// 有 n 个数，这是第 0 版。一开始当前是第 0 版。一共 m 个操作，有四种：
// C l r d：在当前版的下一版里，第 l 个到第 r 个都加上 d。当前变成下一版
// Q l r：打印当前版里，第 l 个到第 r 个的和
// H l r t：打印第 t 版里，第 l 个到第 r 个的和
// B t：当前回到第 t 版
// 对应原库：class157/Code05_RangePersistentLessSpace1.java
// 对应原库：class157/Code05_RangePersistentLessSpace2.java
// 测试链接：https://acm.hdu.edu.cn/showproblem.php?pid=4348
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数，每个数在 -10^9 到 10^9 之间；
//       后面 m 行，每行一个操作（d 在 -10^4 到 10^4 之间）
// 输出：每个 Q、H，打印一行
// 样例输入：
// 2 4
// 0 0
// C 1 1 1
// C 2 2 -1
// Q 1 2
// H 1 2 1
// 样例输出：
// 0
// 1

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
// 每次 C，最多新建 64 个点，所以最多要 66 倍。杭电给的内存放不下这么多，数据也没有这么坏，交的时候改成 N * 25
const int N = 100005, T = N * 66;

int a[N];
int root[N];
int ls[T], rs[T], tot;
ll tag[T];  // 和 04 一样：这一段每个数都要加 tag，一直记在这里
ll sum[T];  // 这一段的和，只差上面的 tag 没有算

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
    int j = ++tot;  // 走到的点，才要新建。没有往下还，孩子就不会被改，不用抄
    ls[j] = ls[i], rs[j] = rs[i], tag[j] = tag[i];
    sum[j] = sum[i] + v * (min(r, y) - max(l, x) + 1);
    if (x <= l && r <= y) {
        tag[j] += v;
        return j;
    }
    int mid = (l + r) / 2;
    if (x <= mid) ls[j] = add(ls[i], l, mid, x, y, v);
    if (y > mid) rs[j] = add(rs[i], mid + 1, r, x, y, v);
    return j;
}

// 问的时候只看，不改，一个点都不新建
ll query(int i, int l, int r, int x, int y, ll up) {
    if (x <= l && r <= y) return sum[i] + up * (r - l + 1);
    up += tag[i];
    int mid = (l + r) / 2;
    ll ans = 0;
    if (x <= mid) ans += query(ls[i], l, mid, x, y, up);
    if (y > mid) ans += query(rs[i], mid + 1, r, x, y, up);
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
        if (op == 'C') {
            cin >> l >> r >> t;
            root[now + 1] = add(root[now], 1, n, l, r, t);
            now++;
        } else if (op == 'Q') {
            cin >> l >> r;
            cout << query(root[now], 1, n, l, r, 0) << "\n";
        } else if (op == 'H') {
            cin >> l >> r >> t;
            cout << query(root[t], 1, n, l, r, 0) << "\n";
        } else cin >> now;
    }
    return 0;
}
