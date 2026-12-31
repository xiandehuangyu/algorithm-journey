// n 个数，都在 1 到 k 之间。问 m 次：第 l 个到第 r 个里，每种数出现的次数，平方以后加起来是多少
// 对应原库：class176/Code02_QueryFromB1.java、class176/Code02_QueryFromB2.java
// 测试链接：https://www.luogu.com.cn/problem/P2709
//
// 输入：第一行 n、m、k（最大都是 10^5）；第二行 n 个数；后面 m 行，每行 l、r
// 输出：每问一行，加起来是多少
// 样例输入：
// 6 4 3
// 1 3 2 1 1 3
// 1 4
// 2 6
// 3 5
// 5 6
// 样例输出：
// 6
// 9
// 5
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m, k, B;
int a[N];
struct Ask {
    int l, r, id;
} q[N];
int cnt[N];
long long sum, ans[N];  // 10 万个一样的数，平方就是 100 亿，int 放不下

// c 个变成 c + 1 个，平方多了 2c + 1
void add(int x) { sum += 2 * cnt[x]++ + 1; }

void del(int x) { sum -= 2 * --cnt[x] + 1; }

bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    return s % 2 ? x.r > y.r : x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> k;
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
        ans[id] = sum;
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
