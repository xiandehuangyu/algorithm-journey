// n 个数，问 m 次：第 l 个到第 r 个里，能不能挑出两个（可以是同一个），让它们的差、和、积、商正好是 x
// 对应原库：class179/Code08_YnoiCornfield1.java、class179/Code08_YnoiCornfield2.java
// 测试链接：https://www.luogu.com.cn/problem/P5355
//
// 输入：第一行 n、m；第二行 n 个数（至少是 1）；后面 m 行，每行 op、l、r、x。op 是 1 看差，2 看和，3 看积，4 看商。
//       所有的数都不超过 10^5，x 可以是 0
// 输出：每问一行，能就打印 yuno，不能就打印 yumi
// 样例输入：
// 5 5
// 1 1 2 3 4
// 4 1 1 1
// 1 1 2 2
// 3 1 1 1
// 3 5 5 16
// 1 2 3 4
// 样例输出：
// yuno
// yumi
// yuno
// yuno
// yumi

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, V = 100000, K = 317;  // K：除法里，x 比它小的，另外算

int n, m, B;
int a[N];
struct Ask {
    int l, r, op, x, id;
} q[N];
vector<Ask> small[K];  // small[x]：问商是 x 的
int cnt[V + 1];
bitset<V + 1> f, g;  // f 的第 v 位：窗口里有没有 v。g 是反过来的：第 V - v 位，才是有没有 v
int last[V + 1];     // 除法用的：v 最后一次出现在第几个位置
bool ans[N];

void add(int v) {
    if (++cnt[v] == 1) f[v] = g[V - v] = 1;
}

void del(int v) {
    if (--cnt[v] == 0) f[v] = g[V - v] = 0;
}

bool ask(int op, int x) {
    if (op == 1) return (f & (f >> x)).any();        // 第 v 位和第 v + x 位，都是 1
    if (op == 2) return (f & (g >> (V - x))).any();  // 有 v，也有 x - v
    if (op == 3) {
        for (int i = 1; i * i <= x; i++)
            if (x % i == 0 && f[i] && f[x / i]) return true;
        return false;
    }
    for (int i = 1; i * x <= V; i++)  // x 不小于 K，所以最多走 315 步
        if (f[i] && f[i * x]) return true;
    return false;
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
    int c = 0;
    for (int i = 0; i < m; i++) {
        int op, l, r, x;
        cin >> op >> l >> r >> x;
        if (op == 4 && x < K) small[x].push_back({l, r, op, x, i});
        else q[c++] = {l, r, op, x, i};
    }
    B = max(1, int(n / sqrt(m)));
    sort(q, q + c, before);
    int l = 1, r = 0;
    for (int i = 0; i < c; i++) {
        auto [s, e, op, x, id] = q[i];
        while (l > s) add(a[--l]);
        while (r < e) add(a[++r]);
        while (l < s) del(a[l++]);
        while (r > e) del(a[r--]);
        ans[id] = ask(op, x);
    }
    // 商很小：一种 x 从头到尾走一遍。商是 0 的不用算，数都至少是 1，一定不能
    for (int x = 1; x < K; x++) {
        if (small[x].empty()) continue;
        sort(small[x].begin(), small[x].end(), [](const Ask& p, const Ask& t) { return p.r < t.r; });
        fill(last, last + V + 1, 0);
        int far = 0, i = 0;  // far：到 i 为止，已经找到的那些对里，靠左的一个最靠右在哪里
        for (auto& [s, e, op, y, id] : small[x]) {
            while (i < e) {
                int v = a[++i];
                last[v] = i;
                if (v * x <= V) far = max(far, last[v * x]);
                if (v % x == 0) far = max(far, last[v / x]);
            }
            ans[id] = s <= far;
        }
    }
    for (int i = 0; i < m; i++) cout << (ans[i] ? "yuno" : "yumi") << "\n";
    return 0;
}
