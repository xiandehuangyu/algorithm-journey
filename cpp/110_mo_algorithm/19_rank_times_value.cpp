// n 个数，问 m 次：第 l 个到第 r 个里，每个数都乘上"它是第几小"，全加起来是多少。
// 第几小，就是比它小的有几个，再加 1。所以一样的数，名次也一样
// 对应原库：class178/Code03_Abbi1.java、class178/Code03_Abbi2.java
// 测试链接：https://www.luogu.com.cn/problem/P5501
//
// 输入：第一行 n、m（最大都是 50 万）；第二行 n 个数（1 到 10^5）；后面 m 行，每行 l、r
// 输出：每问一行，加起来是多少
// 样例输入：
// 4 2
// 1 2 2 3
// 1 4
// 1 2
// 样例输出：
// 21
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, V = 100001, K = 320;

int n, m, B;
int a[N];
struct Ask {
    int l, r, id;
} q[N];
struct Note {
    int s, e, i, sgn;
};
vector<Note> note[N];
// 已经放好的数，每一个都和 v 比一比，大的那个加起来（一样大的不算）。分成三份记：
long long one[V + K];                // 和 v 在同一块里的数，一个一个算好
long long big[V / K + 1];            // 后面的整块里的数，都比 v 大，加它们自己
int small[V / K + 1];                // 前面的整块里的数，都比 v 小，每个要加一个 v，这里只记有几个
long long s[N], R[N], d[N], ans[N];  // s：前缀和
int l = 1, r = 0;

void add(int u) {
    int b = u / K;
    for (int v = b * K; v < u; v++) one[v] += u;            // 和 u 比，u 大
    for (int v = u + 1; v < (b + 1) * K; v++) one[v] += v;  // 和 u 比，v 大
    for (int i = 0; i < b; i++) big[i] += u;
    for (int i = b + 1; i <= V / K; i++) small[i]++;
}

long long ask(int v) { return one[v] + big[v / K] + (long long)small[v / K] * v; }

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
    int p = x.l / B, t = y.l / B;
    if (p != t) return p < t;
    return p % 2 ? x.r > y.r : x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i], s[i] = s[i - 1] + a[i];
    for (int i = 0; i < m; i++) cin >> q[i].l >> q[i].r, q[i].id = i;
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
        R[i] = R[i - 1] + ask(a[i]);  // 自己和自己一样大，不算，所以连不连自己都一样，L 就是 R
        add(a[i]);
        for (auto [x, y, id, sgn] : note[i]) {
            long long sum = 0;
            for (int j = x; j <= y; j++) sum += ask(a[j]);
            d[id] += sgn * sum;
        }
    }
    long long now = 0;
    for (int i = 0; i < m; i++) {
        auto [x, y, id] = q[i];
        now += d[i];
        ans[id] = now + R[y] + R[x - 1] + (s[y] - s[x - 1]);  // 名次是"比它小的个数加 1"，这个 1，最后补上
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
