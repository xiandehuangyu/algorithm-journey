// n 个宝藏，每个有四个坐标和一个价值。随便什么顺序拿，但是后拿的，四个坐标都不能比前一个小。
// 价值加起来最大是多少；拿到最大的方案有几种
// 对应原库：class171/Code06_Treasure1.java、class171/Code06_Treasure2.java
// 测试链接：https://www.luogu.com.cn/problem/P4849
//
// 输入：第一行 n（最大 8 万）、m（坐标最大是几，用不上）；后面 n 行，每行 a、b、c、d、v：四个坐标和价值（1 到 10^9）
// 输出：第一行，最大的总价值；第二行，有几种方案，对 998244353 取余
// 样例输入：
// 5 5
// 1 1 1 1 5
// 2 2 2 2 4
// 1 1 2 2 3
// 3 1 3 1 10
// 5 5 5 5 1
// 样例输出：
// 16
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 80005, MOD = 998244353;

int n, m;
struct Node {
    int a, b, c, d, v;
    int id;
    bool left;  // 在外层的左半边吗
} a[N], b[N];
struct Best {
    long long sum;  // 价值最大是多少
    int cnt;        // 有几种
} f[N], t[N];

void upd(Best& x, const Best& y) {
    if (y.sum > x.sum) x = y;
    else if (y.sum == x.sum) x.cnt = (x.cnt + y.cnt) % MOD;
}

void add(int p, const Best& x) {
    for (; p <= m; p += p & -p) upd(t[p], x);
}

void clear(int p) {
    for (; p <= m; p += p & -p) t[p] = {0, 0};
}

Best ask(int p) {
    Best x = {0, 0};
    for (; p; p -= p & -p) upd(x, t[p]);
    return x;
}

bool byB(const Node& p, const Node& q) { return p.b < q.b; }
bool byC(const Node& p, const Node& q) { return p.c < q.c; }

// 里层：只让外层左半边的，去更新外层右半边的
void inner(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    inner(l, mid);
    inner(mid + 1, r);
    int i = l;
    for (int j = mid + 1; j <= r; j++) {
        for (; i <= mid && b[i].c <= b[j].c; i++)
            if (b[i].left) add(b[i].d, f[b[i].id]);
        if (b[j].left) continue;
        Best x = ask(b[j].d);
        upd(f[b[j].id], {x.sum + b[j].v, x.cnt});
    }
    while (i > l)
        if (b[--i].left) clear(b[i].d);
    inplace_merge(b + l, b + mid + 1, b + r + 1, byC);
}

void outer(int l, int r) {
    if (l == r) return;
    int mid = (l + r) / 2;
    outer(l, mid);
    for (int i = l; i <= r; i++) b[i] = a[i], b[i].left = i <= mid;
    stable_sort(b + l, b + r + 1, byB);
    inner(l, r);
    outer(mid + 1, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    vector<int> ds;
    for (int i = 1; i <= n; i++) {
        cin >> a[i].a >> a[i].b >> a[i].c >> a[i].d >> a[i].v;
        ds.push_back(a[i].d);
    }
    sort(ds.begin(), ds.end());
    ds.erase(unique(ds.begin(), ds.end()), ds.end());
    m = ds.size();
    sort(a + 1, a + n + 1, [](const Node& p, const Node& q) {
        return tie(p.a, p.b, p.c, p.d) < tie(q.a, q.b, q.c, q.d);
    });
    for (int i = 1; i <= n; i++) {
        a[i].d = lower_bound(ds.begin(), ds.end(), a[i].d) - ds.begin() + 1;
        a[i].id = i;
        f[i] = {a[i].v, 1};
    }
    outer(1, n);
    Best all = {0, 0};
    for (int i = 1; i <= n; i++) upd(all, f[i]);
    cout << all.sum << "\n" << all.cnt << "\n";
    return 0;
}
