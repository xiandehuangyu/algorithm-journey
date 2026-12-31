// n 个数，问 m 次：第 l 个到第 r 个里，有几种不同的数
// 对应原库：class176/Code01_MoAlgorithm1.java、class176/Code01_MoAlgorithm2.java
// 测试链接：https://www.luogu.com.cn/problem/SP3267
//
// 输入：第一行 n（最大 3 万）；第二行 n 个数（1 到 10^6）；第三行 m（最大 20 万）；后面 m 行，每行 l、r
// 输出：每问一行，有几种
// 样例输入：
// 5
// 1 1 2 1 3
// 3
// 1 5
// 2 4
// 3 5
// 样例输出：
// 3
// 2
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 30005, M = 200005, V = 1000005;

int n, m, B;  // B：给左头分块，一块有几个位置
int a[N];
struct Ask {
    int l, r, id;
} q[M];
int cnt[V], kind;  // 窗口里，每种数有几个；一共有几种
int ans[M];

void add(int x) {
    if (++cnt[x] == 1) kind++;  // 从没有到有，才多了一种
}

void del(int x) {
    if (--cnt[x] == 0) kind--;  // 一个都不剩，才少了一种
}

// 谁先做：先看左头在第几块。同一块的看右头，这一块从小到大，下一块从大到小，右头就不用空着走回来
bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    return s % 2 ? x.r > y.r : x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    cin >> m;
    for (int i = 0; i < m; i++) cin >> q[i].l >> q[i].r, q[i].id = i;
    B = max(1, int(n / sqrt(m)));
    sort(q, q + m, before);
    int l = 1, r = 0;  // 窗口，一开始是空的
    for (int i = 0; i < m; i++) {
        auto [x, y, id] = q[i];
        // 先变长，再变短。先变短的话，左头可能跑到右头的右边，还没有加进来的，就先删了
        while (l > x) add(a[--l]);
        while (r < y) add(a[++r]);
        while (l < x) del(a[l++]);
        while (r > y) del(a[r--]);
        ans[id] = kind;
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
