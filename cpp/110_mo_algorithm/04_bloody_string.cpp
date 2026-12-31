// n 个数，问 m 次：把第 l 个到第 r 个里的数，一个一个拿走，先后自己挑。rp 一开始是 0，还有一个集合 S，一开始是空的
// 拿到 x 的时候，S 是空的，或者 S 里有不小于 x 的，rp 就减 1，S 清空；再把 x 放进 S。最后 rp 最多是多少
// 换一句话说：出现最多的数，出现了几次，前面加一个负号
// 对应原库：class176/Code04_BloodyString1.java、class176/Code04_BloodyString2.java
// 测试链接：https://www.luogu.com.cn/problem/P3709
//
// 输入：第一行 n、m（最大都是 20 万）；第二行 n 个数（1 到 10^9）；后面 m 行，每行 l、r
// 输出：每问一行，rp 最多是多少
// 样例输入：
// 3 3
// 3 3 3
// 3 3
// 3 3
// 3 3
// 样例输出：
// -1
// -1
// -1

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int n, m, B;
int a[N];
struct Ask {
    int l, r, id;
} q[N];
int cnt[N];  // cnt[x]：x 有几个
int num[N];  // num[c]：正好有 c 个的数，有几种
int mx;      // 最多的有几个
int ans[N];

void add(int x) {
    num[cnt[x]]--;
    num[++cnt[x]]++;
    mx = max(mx, cnt[x]);
}

void del(int x) {
    num[cnt[x]]--;
    num[--cnt[x]]++;
    if (num[mx] == 0) mx--;  // 有 mx 个的，一种都没有了。x 刚从 mx 个变成 mx - 1 个，所以只会少 1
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
    for (int i = 1; i <= n; i++) cin >> a[i];
    // 数最大 10^9，不能直接当下标。换成第几小
    vector<int> all(a + 1, a + n + 1);
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    for (int i = 1; i <= n; i++) a[i] = lower_bound(all.begin(), all.end(), a[i]) - all.begin();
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
        ans[id] = -mx;
    }
    for (int i = 0; i < m; i++) cout << ans[i] << "\n";
    return 0;
}
