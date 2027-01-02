// 无向连通图，选最少的边把所有点连起来。在边数最少的前提下，让最长的那条边尽量短。输出选了几条边、最长的有多长
// 对应原库：class061/Code05_BusyCities.java
// 测试链接：https://www.luogu.com.cn/problem/P2330 （整个文件直接提交）
//
// 输入：第一行 n m；接下来 m 行，每行 u v c（1 <= n <= 300，1 <= m <= 8000，1 <= c <= 10000）
// 输出：选了几条边、最长的边
// 样例输入：
// 4 5
// 1 2 3
// 1 4 5
// 2 4 7
// 2 3 6
// 3 4 8
// 样例输出：
// 3 6

#include <bits/stdc++.h>
using namespace std;

const int N = 305, M = 8005;
array<int, 3> e[M];  // {长度, 两头}
int fa[N];

int find(int x) { return x == fa[x] ? x : fa[x] = find(fa[x]); }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; i++) cin >> e[i][1] >> e[i][2] >> e[i][0];
    sort(e, e + m);
    for (int i = 1; i <= n; i++) fa[i] = i;
    int longest = 0;
    for (int i = 0; i < m; i++) {
        int x = find(e[i][1]), y = find(e[i][2]);
        // 边是从短到长加的，所以最后一条真的用上的，就是最长的，直接覆盖，不用取最大值
        if (x != y) fa[x] = y, longest = e[i][0];
    }
    cout << n - 1 << " " << longest << "\n";
    return 0;
}
