// n 只怪兽，每只有四个能力值，打败它会得到一个收益（可能是负的）。
// 随便什么顺序打，但是后打的，四个能力值都不能比前一只小。至少打一只，收益加起来最大是多少
// 对应原库：class171/Code05_Cute1.java、class171/Code05_Cute2.java
// 测试链接：https://www.luogu.com.cn/problem/P5621
//
// 输入：第一行 n（最大 5 万）；后面 n 行，每行 a、b、c、d、v：四个能力值和收益（-10^9 到 10^9）
// 输出：最大的总收益
// 样例输入：
// 5
// 1 9 3 6 233
// 0 8 3 7 666
// -3 9 4 2 810
// 2 3 3 3 -100
// 1 8 8 9 603
// 样例输出：
// 1269

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;

int n, m;
struct Node {
    int a, b, c, d, v;
    int id;
    bool left;   // 在外层的左半边吗
} a[N], b[N];    // a 一直按第一个能力值排着；b 是抄出来的，给里层随便排
long long f[N];  // 最后打的是第 i 只，收益最大是多少
long long t[N];  // 树状数组，管最大值：d 是几，f 就放在第几个位置

void add(int p, long long x) {
    for (; p <= m; p += p & -p) t[p] = max(t[p], x);
}

void clear(int p) {
    for (; p <= m; p += p & -p) t[p] = 0;
}

long long ask(int p) {
    long long s = 0;  // 前面的收益要是负的，不如不接，所以最小是 0
    for (; p; p -= p & -p) s = max(s, t[p]);
    return s;
}

bool byB(const Node& p, const Node& q) { return p.b < q.b; }
bool byC(const Node& p, const Node& q) { return p.c < q.c; }

// 里层：b[l] 到 b[r] 按第二个能力值排着。只让外层左半边的，去更新外层右半边的
void inner(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    inner(l, mid);
    inner(mid + 1, r);
    int i = l;
    for (int j = mid + 1; j <= r; j++) {
        for (; i <= mid && b[i].c <= b[j].c; i++)
            if (b[i].left) add(b[i].d, f[b[i].id]);
        if (!b[j].left) f[b[j].id] = max(f[b[j].id], ask(b[j].d) + b[j].v);
    }
    while (i > l)
        if (b[--i].left) clear(b[i].d);
    inplace_merge(b + l, b + mid + 1, b + r + 1, byC);
}

// 外层：先算完左半边的 f，再用它们更新右半边，最后算右半边
void outer(int l, int r) {
    if (l == r) return;
    int mid = (l + r) / 2;
    outer(l, mid);
    for (int i = l; i <= r; i++) b[i] = a[i], b[i].left = i <= mid;
    stable_sort(b + l, b + r + 1, byB);  // 一样大的，原来在前面的还在前面，这样左半边的才不会跑到右半边后面
    inner(l, r);
    outer(mid + 1, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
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
        f[i] = a[i].v;
    }
    outer(1, n);
    cout << *max_element(f + 1, f + n + 1) << "\n";
    return 0;
}
