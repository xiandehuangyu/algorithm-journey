// n 支画笔排成一排，每支有一种颜色。m 件事：问第 l 支到第 r 支里，有几种颜色；或者把第 p 支换成颜色 c
// 对应原库：class176/Code06_MoWithModify1.java、class176/Code06_MoWithModify2.java
// 测试链接：https://www.luogu.com.cn/problem/P1903
//
// 输入：第一行 n、m（最大都是 133333）；第二行 n 个颜色（1 到 10^6）；后面 m 行，有两种：
//       Q l r：问第 l 支到第 r 支里，有几种颜色
//       R p c：第 p 支换成颜色 c（1 到 10^6）
// 输出：每问一行，有几种
// 样例输入：
// 6 5
// 1 2 3 4 5 5
// Q 1 4
// Q 2 6
// R 1 2
// Q 1 4
// Q 2 6
// 样例输出：
// 4
// 4
// 3
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 133340, V = 1000005;

int n, m, B;
int a[N];
struct Ask {
    int l, r, t, id;  // t：问的时候，已经换过几次了
} q[N];
struct Change {
    int p, c;  // 第 p 支，要换成 c。换完以后，c 里放的是换下来的颜色
} ch[N];
int qs, cs;  // 问了几次，换了几次
int cnt[V], kind;
int ans[N];

void add(int x) {
    if (++cnt[x] == 1) kind++;
}

void del(int x) {
    if (--cnt[x] == 0) kind--;
}

// 做第 i 次更换，或者把它退回去，写法是一样的：手上的颜色和 c 里的，换一换
void change(int i, int l, int r) {
    auto& [p, c] = ch[i];
    if (l <= p && p <= r) del(a[p]), add(c);  // 在窗口里的，窗口也要跟着变
    swap(a[p], c);
}

// 左头、右头都分块，同一块的看时间：这一块从早到晚，下一块从晚到早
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
    for (int i = 1; i <= n; i++) cin >> a[i];
    while (m--) {
        char op;
        int x, y;
        cin >> op >> x >> y;
        if (op == 'Q') q[qs] = {x, y, cs, qs}, qs++;
        else ch[++cs] = {x, y};
    }
    B = max(1, int(pow(n, 2.0 / 3)));  // 三个头都要走，一块要放得更多
    sort(q, q + qs, before);
    int l = 1, r = 0, t = 0;  // t：现在换过几次了
    for (int i = 0; i < qs; i++) {
        auto [x, y, z, id] = q[i];
        while (l > x) add(a[--l]);
        while (r < y) add(a[++r]);
        while (l < x) del(a[l++]);
        while (r > y) del(a[r--]);
        while (t < z) change(++t, l, r);
        while (t > z) change(t--, l, r);
        ans[id] = kind;
    }
    for (int i = 0; i < qs; i++) cout << ans[i] << "\n";
    return 0;
}
