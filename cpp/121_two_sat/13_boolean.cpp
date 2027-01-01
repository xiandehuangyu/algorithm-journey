// 有 n 个数，每个不是 0 就是 1。有 m 条要求，每条是：第 u 个数是 x，第 v 个数是 y，这两句话，要对就都对，要错就都错。
// 有 q 问，每问给 l 和 r：把第 l 条到第 r 条要求切成几段，每一段里的要求都能一起成立，最少切成几段
// 对应原库：class197/Code05_Boolean1.java、class197/Code05_Boolean2.java
// 测试链接：https://www.luogu.com.cn/problem/P7843
//
// 输入：第一行 n（最大 10 万）、m（最大 60 万）、q（最大 100 万）；后面 m 行，每行 u x v y；后面 q 行，每行 l r
// 输出：每问一行，打印最少切成几段；怎么切都不行，打印 -1
// 样例输入：
// 3 4 2
// 1 0 2 0
// 1 1 3 0
// 3 0 2 0
// 1 1 2 1
// 1 3
// 3 4
// 样例输出：
// 2
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, M = 600005;

int n, m, q;
int a[M], b[M];   // 第 i 条要求：a[i] 和 b[i] 这两个点，要选就都选。第 u 个数是 x，是点 2u + x
int lone[M];      // 前 i 条里，有几条是自己一条就不可能成立的
int to[20][M];    // to[0][i]：从第 i 条开始，往后一条一条地加，加到第几条就不行了；to[j][i]：这样跳 2^j 次
int f[N], sz[N];  // 并查集，不压缩路径，可以退回去
vector<int> st;   // 每合并一次，就记下是谁挂到了别人下面

int find(int x) {
    while (f[x] != x) x = f[x];
    return x;
}

void join(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return;
    if (sz[x] < sz[y]) swap(x, y);
    f[y] = x, sz[x] += sz[y];
    st.push_back(y);
}

// 加上第 i 条要求。加完以后，还能一起成立，就是 true
bool put(int i) {
    join(a[i], b[i]);
    join(a[i] ^ 1, b[i] ^ 1);
    return find(a[i]) != find(a[i] ^ 1);
}

void undo(size_t k) {
    while (st.size() > k) {
        int y = st.back(), x = f[y];
        st.pop_back();
        f[y] = y, sz[x] -= sz[y];
    }
}

// 算出第 l 条到第 r 条的 to[0]，都在 x～y 里。进来的时候，第 r + 1 条到第 x - 1 条，已经加好了
void solve(int l, int r, int x, int y) {
    if (l > r) return;
    int mid = (l + r) / 2;
    size_t s0 = st.size();
    for (int i = mid; i <= min(r, x - 1); i++) put(i);  // 补上这几条，第 mid 条到第 x - 1 条就都有了
    size_t s1 = st.size();
    int p = max(mid, x);
    while (p < y && put(p)) p++;  // 再往后，一条一条地加
    to[0][mid] = p;
    undo(s1);
    solve(l, mid - 1, x, p);
    undo(s0);
    for (int i = max(r + 1, x); i < p; i++) put(i);  // 第 r + 1 条到第 p - 1 条
    solve(mid + 1, r, p, y);
    undo(s0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> q;
    for (int i = 1; i <= m; i++) {
        int u, x, v, y;
        cin >> u >> x >> v >> y;
        a[i] = 2 * u + x, b[i] = 2 * v + y;
        lone[i] = lone[i - 1] + (a[i] == (b[i] ^ 1));
    }
    for (int i = 2; i <= 2 * n + 1; i++) f[i] = i, sz[i] = 1;
    solve(1, m, 1, m + 1);
    for (int j = 0; j < 20; j++) to[j][m + 1] = m + 1;
    for (int j = 1; j < 20; j++)
        for (int i = 1; i <= m; i++) to[j][i] = to[j - 1][to[j - 1][i]];
    while (q--) {
        int l, r, ans = 1;
        cin >> l >> r;
        if (lone[r] > lone[l - 1]) {
            cout << -1 << "\n";
            continue;
        }
        for (int j = 19; j >= 0; j--)
            if (to[j][l] <= r) {
                l = to[j][l];
                ans += 1 << j;
            }
        cout << ans << "\n";
    }
    return 0;
}
