// 一条直线上有 n 个炸弹。第 i 个在 pos[i]，能炸到离它不超过 rad[i] 的地方。一个炸弹炸了，炸到的炸弹也跟着炸。
// 先点第 i 个，一共会炸几个？把 i × 炸几个加起来，打印除以 10^9 + 7 的余数
// 对应原库：class195/Code05_Bomb1.java、class195/Code05_Bomb2.java
// 测试链接：https://www.luogu.com.cn/problem/P5025
//
// 输入：第一行 n（最大 50 万）；后面 n 行，每行 pos[i]（-10^18～10^18，越来越大）、rad[i]（0～2 × 10^18）
// 输出：一个数
// 样例输入：
// 4
// 1 1
// 5 1
// 6 5
// 15 15
// 样例输出：
// 32

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 500005, T = N * 2, MOD = 1000000007;

int n;
ll pos[N], rad[N];
int ls[T], rs[T], tot;
vector<int> g[T];  // g[u] 里有 v：u 炸了，v 也会炸
int cur[T], dfn[T], low[T], tim, sta[T], top, belong[T], cnt;
int lo[T], hi[T];  // 第几块：从这一块出发，最左边、最右边会炸到第几个炸弹

// 只要入树：这一格炸了，里面的炸弹全都炸
int build(int l, int r) {
    if (l == r) return l;
    int i = ++tot, mid = (l + r) / 2;
    ls[i] = build(l, mid);
    rs[i] = build(mid + 1, r);
    g[i].push_back(ls[i]);
    g[i].push_back(rs[i]);
    return i;
}

void toRange(int i, int l, int r, int x, int y, int v) {
    if (x <= l && r <= y) {
        g[v].push_back(i);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) toRange(ls[i], l, mid, x, y, v);
    if (y > mid) toRange(rs[i], mid + 1, r, x, y, v);
}

// 和第 117 章一样，自己开一个栈。点有 100 万个，递归会太深
void tarjan(int s) {
    vector<int> path = {s};
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
        }
        if (cur[u] < (int)g[u].size()) {
            int v = g[u][cur[u]++];
            if (!dfn[v]) path.push_back(v);
            else if (!belong[v]) low[u] = min(low[u], dfn[v]);
            continue;
        }
        if (dfn[u] == low[u]) {
            int c = ++cnt, v;
            lo[c] = n + 1, hi[c] = 0;
            do {
                v = sta[top--];
                belong[v] = c;
                if (v <= n) lo[c] = min(lo[c], v), hi[c] = max(hi[c], v);
                // 从 v 走出去的点：要么和 v 是同一块，要么在别的块里，那一块已经算好了
                for (int to : g[v]) {
                    int d = belong[to];
                    if (d) lo[c] = min(lo[c], lo[d]), hi[c] = max(hi[c], hi[d]);
                }
            } while (v != u);
        }
        path.pop_back();
        if (!path.empty()) low[path.back()] = min(low[path.back()], low[u]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> pos[i] >> rad[i];
    tot = n;
    int root = build(1, n);
    for (int i = 1; i <= n; i++) {
        int a = lower_bound(pos + 1, pos + n + 1, pos[i] - rad[i]) - pos;      // 最左边炸到第几个
        int b = upper_bound(pos + 1, pos + n + 1, pos[i] + rad[i]) - pos - 1;  // 最右边炸到第几个
        toRange(root, 1, n, a, b, i);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);
    ll ans = 0;
    for (int i = 1; i <= n; i++) {
        int c = belong[i];
        ans = (ans + (ll)i * (hi[c] - lo[c] + 1)) % MOD;  // 会炸的炸弹，一定是连着的一段
    }
    cout << ans << "\n";
    return 0;
}
