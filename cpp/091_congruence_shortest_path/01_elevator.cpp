// 一幢楼有 h 层，你在第 1 层。每次可以往上跳 x 层、y 层，或者 z 层，也可以回到第 1 层。能到的楼层，一共有几层
// 对应原库：class143/Code01_Elevator.java
// 测试链接：https://www.luogu.com.cn/problem/P3403
//
// 输入：第一行 h（最大 2^63 - 1）；第二行 x y z（1 到 10^5）
// 输出：能到几层
// 样例输入：
// 15
// 4 7 9
// 样例输出：
// 9

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
long long h, dist[N];  // dist[i]：除以 x 余 i 的那一组里，能到的最矮的一层

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int x, y, z;
    cin >> h >> x >> y >> z;
    h--;                              // 第 1 层当作 0，最高的就是 h - 1
    fill(dist, dist + x, LLONG_MAX);  // 到不了的，要比 h 还大。h 很大，不能用 10^18
    // 每个余数是一个点。跳 y 层，就是从 u 走到 (u + y) % x，路长 y。下面是 Dijkstra
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> q;
    dist[0] = 0;
    q.push({0, 0});
    while (!q.empty()) {
        auto [d, u] = q.top();
        q.pop();
        if (d > dist[u]) continue;
        for (int w : {y, z}) {  // 跳 x 层，余数不变，不用管。边当场就能算出来，不用存
            int v = (u + w) % x;
            if (dist[v] > d + w) {
                dist[v] = d + w;
                q.push({dist[v], v});
            }
        }
    }
    long long ans = 0;
    for (int i = 0; i < x; i++)
        if (dist[i] <= h) ans += (h - dist[i]) / x + 1;  // 最矮的，再往上每 x 层一个
    cout << ans << "\n";
    return 0;
}
