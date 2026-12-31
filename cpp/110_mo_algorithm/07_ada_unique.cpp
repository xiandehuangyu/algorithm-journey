// n 棵菜排成一排，每棵有一个种类。m 件事：第 p 棵换成种类 c；或者问第 l 棵到第 r 棵里，只有一棵的种类有几种
// 位置从 0 开始数
// 对应原库：class176/Code07_UniqueNumbers1.java、class176/Code07_UniqueNumbers2.java
// 测试链接：https://www.luogu.com.cn/problem/SP30906
//
// 输入：第一行 n、m（最大都是 20 万）；第二行 n 个种类（0 到 20 万）；后面 m 行，有两种：
//       1 p c：第 p 棵换成种类 c
//       2 l r：问第 l 棵到第 r 棵里，正好只有一棵的种类，有几种
// 输出：每问一行，有几种
// 样例输入：
// 8 8
// 1 2 3 3 1 2 3 3
// 2 1 3
// 2 0 3
// 2 0 7
// 1 3 4
// 1 7 0
// 2 1 3
// 2 0 3
// 2 0 7
// 样例输出：
// 1
// 2
// 0
// 3
// 4
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int n, m, B;
int a[N];
struct Ask {
    int l, r, t, id;
} q[N];
struct Change {
    int p, c;
} ch[N];
int qs, cs;
int cnt[N], one;  // one：正好有一棵的，有几种
int ans[N];

// 种类 x 多了 d 棵。先把它原来的那一份减掉，改了以后，再把新的那一份加上
void put(int x, int d) {
    one -= cnt[x] == 1;
    cnt[x] += d;
    one += cnt[x] == 1;
}

void change(int i, int l, int r) {
    auto& [p, c] = ch[i];
    if (l <= p && p <= r) put(a[p], -1), put(c, 1);
    swap(a[p], c);
}

bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    s = x.r / B, t = y.r / B;
    if (s != t) return s < t;
    return s % 2 ? x.t > y.t : x.t < y.t;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> a[i];
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 2) q[qs] = {x, y, cs, qs}, qs++;
        else ch[++cs] = {x, y};
    }
    B = max(1, int(pow(n, 2.0 / 3)));
    sort(q, q + qs, before);
    int l = 0, r = -1, t = 0;
    for (int i = 0; i < qs; i++) {
        auto [x, y, z, id] = q[i];
        while (l > x) put(a[--l], 1);
        while (r < y) put(a[++r], 1);
        while (l < x) put(a[l++], -1);
        while (r > y) put(a[r--], -1);
        while (t < z) change(++t, l, r);
        while (t > z) change(t--, l, r);
        ans[id] = one;
    }
    for (int i = 0; i < qs; i++) cout << ans[i] << "\n";
    return 0;
}
