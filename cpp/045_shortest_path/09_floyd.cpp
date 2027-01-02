// n 座岛，给出每两座岛之间航线的危险程度。必须按顺序经过 A1、A2、……、Am（中间可以经过别的岛），总的危险程度最小是多少（Floyd）
// 对应原库：class065/Code02_Floyd.java
// 测试链接：https://www.luogu.com.cn/problem/P2910 （整个文件直接提交）
//
// 输入：第一行 n m；接下来 m 行，每行一个 Ai；接下来 n 行 n 列，第 i 行第 j 列是 i 到 j 的危险程度（1 <= n <= 100，2 <= m <= 10000，危险程度不超过 10^5）
// 输出：总的危险程度最小是多少
// 样例输入：
// 3 4
// 1
// 2
// 1
// 3
// 0 5 1
// 5 0 2
// 1 2 0
// 样例输出：
// 7

#include <bits/stdc++.h>
using namespace std;

const int N = 105, M = 10005;
int path_[M], d[N][N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; i++) cin >> path_[i];
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) cin >> d[i][j];
    // k 是中间经过的岛，必须在最外面。做完第 k 轮，d[i][j] 就是"中间只经过 1 到 k 号岛"的最短距离
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    int ans = 0;  // 最多 10^4 * 10^5 = 10^9，int 放得下
    for (int i = 2; i <= m; i++) ans += d[path_[i - 1]][path_[i]];
    cout << ans << "\n";
    return 0;
}
