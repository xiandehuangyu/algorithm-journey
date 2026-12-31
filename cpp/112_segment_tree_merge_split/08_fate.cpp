// 一棵树有 n 个点，1 号是根。每条边要定成"重要"或者"不重要"。
// 有 m 条要求，每条给出 u 和 v，u 在 v 的上面：从 u 到 v 的路上，至少有一条边是重要的。
// 有几种定法，能让所有的要求都满足？输出除以 998244353 的余数
// 对应原库：class182/Code03_Fate1.java、class182/Code03_Fate2.java
// 测试链接：https://www.luogu.com.cn/problem/P6773
//
// 输入：第一行 n（最大 50 万）；后面 n - 1 行，每行两个点，之间有一条边；
//       然后一行 m（0 到 50 万）；再 m 行，每行 u 和 v，可能有重复的
// 输出：一个数
// 样例输入：
// 5
// 1 2
// 2 3
// 3 4
// 3 5
// 2
// 1 3
// 2 5
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 998244353;
const int N = 500005, T = N * 20;  // 一个点一条线，下标从 0 到 50 万，最多 20 格

int n, m, fa[N], dep[N];
vector<int> g[N];
int need[N];  // need[v]：下面那头是 v 的要求里，上面那头最深的，深度是几。没有要求就是 0
int root[N];  // u 的线段树，下标是深度 d，里面放：u 的子树里，还没满足的要求，上面那头最深的是 d，有几种定法
int ls[T], rs[T], tot;
ll sum[T], tag[T];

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
    sum[i] = tag[i] = 1;
    if (l == r) return i;
    int mid = (l + r) / 2;
    if (x <= mid) ls[i] = build(l, mid, x);
    else rs[i] = build(mid + 1, r, x);
    return i;
}

// 下标从 0 到 x 的，加起来是多少
ll ask(int i, int l, int r, int x) {
    if (!i || r <= x) return sum[i];
    push(i);
    int mid = (l + r) / 2;
    if (x <= mid) return ask(ls[i], l, mid, x);
    return (sum[ls[i]] + ask(rs[i], mid + 1, r, x)) % MOD;
}

// mulp：p 里的每个数要乘几，下标比 l 小的格子已经算进去了；mulq 是 q 里的
int merge(int p, int q, int l, int r, ll mulp, ll mulq) {
    if (!p || !q) {
        timesAll(p, mulp), timesAll(q, mulq);
        return p + q;
    }
    if (l == r) {  // p 正好是这个深度，q 不比它深；或者 q 正好是这个深度，p 比它浅
        sum[p] = (sum[p] * (mulp + sum[q]) + sum[q] * mulq) % MOD;
        return p;
    }
    push(p), push(q);
    int mid = (l + r) / 2;
    ll pl = sum[ls[p]], ql = sum[ls[q]];  // 往下合并会改掉，先记下来
    ls[p] = merge(ls[p], ls[q], l, mid, mulp, mulq);
    rs[p] = merge(rs[p], rs[q], mid + 1, r, (mulp + ql) % MOD, (mulq + pl) % MOD);  // 左边一半都比自己浅
    sum[p] = (sum[ls[p]] + sum[rs[p]]) % MOD;
    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> order = {1};
    dep[1] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : g[u])
            if (v != fa[u]) fa[v] = u, dep[v] = dep[u] + 1, order.push_back(v);
    }
    cin >> m;
    while (m--) {
        int u, v;
        cin >> u >> v;
        need[v] = max(need[v], dep[u]);  // 下面那头一样的，最难满足的是上面那头最深的，别的跟着就满足了
    }
    for (int i = 1; i <= n; i++) root[i] = build(0, n, need[i]);
    for (int i = n - 1; i >= 1; i--) {
        int v = order[i], u = fa[v];
        // 中间这条边是重要的：v 里欠的全都满足了。欠的比 u 还深的（或者就是 u），已经来不及了，不能算
        ll all = ask(root[v], 0, n, dep[u]);
        root[u] = merge(root[u], root[v], 0, n, all, 0LL);  // 写成 0，类型对不上，会跑去用 std::merge
    }
    cout << ask(root[1], 0, n, 0) << "\n";  // 下标 0：什么都不欠
    return 0;
}
