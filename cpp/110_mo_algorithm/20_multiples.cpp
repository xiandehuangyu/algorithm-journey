// n 个数，问 m 次：第 l 个到第 r 个里，挑 i 和 j（可以是同一个），第 i 个数是第 j 个数的倍数，有几种挑法
// 对应原库：class178/Code04_Gosick1.java、class178/Code04_Gosick2.java
// 测试链接：https://www.luogu.com.cn/problem/P5398
//
// 输入：第一行 n、m；第二行 n 个数；后面 m 行，每行 l、r。n、m 和每个数，最大都是 50 万
// 输出：每问一行，有几种挑法
// 样例输入：
// 6 3
// 1 1 4 5 1 4
// 1 1
// 4 5
// 1 4
// 样例输出：
// 1
// 3
// 10

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, V = 500001;

int n, m, B, mx;
int a[N], num[V];  // num[v]：v 一共出现了几次
struct Ask {
    int l, r, id;
} q[N];
struct Note {
    int s, e, i, sgn;
};
vector<Note> note[N];
int low[V];     // 最小的质因数
bool heavy[V];  // 出现很多次，又很小的数。拿它当约数的，单独算
int cnt[V];     // 已经放好的数里，v 的倍数有几个，加上 v 的约数有几个
int fac[205];   // 一个数的所有约数。50 万以内，最多 200 个
struct Pre {    // 前 i 个数里，正好是 u 的有几个，是 u 的倍数的有几个
    int same, mul;
} pre[N];
long long R[N], L[N], d[N], ans[N];
int l = 1, r = 0;

void add(int u) {
    if (!heavy[u])
        for (int v = u; v <= mx; v += u) cnt[v]++;  // v 是 u 的倍数，所以 v 多了一个约数
    // 用质因数，拼出 u 的所有约数
    int k = 0;
    fac[k++] = 1;
    for (int x = u; x > 1;) {
        int p = low[x], c = k;
        while (x % p == 0) {  // 每多一个 p，就把上一批的 c 个，都再乘一个 p
            x /= p;
            for (int i = 0; i < c; i++, k++) fac[k] = fac[k - c] * p;
        }
    }
    for (int i = 0; i < k; i++)
        if (!heavy[fac[i]]) cnt[fac[i]]++;  // 约数多了一个倍数
}

void moveL(int x, int i) {
    if (x < l) note[r].push_back({x, l - 1, i, 1});
    else note[r].push_back({l, x - 1, i, -1});
    l = x;
}

void moveR(int y, int i) {
    if (y > r) note[l - 1].push_back({r + 1, y, i, -1});
    else note[l - 1].push_back({y + 1, r, i, 1});
    r = y;
}

bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    return s % 2 ? x.r > y.r : x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i], num[a[i]]++, mx = max(mx, a[i]);
    for (int i = 0; i < m; i++) cin >> q[i].l >> q[i].r, q[i].id = i;
    for (int p = 2; p <= mx; p++)
        if (!low[p])
            for (int v = p; v <= mx; v += p)
                if (!low[v]) low[v] = p;
    // 放一次 u，要走 mx / u 步，一共放 num[u] 次。比 n + m 还多，就单独算
    for (int u = 1; u <= mx; u++) heavy[u] = (long long)num[u] * (mx / u) > n + m;
    B = max(1, int(n / sqrt(m)));
    sort(q, q + m, before);
    for (int i = 0; i < m; i++) {
        auto [x, y, id] = q[i];
        if (l > x) moveL(x, i);
        if (r < y) moveR(y, i);
        if (l < x) moveL(x, i);
        if (r > y) moveR(y, i);
    }
    // 第二次离线：一个一个放。放好第 i 个，就把 note[i] 里的账都算掉。note[0] 里的一定是 0，不用算
    for (int i = 1; i <= n; i++) {
        R[i] = R[i - 1] + cnt[a[i]];
        add(a[i]);
        L[i] = L[i - 1] + cnt[a[i]];  // 自己是自己的倍数，也是自己的约数，所以会比 R 多 2
        for (auto [s, e, id, sgn] : note[i]) {
            long long sum = 0;
            for (int j = s; j <= e; j++) sum += cnt[a[j]];
            d[id] += sgn * sum;
        }
    }
    long long now = 0;
    for (int i = 0; i < m; i++) {
        auto [x, y, id] = q[i];
        now += d[i];
        ans[id] = now + R[y] + L[x - 1] + (y - x + 1);  // 自己和自己，也是一种，最后补上
    }
    for (int u = 1; u <= mx; u++) {
        if (!heavy[u]) continue;
        for (int i = 1; i <= n; i++) {
            pre[i].same = pre[i - 1].same + (a[i] == u);
            pre[i].mul = pre[i - 1].mul + (a[i] % u == 0);
        }
        for (int i = 0; i < m; i++) {
            auto [x, y, id] = q[i];
            // 这一段里，每一个 u，都能和别的倍数配一次。自己也是自己的倍数，上面补过了，要减 1
            ans[id] += (long long)(pre[y].same - pre[x - 1].same) * (pre[y].mul - pre[x - 1].mul - 1);
        }
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
