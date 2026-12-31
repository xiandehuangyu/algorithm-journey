// n 个数，问 m 次：第 l 个到第 r 个里，每种数，用这个数乘以它出现的次数，最大的是多少
// 对应原库：class177/Code01_MoAddUndo1.java、class177/Code01_MoAddUndo2.java
// 测试链接：https://www.luogu.com.cn/problem/AT_joisc2014_c
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数（1 到 10^9）；后面 m 行，每行 l、r
// 输出：每问一行，最大的是多少
// 样例输入：
// 5 5
// 9 8 7 8 9
// 1 2
// 3 4
// 4 4
// 1 4
// 2 4
// 样例输出：
// 9
// 8
// 8
// 16
// 16

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m, B;
int a[N];
vector<int> all;  // 有哪些数，从小到大
struct Ask {
    int l, r, id;
} q[N];
int cnt[N];
long long best, ans[N];

void add(int x) {
    cnt[x]++;
    best = max(best, (long long)cnt[x] * all[x]);
}

// 每一块的右头，都要从小到大，不能一块正着、一块反着：右头只许往右走
bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    return x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    all.assign(a + 1, a + n + 1);
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    for (int i = 1; i <= n; i++) a[i] = lower_bound(all.begin(), all.end(), a[i]) - all.begin();
    for (int i = 0; i < m; i++) cin >> q[i].l >> q[i].r, q[i].id = i;
    B = max(1, int(n / sqrt(m)));
    sort(q, q + m, before);
    for (int i = 0; i < m;) {
        int k = q[i].l / B, e = k * B + B - 1;  // 左头都在第 k 块。这一块最后一个位置是 e
        fill(cnt, cnt + n, 0);                  // 换了一块，从头再来
        best = 0;
        int r = e;  // 右头从 e 出发
        for (; i < m && q[i].l / B == k; i++) {
            auto [x, y, id] = q[i];
            while (r < y) add(a[++r]);  // e 右边的，加进来就不拿走了
            long long old = best;       // 先记下来，等一下要退回到这里
            // e 左边的，临时加进来，问完就拿走。右头没有过 e 的，也是这几行，从 y 开始加
            for (int j = min(e, y); j >= x; j--) add(a[j]);
            ans[id] = best;
            for (int j = min(e, y); j >= x; j--) cnt[a[j]]--;
            best = old;
        }
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
