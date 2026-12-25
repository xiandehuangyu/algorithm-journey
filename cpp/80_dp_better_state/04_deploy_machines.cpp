// n 台机器排成一排，一台一台地部署，顺序自己定。部署一台，得到多少，看它的邻居已经部署了几台，最多得到多少
// 对应原库：class128/Code02_BestDeploy1.java、class128/Code02_BestDeploy2.java
// 测试链接：https://www.luogu.com.cn/problem/CF358D
//
// 输入：第一行 n；接着三行，每行 n 个数。第 i 台部署的时候，邻居已经部署了 0、1、2 台，分别得到多少
// 输出：最多得到多少
// 样例输入：
// 4
// 1 2 3 4
// 4 3 2 1
// 0 1 1 0
// 样例输出：
// 13

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, w[3][N];  // w[c][i]：部署第 i 台的时候，邻居已经部署了 c 台，得到多少

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int c = 0; c < 3; c++)
        for (int i = 1; i <= n; i++) cin >> w[c][i];
    // 前 i 台一共得到多少。first：第 i 台比第 i + 1 台先部署；later：第 i 台更晚
    // 第 1 台的左边没有机器，当作有一台永远不部署的，所以从 later = 0 开始
    long long first = -1e18, later = 0;
    for (int i = 1; i <= n; i++) {
        // 前一台先部署，这一台的左边就已经有 1 台；前一台更晚，左边就是 0 台
        long long a = max(first + w[1][i], later + w[0][i]);  // 右边还没有部署
        long long b = max(first + w[2][i], later + w[1][i]);  // 右边已经部署了，再多 1 台
        first = a, later = b;
    }
    cout << first << "\n";  // 第 n 台的右边没有机器，也当作永远不部署
    return 0;
}
