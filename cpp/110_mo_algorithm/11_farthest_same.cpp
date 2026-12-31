// n 个数，问 m 次：第 l 个到第 r 个里，两个一样的数，最远隔多远（位置相减）
// 对应原库：class177/Code03_SameNumberMaxDist1.java、class177/Code03_SameNumberMaxDist2.java
// 测试链接：https://www.luogu.com.cn/problem/P5906
//
// 输入：第一行 n（最大 20 万）；第二行 n 个数（1 到 2×10^9）；第三行 m（最大 20 万）；后面 m 行，每行 l、r
// 输出：每问一行，最远隔多远。没有一样的，是 0
// 样例输入：
// 8
// 1 6 2 2 3 3 1 6
// 5
// 1 4
// 2 5
// 2 8
// 5 6
// 1 7
// 样例输出：
// 1
// 1
// 6
// 1
// 6

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int n, m, B;
int a[N];
struct Ask {
    int l, r, id;
} q[N];
int fir[N];  // fir[x]：e 右边的，第一个 x 在哪里。0 是没有
int las[N];  // las[x]：整个窗口里，最后一个 x 在哪里。0 是没有
int best, ans[N];

// 从右边加进来的：它一定是最后一个，和第一个去比
void addRight(int i) {
    int x = a[i];
    if (fir[x] == 0) fir[x] = i;
    las[x] = i;
    best = max(best, i - fir[x]);
}

// 从左边加进来的：它一定是第一个，和最后一个去比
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
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    vector<int> all(a + 1, a + n + 1);
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    for (int i = 1; i <= n; i++) a[i] = lower_bound(all.begin(), all.end(), a[i]) - all.begin();
    cin >> m;
    for (int i = 0; i < m; i++) cin >> q[i].l >> q[i].r, q[i].id = i;
    B = max(1, int(n / sqrt(m)));
    sort(q, q + m, before);
    for (int i = 0; i < m;) {
        int k = q[i].l / B, e = k * B + B - 1;
        fill(fir, fir + n, 0);
        fill(las, las + n, 0);
        best = 0;
        int r = e;
        for (; i < m && q[i].l / B == k; i++) {
            auto [x, y, id] = q[i];
            while (r < y) addRight(++r);
            int old = best;
            for (int j = min(e, y); j >= x; j--) addLeft(j);
            ans[id] = best;
            for (int j = min(e, y); j >= x; j--)
                if (las[a[j]] == j) las[a[j]] = 0;  // 是它自己写上去的，才擦掉。右边写的还要留着
            best = old;
        }
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
