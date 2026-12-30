// n 种果汁，每种有美味度 d、一升的价钱 p、最多能用 l 升。把几种混在一起，美味度就是里面最难喝的那一种的美味度。
// m 个小朋友，每人有 g 元钱，至少要 L 升。每个小朋友，能喝到的美味度最大是多少？
// 对应原库：class169/Code01_Juice1.java、class169/Code01_Juice2.java
// 测试链接：https://www.luogu.com.cn/problem/P4602
//
// 输入：第一行 n、m（最大都是 10^5）；下面 n 行，每行 d、p、l（最大都是 10^5）；
//       后面 m 行，每行 g、L（最大都是 10^18）
// 输出：每个小朋友打印一行。做不到，打印 -1
// 样例输入：
// 3 4
// 1 3 5
// 2 1 3
// 3 2 5
// 6 3
// 5 3
// 10 10
// 20 10
// 样例输出：
// 3
// 2
// -1
// 1

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005, V = 100000;

int n, m;
struct Juice {
    int d, p, l;
} a[N];                // 从好喝到难喝排好
ll money[N], want[N];  // 第 i 个小朋友有几元钱，要几升
int ans[N];
ll vol[N << 2], cost[N << 2];  // 线段树，一格管着一段价钱：这些价钱的一共有几升，全都买下要几元
int now;                       // 线段树里，现在放着最好喝的几种

// 价钱是 p 的，多了 v 升
void put(int i, int l, int r, int p, int v) {
    vol[i] += v, cost[i] += 1LL * v * p;
    if (l == r) return;
    int mid = (l + r) / 2;
    if (p <= mid) put(i << 1, l, mid, p, v);
    else put(i << 1 | 1, mid + 1, r, p, v);
}

// 从最便宜的开始买，买 w 升，要几元。这一格里一定够 w 升
ll pay(int i, int l, int r, ll w) {
    if (l == r) return w * l;
    int mid = (l + r) / 2;
    if (w <= vol[i << 1]) return pay(i << 1, l, mid, w);
    // 便宜的一半全都买下，还差的去贵的一半买
    return cost[i << 1] + pay(i << 1 | 1, mid + 1, r, w - vol[i << 1]);
}

// q 里的这些小朋友，最难喝的那一种，是第 l 好喝到第 r 好喝里的一种。第 n + 1 种是假的，意思是做不到
void solve(int l, int r, const vector<int>& q) {
    if (q.empty()) return;
    if (l == r) {
        for (int i : q) ans[i] = l <= n ? a[l].d : -1;
        return;
    }
    int mid = (l + r) / 2;
    // 要用的是最好喝的 mid 种，一种都不能少，所以不清空，多退少补
    while (now < mid) now++, put(1, 1, V, a[now].p, a[now].l);
    while (now > mid) put(1, 1, V, a[now].p, -a[now].l), now--;
    vector<int> L, R;
    for (int i : q)
        if (want[i] <= vol[1] && pay(1, 1, V, want[i]) <= money[i]) L.push_back(i);
        else R.push_back(i);
    solve(l, mid, L);
    solve(mid + 1, r, R);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i].d >> a[i].p >> a[i].l;
    sort(a + 1, a + n + 1, [](const Juice& x, const Juice& y) { return x.d > y.d; });
    vector<int> q;
    for (int i = 1; i <= m; i++) cin >> money[i] >> want[i], q.push_back(i);
    solve(1, n + 1, q);
    for (int i = 1; i <= m; i++) cout << ans[i] << "\n";
    return 0;
}
