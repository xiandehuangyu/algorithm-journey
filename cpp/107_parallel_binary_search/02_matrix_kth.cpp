// n 行 n 列的数，q 次问：从第 a 行第 b 列，到第 c 行第 d 列，这个矩形里第 k 小的数是几？
// 对应原库：class168/Code02_MatrixKth1.java、class168/Code02_MatrixKth2.java
// 对应原库：class168/Code02_MatrixKth3.java、class168/Code02_MatrixKth4.java
// 测试链接：https://www.luogu.com.cn/problem/P1527
//
// 输入：第一行 n（最大 500）、q（最大 6 × 10^4）；下面 n 行，每行 n 个数，在 0 到 10^9 之间；
//       后面 q 行，每行 a、b、c、d、k
// 输出：每次问，打印一行
// 样例输入：
// 2 2
// 2 1
// 3 4
// 1 2 1 2 1
// 1 1 2 2 3
// 样例输出：
// 1
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 505, Q = 60005;

int n, m;
struct Cell {
    int x, y, v;
} g[N * N];                                // 所有的格子，从小到大排好
int a[Q], b[Q], c[Q], d[Q], k[Q], ans[Q];  // 第 i 次问
int t[N][N];                               // 二维树状数组：每个格子，有没有放数

void add(int x, int y, int v) {
    for (int i = x; i <= n; i += i & -i)
        for (int j = y; j <= n; j += j & -j) t[i][j] += v;
}

int sum(int x, int y) {
    int s = 0;
    for (int i = x; i; i -= i & -i)
        for (int j = y; j; j -= j & -j) s += t[i][j];
    return s;
}

// q 里的这些问，答案都在第 l 小到第 r 小的数里。和题目 1 一样，只有数一数的办法不一样
void solve(int l, int r, const vector<int>& q) {
    if (q.empty()) return;
    if (l == r) {
        for (int i : q) ans[i] = g[l].v;
        return;
    }
    int mid = (l + r) / 2;
    for (int i = l; i <= mid; i++) add(g[i].x, g[i].y, 1);
    vector<int> L, R;
    for (int i : q) {
        int s = sum(c[i], d[i]) - sum(a[i] - 1, d[i]) - sum(c[i], b[i] - 1) + sum(a[i] - 1, b[i] - 1);
        if (k[i] <= s) L.push_back(i);
        else k[i] -= s, R.push_back(i);
    }
    for (int i = l; i <= mid; i++) add(g[i].x, g[i].y, -1);
    solve(l, mid, L);
    solve(mid + 1, r, R);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    int cnt = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) {
            int v;
            cin >> v;
            g[++cnt] = {i, j, v};
        }
    sort(g + 1, g + cnt + 1, [](const Cell& p, const Cell& q) { return p.v < q.v; });
    vector<int> q;
    for (int i = 1; i <= m; i++) cin >> a[i] >> b[i] >> c[i] >> d[i] >> k[i], q.push_back(i);
    solve(1, cnt, q);
    for (int i = 1; i <= m; i++) cout << ans[i] << "\n";
    return 0;
}
