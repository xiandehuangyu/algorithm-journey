// n 个工具，每个有重量、阻力、能多停留的时间。总重量不超过 m，总阻力不超过 v，时间最长是多少，选哪些
// 对应原库：class086/Code04_Diving1.java、class086/Code04_Diving2.java
// 测试链接：https://www.luogu.com.cn/problem/P1759 （整个文件直接提交）
//
// 输入：第一行 m v n，接下来 n 行，每行是重量、阻力、时间
// 输出：第一行是最长的时间，第二行是选的工具，有好几种时要字典序最小的
// 样例输入：
// 100 100 3
// 50 60 289
// 40 10 116
// 50 50 106
// 样例输出：
// 405
// 1 2

#include <bits/stdc++.h>
using namespace std;

int dp[205][205];       // dp[j][k]：重量不超过 j，阻力不超过 k，时间最长是多少
string path[205][205];  // 这一格选了哪些工具，直接存成要输出的样子

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, v, n;
    cin >> m >> v >> n;
    for (int i = 1; i <= n; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        // 每个工具只能用一次，所以两个都从大到小。每个工具留一层的话，字符串太多，内存不够
        for (int j = m; j >= a; j--)
            for (int k = v; k >= b; k--) {
                int time = dp[j - a][k - b] + c;
                if (time < dp[j][k]) continue;
                string p = path[j - a][k - b];
                if (!p.empty()) p += " ";
                p += to_string(i);
                // 时间更长，或者时间一样但是字典序更小。按字符串比，是原库根据提交的结果推出来的
                if (time > dp[j][k] || p < path[j][k]) {
                    dp[j][k] = time;
                    path[j][k] = p;
                }
            }
    }
    cout << dp[m][v] << "\n" << path[m][v] << "\n";
    return 0;
}
