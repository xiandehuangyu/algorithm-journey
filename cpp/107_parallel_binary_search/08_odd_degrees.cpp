// 有 n 个点，一开始没有边。一条一条地加 m 条边，每条有长度。每加一条，都问一次：
// 在已经有的边里，能不能选出一些，让每个点都连着奇数条选出来的边？能的话，选出来的最长的一条，最短是多长？
// 对应原库：class169/Code05_PastoralOddities1.java、class169/Code05_PastoralOddities2.java
// 测试链接：https://www.luogu.com.cn/problem/CF603E
// 测试链接：https://codeforces.com/problemset/problem/603/E
//
// 输入：第一行 n（最大 10^5）、m（最大 3 × 10^5）；后面 m 行，每行 a、b、w，a 和 b 不一样，长度 w 最大 10^9
// 输出：m 行。做不到，打印 -1
// 样例输入：
// 4 4
// 1 3 4
// 2 4 8
// 1 2 2
// 3 4 3
// 样例输出：
// -1
// 8
// 8
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, M = 300005;

int n, m;
int a[M], b[M], w[M];
int id[M], rk[M];  // id[i]：第 i 短的边，是第几条加的；rk[i]：第 i 条加的边，是第几短的
int ans[M];

int f[N], sz[N], st[N], top;
int odd;  // 有几堆，点的个数是奇数

int find(int x) {
    while (f[x] != x) x = f[x];
    return x;
}

// 用上第 i 条加的边
void use(int i) {
    int x = find(a[i]), y = find(b[i]);
    if (x == y) return;
    if (sz[x] < sz[y]) swap(x, y);
    if (sz[x] % 2 && sz[y] % 2) odd -= 2;  // 两堆都是奇数个，合起来是偶数个
    f[y] = x, sz[x] += sz[y];
    st[++top] = y;
}

// 撤回，直到只剩 k 次合并
void undo(int k) {
    while (top > k) {
        int y = st[top--], x = f[y];
        f[y] = y, sz[x] -= sz[y];
        if (sz[x] % 2 && sz[y] % 2) odd += 2;
    }
}

// 第 l 条到第 r 条，答案都在第 x 短到第 y 短的边里。第 m + 1 短是假的，意思是做不到
// 进来的时候，比第 l 条加得早、又比第 x 短还短的边，都已经用上了
void solve(int l, int r, int x, int y) {
    if (l > r) return;
    if (x == y) {
        for (int i = l; i <= r; i++) ans[i] = x;
        return;
    }
    int mid = (x + y) / 2, s0 = top;
    for (int i = x; i <= mid; i++)
        if (id[i] < l) use(id[i]);  // 比第 l 条早的，第 x 短到第 mid 短的也用上
    int s1 = top, p = l;
    for (; p <= r; p++) {  // 再一条一条地加，只用最短的 mid 条里的
        if (rk[p] <= mid) use(p);
        if (odd == 0) break;  // 从第 p 条开始，只用最短的 mid 条就够了
    }
    undo(s1);
    solve(l, p - 1, mid + 1, y);  // 第 p 条前面的，都不够。现在用上的，正好是它要的
    undo(s0);
    for (int i = l; i < p; i++)
        if (rk[i] < x) use(i);  // 补上第 l 条到第 p - 1 条里，比第 x 短还短的
    solve(p, r, x, mid);
    undo(s0);  // 变回刚进来的样子
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) cin >> a[i] >> b[i] >> w[i], id[i] = i;
    sort(id + 1, id + m + 1, [](int i, int j) { return w[i] < w[j]; });
    for (int i = 1; i <= m; i++) rk[id[i]] = i;
    for (int i = 1; i <= n; i++) f[i] = i, sz[i] = 1;
    odd = n;
    solve(1, m, 1, m + 1);
    for (int i = 1; i <= m; i++) cout << (ans[i] <= m ? w[id[ans[i]]] : -1) << "\n";
    return 0;
}
