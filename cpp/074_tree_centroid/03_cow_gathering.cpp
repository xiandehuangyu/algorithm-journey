// n 个农场连成一棵树，每条路有长度，每个农场里有几头牛。所有的牛要去同一个农场集合，走的路加起来最少是多少？
// 写法 1：找到重心，都去重心
// 对应原库：class120/Code03_GreatCowGathering1.java、class120/Code03_GreatCowGathering2.java
// 测试链接：https://www.luogu.com.cn/problem/P2986
//
// 输入：第一行 n（最大 100000）；下面 n 行，每个农场有几头牛（0 到 1000）；下面 n - 1 行，每行两个农场、路有多长（0 到 1000）
// 输出：最少是多少
// 样例输入：
// 5
// 1
// 1
// 0
// 0
// 2
// 1 3 1
// 2 3 2
// 3 4 3
// 4 5 3
// 样例输出：
// 15

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
vector<pair<int, int>> g[N];
int cow[N], par[N];
int sz[N];   // sz[u]：u 的子树里，一共有几头牛
int mx[N];   // mx[u]：拿掉 u 以后，牛最多的一块有几头牛
int dis[N];  // 从起点到 u 有多远

// 从 root 开始往下走，返回从上往下的顺序，顺便算好每个点离 root 有多远
vector<int> walk(int root) {
    vector<int> q = {root};
    par[root] = dis[root] = 0;
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (auto [v, w] : g[u])
            if (v != par[u]) {
                par[v] = u;
                dis[v] = dis[u] + w;
                q.push_back(v);
            }
    }
    return q;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, total = 0;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> cow[i];
        sz[i] = cow[i];  // 不数点，数牛
        total += cow[i];
    }
    for (int i = 1; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    vector<int> q = walk(1);
    int c = 0;
    for (int i = n - 1; i >= 0; i--) {
        int u = q[i], p = par[u];
        mx[u] = max(mx[u], total - sz[u]);
        if (mx[u] * 2 <= total) c = u;  // 每一块的牛都不超过一半。可能有好几个，随便用哪一个都行
        sz[p] += sz[u];
        mx[p] = max(mx[p], sz[u]);
    }
    walk(c);
    long long ans = 0;  // 最多 1 亿头牛，每头最多走 1 亿，要用 long long
    for (int i = 1; i <= n; i++) ans += (long long)cow[i] * dis[i];
    cout << ans << "\n";
    return 0;
}
