// n 个数，问 m 次：第 l 个到第 r 个里，不小于 a、也不超过 b 的，有几个，有几种
// 对应原库：class179/Code05_Homework1.java、class179/Code05_Homework2.java
// 测试链接：https://www.luogu.com.cn/problem/P4396
//
// 输入：第一行 n、m；第二行 n 个数；后面 m 行，每行 l、r、a、b。n、m 和每个数，最大都是 10^5
// 输出：每问一行，两个数：有几个，有几种
// 样例输入：
// 3 4
// 1 2 2
// 1 2 1 3
// 1 2 1 1
// 1 3 1 3
// 2 3 2 3
// 样例输出：
// 2 2
// 1 1
// 3 2
// 2 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, K = 320;  // K：给数分块，一块有几个

int n, m, B;
int a[N];
struct Ask {
    int l, r, lo, hi, id;
} q[N];
int cnt[N];                           // 窗口里，每种数有几个
int num[N / K + 1], kind[N / K + 1];  // 每一块里的数，一共有几个，有几种
int ans1[N], ans2[N];

// 放和拿，要走几千万次，所以只能走几步，不能用树状数组
void add(int x) { num[x / K]++, kind[x / K] += ++cnt[x] == 1; }
void del(int x) { num[x / K]--, kind[x / K] -= --cnt[x] == 0; }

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
    for (int i = 0; i < m; i++) cin >> q[i].l >> q[i].r >> q[i].lo >> q[i].hi, q[i].id = i;
    B = max(1, int(n / sqrt(m)));
    sort(q, q + m, before);
    int l = 1, r = 0;
    for (int i = 0; i < m; i++) {
        auto [x, y, v, hi, id] = q[i];
        while (l > x) add(a[--l]);
        while (r < y) add(a[++r]);
        while (l < x) del(a[l++]);
        while (r > y) del(a[r--]);
        // 只问 m 次，慢一点没有关系。零散的一个一个看，整块的一眼看完
        int c = 0, k = 0;
        for (; v <= hi && v % K; v++) c += cnt[v], k += cnt[v] > 0;
        for (; v + K - 1 <= hi; v += K) c += num[v / K], k += kind[v / K];
        for (; v <= hi; v++) c += cnt[v], k += cnt[v] > 0;
        ans1[id] = c, ans2[id] = k;
    }
    for (int i = 0; i < m; i++) cout << ans1[i] << " " << ans2[i] << "\n";
    return 0;
}
