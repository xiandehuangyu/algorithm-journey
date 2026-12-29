// n 个点，m 条边，一开始都没有颜色。一共 k 种颜色，涂 q 次，每次把第 e 条边涂成颜色 c
// 要求：不管看哪一种颜色，只留下这种颜色的边，都能把点分成两队，每条边的两头不在同一队
// 涂了以后还满足要求，就涂上，打印 YES；不满足，这一次就不涂，边还是原来的颜色，打印 NO
// 对应原库：class166/Code07_PaintingEdges1.java、class166/Code07_PaintingEdges2.java
// 测试链接：https://www.luogu.com.cn/problem/CF576E
//
// 输入：第一行 n、m（最大都是 50 万）、k（最大 50）、q（最大 50 万）；下面 m 行，每行两个点；
//       下面 q 行，每行 e c
// 输出：q 行，每行 YES 或者 NO
// 样例输入：
// 3 3 2 5
// 1 2
// 2 3
// 1 3
// 1 1
// 2 1
// 3 2
// 3 1
// 2 2
// 样例输出：
// YES
// YES
// YES
// NO
// YES

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;

int n, m, k, q;
int a[N], b[N];
int e[N], c[N];  // 第 i 次，要把第 e[i] 条边涂成 c[i]。没有涂成，c[i] 就改成它原来的颜色
int now[N];      // 每条边现在的颜色，0 是没有颜色
int nxt[N];      // nxt[i]：第 i 次涂的那条边，下一次是第几次又要涂它
bool ans[N];
vector<int> g[N << 2];

// 每种颜色一个并查集。d[z][x]：颜色 z 里，x 和 f[z][x] 是同一队（0），还是不同队（1）
int f[51][N], sz[51][N];
bool d[51][N];
vector<pair<int, int>> st;  // 哪种颜色里，谁挂到了别人下面

// 颜色 z 里，x 的头是谁；x 和头是同一队（0），还是不同队（1）
pair<int, int> find(int z, int x) {
    int s = 0;
    while (f[z][x] != x) s ^= d[z][x], x = f[z][x];
    return {x, s};
}

// 颜色 z 里，x 和 y 要分在两队。做不到，返回 false
bool split(int z, int x, int y) {
    auto [p, s] = find(z, x);
    auto [r, t] = find(z, y);
    if (p == r) return s != t;
    if (sz[z][p] < sz[z][r]) swap(p, r);
    f[z][r] = p, sz[z][p] += sz[z][r];
    d[z][r] = s ^ t ^ 1;  // x 和 y 不同队，推出来两个头是不是同队
    st.push_back({z, r});
    return true;
}

void undo() {
    auto [z, r] = st.back();
    st.pop_back();
    sz[z][f[z][r]] -= sz[z][r];
    f[z][r] = r, d[z][r] = 0;
}

void add(int i, int l, int r, int x, int y, int id) {
    if (x > y) return;
    if (x <= l && r <= y) {
        g[i].push_back(id);
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) add(i << 1, l, mid, x, y, id);
    if (y > mid) add(i << 1 | 1, mid + 1, r, x, y, id);
}

void go(int i, int l, int r) {
    size_t old = st.size();
    // 挂在这里的，都是更早的那几次。它们涂没涂成，早就知道了，c 里已经是真正的颜色
    for (int id : g[i])
        if (c[id]) split(c[id], a[e[id]], b[e[id]]);
    if (l == r) {
        ans[l] = split(c[l], a[e[l]], b[e[l]]);
        if (ans[l]) now[e[l]] = c[l];
        else c[l] = now[e[l]];  // 没有涂成，后面的时间里，它还是原来的颜色
    } else {
        int mid = (l + r) >> 1;
        go(i << 1, l, mid);
        go(i << 1 | 1, mid + 1, r);
    }
    while (st.size() > old) undo();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> k >> q;
    for (int i = 1; i <= m; i++) cin >> a[i] >> b[i];
    for (int i = 1; i <= q; i++) cin >> e[i] >> c[i];
    vector<int> last(m + 1, q + 1);
    for (int i = q; i >= 1; i--) nxt[i] = last[e[i]], last[e[i]] = i;
    // 第 i 次涂完，到下一次又要涂它之前，这条边是什么颜色，都是第 i 次定的
    for (int i = 1; i <= q; i++) add(1, 1, q, i + 1, nxt[i] - 1, i);
    for (int z = 1; z <= k; z++)
        for (int i = 1; i <= n; i++) f[z][i] = i, sz[z][i] = 1;
    go(1, 1, q);
    for (int i = 1; i <= q; i++) cout << (ans[i] ? "YES\n" : "NO\n");
    return 0;
}
