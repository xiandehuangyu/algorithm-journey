// n 个数，m 件事：问第 l 个到第 r 个里，每种数出现的次数放在一起，最小的、没有出现过的正整数是几；或者把第 p 个改成 x
// 对应原库：class176/Code08_MachineLearning1.java、class176/Code08_MachineLearning2.java
// 测试链接：https://www.luogu.com.cn/problem/CF940F
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数（1 到 10^9）；后面 m 行，有两种：
//       1 l r：问第 l 个到第 r 个
//       2 p x：第 p 个改成 x（1 到 10^9）
// 输出：每问一行，最小的没有出现过的次数
// 样例输入：
// 10 4
// 1 2 3 1 1 2 2 2 9 9
// 1 1 1
// 1 2 8
// 2 7 1
// 1 2 8
// 样例输出：
// 2
// 3
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, m, B;
int a[N];
struct Ask {
    int l, r, t, id;
} q[N];
struct Change {
    int p, c;
} ch[N];
int qs, cs;
int cnt[2 * N];  // cnt[x]：x 有几个。原来的数，加上改成的数，最多 20 万种
int num[N];      // num[c]：正好有 c 个的数，有几种
int ans[N];

void add(int x) {
    num[cnt[x]]--;
    num[++cnt[x]]++;
}

void del(int x) {
    num[cnt[x]]--;
    num[--cnt[x]]++;
}

void change(int i, int l, int r) {
    auto& [p, c] = ch[i];
    if (l <= p && p <= r) del(a[p]), add(c);
    swap(a[p], c);
}

bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    s = x.r / B, t = y.r / B;
    if (s != t) return s < t;
    return s % 2 ? x.t > y.t : x.t < y.t;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) cin >> a[i];
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1) q[qs] = {x, y, cs, qs}, qs++;
        else ch[++cs] = {x, y};
    }
    // 换成第几小。以后要改成的数，也要一起排进去
    vector<int> all(a + 1, a + n + 1);
    for (int i = 1; i <= cs; i++) all.push_back(ch[i].c);
    sort(all.begin(), all.end());
    all.erase(unique(all.begin(), all.end()), all.end());
    auto rk = [&](int x) { return int(lower_bound(all.begin(), all.end(), x) - all.begin()); };
    for (int i = 1; i <= n; i++) a[i] = rk(a[i]);
    for (int i = 1; i <= cs; i++) ch[i].c = rk(ch[i].c);
    B = max(1, int(pow(n, 2.0 / 3)));
    sort(q, q + qs, before);
    int l = 1, r = 0, t = 0;
    for (int i = 0; i < qs; i++) {
        auto [x, y, z, id] = q[i];
        while (l > x) add(a[--l]);
        while (r < y) add(a[++r]);
        while (l < x) del(a[l++]);
        while (r > y) del(a[r--]);
        while (t < z) change(++t, l, r);
        while (t > z) change(t--, l, r);
        // 从 1 开始一个一个试。1 + 2 + 3 + … 不会超过 n，所以最多试 450 次左右
        int c = 1;
        while (num[c] > 0) c++;
        ans[id] = c;
    }
    for (int i = 0; i < qs; i++) cout << ans[i] << "\n";
    return 0;
}
