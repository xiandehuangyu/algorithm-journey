// n 个数，每个是 1 或者 -1。问 m 次：第 l 个到第 r 个里，加起来是 0 的，最长的一段有多长
// 对应原库：class177/Code04_ZeroQuery1.java、class177/Code04_ZeroQuery2.java
// 测试链接：https://www.luogu.com.cn/problem/SP20644
//
// 输入：第一行 n、m（最大都是 5 万）；第二行 n 个数；后面 m 行，每行 l、r
// 输出：每问一行，最长的有多长。一段都没有，是 0
// 样例输入：
// 6 4
// 1 1 1 -1 -1 -1
// 1 3
// 1 4
// 1 5
// 1 6
// 样例输出：
// 0
// 2
// 4
// 6

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;

int n, m, B;
int a[N];  // a[i]：第 i 个数前面的，全都加起来，再加上 n。加 n 是为了没有负数，可以当下标
struct Ask {
    int l, r, id;
} q[N];
int fir[2 * N], las[2 * N];
int best, ans[N];

void addRight(int i) {
    int x = a[i];
    if (fir[x] == 0) fir[x] = i;
    las[x] = i;
    best = max(best, i - fir[x]);
}

void addLeft(int i) {
    int x = a[i];
    if (las[x] == 0) las[x] = i;
    best = max(best, las[x] - i);
}

bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    return x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    a[1] = n;  // 第 1 个数前面，什么都没有，是 0
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        a[i + 1] = a[i] + x;
    }
    for (int i = 0; i < m; i++) {
        cin >> q[i].l >> q[i].r;
        q[i].r++;  // 第 l 个到第 r 个加起来，是 a[r + 1] - a[l]，所以要看到 r + 1
        q[i].id = i;
    }
    B = max(1, int(n / sqrt(m)));
    sort(q, q + m, before);
    // 一段加起来是 0，就是两个 a 一样。从这里开始，和上一题完全一样
    for (int i = 0; i < m;) {
        int k = q[i].l / B, e = k * B + B - 1;
        fill(fir, fir + 2 * n + 1, 0);
        fill(las, las + 2 * n + 1, 0);
        best = 0;
        int r = e;
        for (; i < m && q[i].l / B == k; i++) {
            auto [x, y, id] = q[i];
            while (r < y) addRight(++r);
            int old = best;
            for (int j = min(e, y); j >= x; j--) addLeft(j);
            ans[id] = best;
            for (int j = min(e, y); j >= x; j--)
                if (las[a[j]] == j) las[a[j]] = 0;
            best = old;
        }
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
