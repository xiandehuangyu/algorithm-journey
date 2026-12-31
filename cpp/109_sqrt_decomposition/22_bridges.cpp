// n 座岛，m 座桥，每座桥有限重。q 件事：把一座桥的限重改掉；
// 或者问，一辆重 w 的车，从 s 号岛出发，能到几座岛（s 自己也算）
// 对应原库：class174/Code04_Bridge1.java、class174/Code04_Bridge2.java
// 测试链接：https://www.luogu.com.cn/problem/P5443
//
// 输入：第一行 n（最大 5 万）、m（最大 10^5，可能是 0）；后面 m 行，每行 u、v、d：u 和 v 之间有一座桥，限重 d
//       然后是 q（最大 10^5）；后面 q 行，有两种：
//       1 b r：第 b 座桥，限重改成 r
//       2 s w：重 w 的车，从 s 号岛出发，能到几座岛。限重不小于 w 的桥，才能走
//       限重和车重都在 1 到 10^9 之间
// 输出：每问一行，能到几座岛
// 样例输入：
// 3 4
// 1 2 5
// 2 3 2
// 3 1 4
// 2 3 8
// 5
// 2 1 5
// 1 4 1
// 2 2 5
// 1 1 1
// 2 3 2
// 样例输出：
// 3
// 2
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 50005, M = 100005, B = 900;  // B：一块放几件事

int n, m, q;
int u[M], v[M], w[M];  // 每座桥
int ord[M];            // 桥的编号，按限重从大到小排
bool chg[M];           // 这一块里，会不会改到这座桥
int now[M];            // 会改到的桥，在问的那个时候，限重是多少
int op[M], x[M], y[M], ans[M];

int f[N], sz[N];  // 上一级是谁；这一堆有几座岛
int st[N], top;   // 每合并一次，记下谁挂到了别人下面

int find(int a) {
    while (f[a] != a) a = f[a];
    return a;
}

void merge(int e) {
    int a = find(u[e]), b = find(v[e]);
    if (a == b) return;
    if (sz[a] < sz[b]) swap(a, b);
    f[b] = a, sz[a] += sz[b];
    st[++top] = b;
}

void undo() {
    int b = st[top--], a = f[b];
    f[b] = b, sz[a] -= sz[b];
}

bool heavier(int a, int b) { return w[a] > w[b]; }

// 做第 l 件到第 r - 1 件事
void work(int l, int r) {
    vector<int> upd, ask;
    for (int i = l; i < r; i++)
        if (op[i] == 1) {
            upd.push_back(i);
            chg[x[i]] = true;
        } else {
            ask.push_back(i);
        }
    sort(ask.begin(), ask.end(), [](int a, int b) { return y[a] > y[b]; });  // 车从重到轻，能走的桥越来越多
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    top = 0;
    int j = 0;
    for (int i : ask) {
        // 这一块里不会改的桥：能走的都连上，后面更轻的车也都能走，不用退
        for (; j < m && w[ord[j]] >= y[i]; j++)
            if (!chg[ord[j]]) merge(ord[j]);
        // 会改的桥：看问的那个时候，限重是多少。能走的先连上，问完就退掉
        int old = top;
        for (int t : upd) now[x[t]] = w[x[t]];
        for (int t : upd)
            if (t < i) now[x[t]] = y[t];
        for (int t : upd)
            if (now[x[t]] >= y[i]) merge(x[t]);
        ans[i] = sz[find(x[i])];
        while (top > old) undo();
    }
    // 这一块做完了，真的改掉。没改的还是排好的，改了的重新排，再合起来
    auto mid = stable_partition(ord, ord + m, [](int e) { return !chg[e]; });
    for (int t : upd) w[x[t]] = y[t], chg[x[t]] = false;
    sort(mid, ord + m, heavier);
    inplace_merge(ord, mid, ord + m, heavier);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < m; i++) cin >> u[i] >> v[i] >> w[i], ord[i] = i;
    sort(ord, ord + m, heavier);
    cin >> q;
    for (int i = 0; i < q; i++) {
        cin >> op[i] >> x[i] >> y[i];
        if (op[i] == 1) x[i]--;  // 桥从 0 开始编号
    }
    for (int l = 0; l < q; l += B) work(l, min(q, l + B));
    for (int i = 0; i < q; i++)
        if (op[i] == 2) cout << ans[i] << "\n";
    return 0;
}
