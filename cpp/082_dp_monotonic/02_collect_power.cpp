// n 行 m 列，有 k 个格子里有能量。从第一行的随便哪一格出发，每次往下一行，同时可以往左或者往右，最多 t 格。最多收集多少
// 对应原库：class130/Code02_CollectDown.java
// 测试链接：https://www.luogu.com.cn/problem/P3800
//
// 输入：第一行 n m k t；接着 k 行，每行 x y v，第 x 行第 y 列有 v 个能量。都不超过 4000，v 不超过 100
// 输出：最多收集多少
// 样例输入：
// 3 3 4 1
// 1 1 3
// 1 2 1
// 2 2 3
// 3 3 3
// 样例输出：
// 9

#include <bits/stdc++.h>
using namespace std;

const int N = 4005;
int n, m, k, t;
vector<pair<int, int>> has[N];  // 每一行有能量的格子：在第几列，有多少
int f[N], g[N];                 // f[j]：走到上一行的第 j 列，最多收集多少。g 是这一行的
int q[N];                       // 单调队列，存上一行的第几列。从头到尾，f 越来越小

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> k >> t;
    while (k--) {
        int x, y, v;
        cin >> x >> y >> v;
        has[x].push_back({y, v});
    }
    // 第一行上面，当作还有一行，都是 0
    for (int i = 1; i <= n; i++) {
        int h = 0, e = 0, x = 1;  // x：下一个要放进队列的
        for (int j = 1; j <= m; j++) {
            // 上一行的 j - t 到 j + t，都能走到 j
            for (; x <= min(m, j + t); x++) {
                while (h < e && f[q[e - 1]] <= f[x]) e--;
                q[e++] = x;
            }
            if (q[h] < j - t) h++;
            g[j] = f[q[h]];
        }
        for (auto [y, v] : has[i]) g[y] += v;
        swap(f, g);
    }
    cout << *max_element(f + 1, f + m + 1) << "\n";
    return 0;
}
