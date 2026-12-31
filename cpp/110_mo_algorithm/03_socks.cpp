// n 只袜子，每只有一种颜色。问 m 次：从第 l 只到第 r 只里，随便拿两只，颜色一样的可能有多大？写成最简分数
// 对应原库：class176/Code03_SockFromZ1.java、class176/Code03_SockFromZ2.java
// 测试链接：https://www.luogu.com.cn/problem/P1494
//
// 输入：第一行 n、m（最大都是 5 万）；第二行 n 个数，每只的颜色（1 到 n）；后面 m 行，每行 l、r
// 输出：每问一行，写成 a/b。不可能一样的，还有 l 和 r 相等的，都写 0/1
// 样例输入：
// 6 4
// 1 2 3 3 3 2
// 2 6
// 1 3
// 3 5
// 1 6
// 样例输出：
// 2/5
// 0/1
// 1/1
// 4/15

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;

int n, m, B;
int a[N];
struct Ask {
    int l, r, id;
} q[N];
int cnt[N];
long long same;  // 窗口里，有几对颜色一样的
long long up[N], down[N];

void add(int x) { same += cnt[x]++; }  // 和前面每一只同色的，都多出来一对

void del(int x) { same -= --cnt[x]; }  // 先把自己拿走，再看剩下几只同色的，就少了几对

bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    return s % 2 ? x.r > y.r : x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) cin >> q[i].l >> q[i].r, q[i].id = i;
    B = max(1, int(n / sqrt(m)));
    sort(q, q + m, before);
    int l = 1, r = 0;
    for (int i = 0; i < m; i++) {
        auto [x, y, id] = q[i];
        while (l > x) add(a[--l]);
        while (r < y) add(a[++r]);
        while (l < x) del(a[l++]);
        while (r > y) del(a[r--]);
        long long len = y - x + 1, all = len * (len - 1) / 2;  // 一共有几对
        if (all == 0) all = 1;                                 // 只有一只，一对都没有，题目要 0/1
        long long g = gcd(same, all);
        up[id] = same / g, down[id] = all / g;
    }
    for (int i = 0; i < m; i++) cout << up[i] << "/" << down[i] << "\n";
    return 0;
}
