// 最小生成树模板（Kruskal）：无向图有 n 个点、m 条边，选一些边把所有点连起来，长度的和最小是多少。连不起来输出 orz
// 对应原库：class061/Code01_Kruskal.java
// 测试链接：https://www.luogu.com.cn/problem/P3366 （整个文件直接提交）
//
// 输入：第一行 n m；接下来 m 行，每行 u v w（1 <= n <= 5000，1 <= m <= 200000，1 <= w <= 10000）
// 输出：长度的和，或者 orz
// 样例输入：
// 4 5
// 1 2 2
// 1 3 2
// 1 4 3
// 2 3 4
// 3 4 3
// 样例输出：
// 7

#include <bits/stdc++.h>
using namespace std;

const int N = 5005, M = 200005;
struct Edge {
    int u, v, w;
} e[M];
int fa[N];

int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; i++) cin >> e[i].u >> e[i].v >> e[i].w;
    sort(e, e + m, [](const Edge& a, const Edge& b) { return a.w < b.w; });  // 从短到长，能用短的就用短的
    for (int i = 1; i <= n; i++) fa[i] = i;
    int sum = 0, used = 0;  // sum 最多 4999 * 10000，int 放得下
    for (int i = 0; i < m; i++) {
        int x = find(e[i].u), y = find(e[i].v);
        if (x == y) continue;  // 两头已经连着了，再加这条边就会出现环，白白浪费
        fa[x] = y;
        sum += e[i].w;
        used++;
    }
    // n 个点连起来，正好要 n - 1 条边。不够，说明有的点怎么都连不上
    if (used == n - 1) cout << sum << "\n";
    else cout << "orz\n";
    return 0;
}
