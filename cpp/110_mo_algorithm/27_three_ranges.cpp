// n 个数，问 m 次，每次给三段。三段里都有的数，三段各拿掉一个，一直拿到没有为止，三段一共还剩几个。
// 每一问都是重新开始的，不会真的拿掉
// 对应原库：class179/Code07_RabbitHole1.java、class179/Code07_RabbitHole2.java
// 测试链接：https://www.luogu.com.cn/problem/P4688
//
// 输入：第一行 n、m（最大都是 10^5）；第二行 n 个数（1 到 10^9）；后面 m 行，每行 l1、r1、l2、r2、l3、r3
// 输出：每问一行，一共还剩几个
// 样例输入：
// 5 2
// 1 2 2 3 3
// 1 2 2 3 3 4
// 1 5 1 5 1 5
// 样例输出：
// 3
// 0

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, T = 5000;  // T：一批做几问。全都一起做，内存放不下

int n, m, B;
int a[N];  // 换成：比它小的有几个。这也是它在位图里的第一个位置
struct Ask {
    int l, r, id;
} q[3 * T];
int cnt[N], len[T];
bitset<N> now, both[T];  // now：窗口的位图；both[i]：这一批第 i 问，做过的几段都有的

// 一样的数，第几个就放在第几个位置。这样位图也能记住有几个
void add(int x) { now[x + cnt[x]++] = 1; }
void del(int x) { now[x + --cnt[x]] = 0; }

bool before(const Ask& x, const Ask& y) {
    int s = x.l / B, t = y.l / B;
    if (s != t) return s < t;
    return s % 2 ? x.r > y.r : x.r < y.r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    vector<int> all;
    for (int i = 1; i <= n; i++) cin >> a[i], all.push_back(a[i]);
    sort(all.begin(), all.end());  // 不去重，给一样的数留好位置
    for (int i = 1; i <= n; i++) a[i] = lower_bound(all.begin(), all.end(), a[i]) - all.begin();
    int l = 1, r = 0;
    for (int from = 0; from < m; from += T) {
        int k = min(T, m - from), c = 0;
        for (int i = 0; i < k; i++) {
            both[i].set();
            len[i] = 0;
            for (int j = 0; j < 3; j++) {
                int x, y;
                cin >> x >> y;
                len[i] += y - x + 1;
                q[c++] = {x, y, i};  // 三段拆开，当成三问
            }
        }
        B = max(1, int(n / sqrt(c)));
        sort(q, q + c, before);
        for (int i = 0; i < c; i++) {
            auto [x, y, id] = q[i];
            while (l > x) add(a[--l]);
            while (r < y) add(a[++r]);
            while (l < x) del(a[l++]);
            while (r > y) del(a[r--]);
            both[id] &= now;
        }
        for (int i = 0; i < k; i++) cout << len[i] - 3 * (int)both[i].count() << "\n";
    }
    return 0;
}
