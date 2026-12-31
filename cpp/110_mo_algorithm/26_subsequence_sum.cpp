// n 个数，问 m 次：从第 l 个到第 r 个里，随便挑几个出来，一样的只留一个，加起来。
// 每一种挑法都这样加，再全加起来，除以 p 余几
// 对应原库：class179/Code06_NotForget1.java、class179/Code06_NotForget2.java
// 测试链接：https://www.luogu.com.cn/problem/P5072
//
// 输入：第一行 n、m；第二行 n 个数；后面 m 行，每行 l、r、p。n、m 和每个数最大 10^5，p 最大 10^9
// 输出：每问一行，余几
// 样例输入：
// 5 5
// 1 2 2 3 4
// 1 2 233333
// 2 3 333333
// 1 5 5
// 3 5 15
// 2 4 8
// 样例输出：
// 6
// 6
// 1
// 6
// 0

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, K = 320;

int n, m, B;
int a[N];
struct Ask {
    int l, r, p, id;
} q[N];
int cnt[N];
long long sum[N];                    // sum[c]：正好出现 c 次的那几种数，加起来是多少
int have[N], pos[N], tot;            // 名单：现在有哪几种次数。pos[c]：次数 c 写在名单的第几个
long long lo[K + 1], hi[N / K + 1];  // 2 的 0 到 K 次方；2 的 0、K、2K……次方
int ans[N];

// 正好出现 c 次的，加起来多了 v（v 是负数，就是少了）
void change(int c, int v) {
    if (c == 0) return;
    if (sum[c] == 0) have[pos[c] = tot++] = c;  // 从没有到有，写进名单
    sum[c] += v;
    if (sum[c] == 0) {  // 一个都没有了，就用名单上最后一个，把它盖掉
        int t = have[--tot];
        have[pos[t] = pos[c]] = t;
    }
}

void add(int x) { change(cnt[x], -x), change(++cnt[x], x); }
void del(int x) { change(cnt[x], -x), change(--cnt[x], x); }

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
    for (int i = 0; i < m; i++) cin >> q[i].l >> q[i].r >> q[i].p, q[i].id = i;
    B = max(1, int(n / sqrt(m)));
    sort(q, q + m, before);
    int l = 1, r = 0;
    for (int i = 0; i < m; i++) {
        auto [x, y, p, id] = q[i];
        while (l > x) add(a[--l]);
        while (r < y) add(a[++r]);
        while (l < x) del(a[l++]);
        while (r > y) del(a[r--]);
        // p 每次都不一样，不能先算好。先算两小排，后面要 2 的几次方，都只要乘一次
        int len = y - x + 1;
        lo[0] = hi[0] = 1;
        for (int j = 1; j <= K; j++) lo[j] = lo[j - 1] * 2 % p;
        for (int j = 1; j <= len / K; j++) hi[j] = hi[j - 1] * lo[K] % p;
        auto pw = [&](int e) { return hi[e / K] * lo[e % K] % p; };
        long long all = pw(len), res = 0;
        for (int j = 0; j < tot; j++) {
            int c = have[j];
            // 一共 2^len 种挑法，里面有 2^(len - c) 种，一个都没有挑到它
            res = (res + sum[c] % p * (all - pw(len - c) + p)) % p;
        }
        ans[id] = res;
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
