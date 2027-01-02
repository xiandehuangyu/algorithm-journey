// 迷宫里从 S 走到 T，# 是墙，每步走一格，最少几步？走不到输出 -1。用 A* 算法，并且和 Dijkstra 比较，各取出了多少个格子
// 对应原库：class065/Code01_AStarAlgorithm.java
// 测试链接：没有，用随机数据和 BFS 对比验证过
//
// 输入：第一行 n m；接下来 n 行，每行一个长度为 m 的字符串，由 . # S T 组成
// 输出：最少几步，Dijkstra 取出了几格，A* 取出了几格
// 样例输入：
// 3 4
// S..#
// ##..
// ...T
// 样例输出：
// 5 8 6

#include <bits/stdc++.h>
using namespace std;

int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
int n, m, sx, sy, tx, ty, popped;
vector<string> g;

// 从 (x, y) 到终点，估计还要几步。假装没有墙，直接走过去的步数。真正的步数只会更多，不会更少
int guess(int x, int y) { return abs(x - tx) + abs(y - ty); }

int solve(bool useGuess) {
    vector<vector<int>> dist(n, vector<int>(m, INT_MAX));
    // {已经走的 + 估计还要走的, 估计还要走的, 行, 列}。
    // Dijkstra 只看已经走了多远，往四面八方扩散；A* 加上估计的，就会优先往终点的方向走。
    // 第二个数，是为了在总数一样的时候，先取离终点近的
    priority_queue<array<int, 4>, vector<array<int, 4>>, greater<array<int, 4>>> pq;
    auto add = [&](int d, int x, int y) {
        dist[x][y] = d;
        int h = useGuess ? guess(x, y) : 0;  // 估计的全是 0，就是 Dijkstra
        pq.push({d + h, h, x, y});
    };
    popped = 0;
    add(0, sx, sy);
    while (!pq.empty()) {
        auto [f, h, x, y] = pq.top();
        pq.pop();
        int d = f - h;  // 真正走了多远。堆里放的 f 只是用来排队的
        if (d > dist[x][y]) continue;
        popped++;
        if (x == tx && y == ty) return d;
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx == n || ny < 0 || ny == m || g[nx][ny] == '#') continue;
            if (d + 1 < dist[nx][ny]) add(d + 1, nx, ny);
        }
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    g.resize(n);
    for (string& s : g) cin >> s;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (g[i][j] == 'S') sx = i, sy = j;
            if (g[i][j] == 'T') tx = i, ty = j;
        }
    solve(false);
    int a = popped, ans = solve(true);
    cout << ans << " " << a << " " << popped << "\n";
    return 0;
}
