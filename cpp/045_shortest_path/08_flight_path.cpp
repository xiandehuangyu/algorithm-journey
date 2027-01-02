// n 个城市，m 条双向航线，每条有价格。最多可以有 k 条航线免费坐，从 s 到 t 最少花多少钱
// 对应原库：class064/Code06_FlightPath1.java、class064/Code06_FlightPath2.java
// 测试链接：https://www.luogu.com.cn/problem/P4568 （整个文件直接提交）
//
// 输入：第一行 n m k；第二行 s t；接下来 m 行，每行 a b c（2 <= n <= 10^4，1 <= m <= 5*10^4，0 <= k <= 10，0 <= c <= 1000，城市编号从 0 开始）
// 输出：最少花多少钱
// 样例输入：
// 5 6 1
// 0 4
// 0 1 5
// 1 2 5
// 2 3 5
// 3 4 5
// 2 3 3
// 0 2 100
// 样例输出：
// 8

#include <bits/stdc++.h>
using namespace std;

const int N = 10005;
vector<pair<int, int>> g[N];
int dist[N][11];  // dist[u][f]：到城市 u，已经免费坐了 f 次，最少花多少钱

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k, s, t;
    cin >> n >> m >> k >> s >> t;
    while (m--) {
        int a, b, c;
        cin >> a >> b >> c;
        g[a].push_back({b, c});
        g[b].push_back({a, c});
    }
    memset(dist, 0x3f, sizeof dist);  // 每个 int 都变成 0x3f3f3f3f，大约 10.6 亿
    priority_queue<array<int, 3>, vector<array<int, 3>>, greater<array<int, 3>>> pq;  // {花的钱, 城市, 免费了几次}
    dist[s][0] = 0;
    pq.push({0, s, 0});
    while (!pq.empty()) {
        auto [d, u, f] = pq.top();
        pq.pop();
        if (d > dist[u][f]) continue;
        if (u == t) {  // 第一次取出 t，不管用了几次免费，都是最便宜的。所以不用管"最多 k 次"有没有用完
            cout << d << "\n";
            return 0;
        }
        for (auto [v, w] : g[u]) {
            if (d + w < dist[v][f]) dist[v][f] = d + w, pq.push({d + w, v, f});               // 花钱坐，还在这一层
            if (f < k && d < dist[v][f + 1]) dist[v][f + 1] = d, pq.push({d, v, f + 1});  // 免费坐，到下一层
        }
    }
    return 0;
}
