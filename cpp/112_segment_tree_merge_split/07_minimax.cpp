// 一棵树有 n 个点，1 号是根，每个点最多两个孩子。叶子上写着数，都不一样。
// 不是叶子的点：只有一个孩子，数就和孩子一样；有两个孩子，有 p 的可能是大的那个，1 - p 的可能是小的那个。
// 根上的数一共有几种可能，从小到大排好，第 i 种是 V，可能性是 D。
// 求所有的 i * V * D * D 加起来，除以 998244353 的余数
// 对应原库：class182/Code02_Minimax1.java、class182/Code02_Minimax2.java
// 测试链接：https://www.luogu.com.cn/problem/P5298
//
// 输入：第一行 n（最大 30 万）；第二行 n 个数，是每个点的父亲，根的父亲写 0；
//       第三行 n 个数：叶子上是它的数（1 到 10^9）；别的点上是 p * 10000（1 到 9999）
// 输出：一个数
// 样例输入：
// 3
// 0 1 1
// 5000 1 2
// 样例输出：
// 748683266

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 998244353;
const int N = 300005, T = N / 2 * 19;  // 每个点最多两个孩子，所以叶子最多 15 万个。一个叶子一条线，最多 19 格

int n, fa[N], val[N];
vector<int> g[N], b;  // b[i - 1]：第 i 小的数
int root[N];          // u 的线段树，下标 i 上放的是：u 的数正好是第 i 小的数，可能性有多大
int ls[T], rs[T], tot;
ll sum[T], tag[T];  // tag[i]：下面每个数都还要乘几
ll big, small;      // 正在合并的这个点：选大的那个，可能性有多大；选小的那个，有多大

ll power(ll x, ll k) {
    ll res = 1;
    for (; k; k >>= 1, x = x * x % MOD)
        if (k & 1) res = res * x % MOD;
    return res;
}

void timesAll(int i, ll v) {
    sum[i] = sum[i] * v % MOD;
    tag[i] = tag[i] * v % MOD;
}

void push(int i) {
    if (tag[i] == 1) return;
    timesAll(ls[i], tag[i]), timesAll(rs[i], tag[i]);
    tag[i] = 1;
}

int build(int l, int r, int x) {
    int i = ++tot;
    sum[i] = tag[i] = 1;  // 叶子的数是定好的，可能性是 1。乘法的懒标记，没有欠的时候是 1，不是 0
    if (l == r) return i;
    int mid = (l + r) / 2;
    if (x <= mid) ls[i] = build(l, mid, x);
    else rs[i] = build(mid + 1, r, x);
    return i;
}

// p、q 是两个孩子的树。mulp：p 里的每个数要乘几，外面的格子已经算进去了；mulq 是 q 里的
int merge(int p, int q, ll mulp, ll mulq) {
    if (!p || !q) {
        timesAll(p, mulp), timesAll(q, mulq);  // 只有一边有：整段乘上同一个数，不用往下走
        return p + q;
    }
    // 叶子上的数都不一样，两边不会走到同一个叶子，所以不用写 l == r 的情况
    push(p), push(q);
    ll pl = sum[ls[p]], pr = sum[rs[p]];  // 往下合并会改掉，先记下来
    ll ql = sum[ls[q]], qr = sum[rs[q]];
    // 左边一半：对方在右边一半的，都比我大，选小的那个才是我。右边一半反过来
    ls[p] = merge(ls[p], ls[q], (mulp + small * qr) % MOD, (mulq + small * pr) % MOD);
    rs[p] = merge(rs[p], rs[q], (mulp + big * ql) % MOD, (mulq + big * pl) % MOD);
    sum[p] = (sum[ls[p]] + sum[rs[p]]) % MOD;
    return p;
}

// 把每个叶子上的可能性拿出来，算答案
ll collect(int i, int l, int r) {
    if (!i) return 0;
    if (l == r) return (ll)l * b[l - 1] % MOD * sum[i] % MOD * sum[i] % MOD;
    push(i);
    int mid = (l + r) / 2;
    return (collect(ls[i], l, mid) + collect(rs[i], mid + 1, r)) % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> fa[i];
        if (fa[i]) g[fa[i]].push_back(i);
    }
    for (int i = 1; i <= n; i++) {
        cin >> val[i];
        if (g[i].empty()) b.push_back(val[i]);
    }
    sort(b.begin(), b.end());
    int s = b.size();
    ll inv = power(10000, MOD - 2);  // 除以 10000，就是乘它的逆元，和第 63 章一样
    vector<int> order = {1};
    for (int i = 0; i < (int)order.size(); i++)
        for (int v : g[order[i]]) order.push_back(v);
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], f = fa[u];
        if (g[u].empty()) {
            int x = lower_bound(b.begin(), b.end(), val[u]) - b.begin() + 1;  // 离散化：第几小的数
            root[u] = build(1, s, x);
        }
        if (!root[f]) {
            root[f] = root[u];  // 第一个孩子（也可能是唯一的一个）：直接拿过来
        } else {
            big = val[f] * inv % MOD, small = (1 - big + MOD) % MOD;
            root[f] = merge(root[f], root[u], 0, 0);
        }
    }
    cout << collect(root[1], 1, s) << "\n";
    return 0;
}
