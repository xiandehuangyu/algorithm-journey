// n 个点，m 条单向的路，每条路有一个长度。从 1 号点走到 n 号点，可以重复走同一个点、同一条路，
// 但是走到 n 号点就停下来。一共有 E 的能量，走一次，花掉的能量就是走的总长度
// 每次走的路线都要不一样，最多能走几次？
// 对应原库：class155/Code05_KShortestPath1.java、class155/Code05_KShortestPath2.java
// 测试链接：https://www.luogu.com.cn/problem/P2483
//
// 输入：第一行 n、m、E（n 最大 5000，m 最大 2×10^5，E 最大 10^7）。后面 m 行，每行 s t e：从 s 到 t，长度 e
//       （e 和 E 都是小数，e 最小是 1）
// 输出：一个数
// 样例输入：
// 4 6 14.9
// 1 2 1.5
// 2 1 1.5
// 1 3 3
// 2 3 1.5
// 3 4 1.5
// 1 4 1.5
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 5005, M = 200005;
// 每条路一个点，最多 2×10^5 个。每个点合并一次，最多抄 17 + 17 个
const int T = M + N * 34;
const double INF = 1e18;

int to[M];
double len[M];
vector<int> out[N], in[N];  // 从这里出去的路、走到这里来的路（记第几条）

double dis[N];  // 从这里走到 n 号点，最短多长
int nxt[N];     // 最短的那条路线，从这里出去走的是第几条路

// 堆里的一个点，是"可以拐弯的一条路"：走到 goal，比走最短的多花 cost
int goal[T];
double cost[T];
int ls[T], rs[T], dist[T], tot;
int root[N];  // 从这里开始，沿着最短的路线走，路上所有可以拐弯的路，合成一堆

int newNode(int v, double c) {
    goal[++tot] = v, cost[tot] = c;
    return tot;
}

int copyNode(int i) {
    goal[++tot] = goal[i], cost[tot] = cost[i];
    ls[tot] = ls[i], rs[tot] = rs[i], dist[tot] = dist[i];
    return tot;
}

// share：这些点还有别人在用，要抄一份再改。刚造出来的点，没有别人在用，直接改就行
int merge(int i, int j, bool share) {
    if (!i || !j) return i + j;
    if (cost[i] > cost[j]) swap(i, j);
    if (share) i = copyNode(i);
    rs[i] = merge(rs[i], j, share);
    if (dist[ls[i]] < dist[rs[i]]) swap(ls[i], rs[i]);
    dist[i] = dist[rs[i]] + 1;
    return i;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    double energy;
    cin >> n >> m >> energy;
    vector<int> from(m + 1);
    for (int e = 1; e <= m; e++) {
        cin >> from[e] >> to[e] >> len[e];
        out[from[e]].push_back(e);
        in[to[e]].push_back(e);
    }

    // 第一步：倒着走，求每个点到 n 的最短长度
    typedef pair<double, int> pdi;
    priority_queue<pdi, vector<pdi>, greater<>> q;
    vector<int> order;  // 从近到远，依次是哪些点
    vector<bool> done(n + 1);
    fill(dis, dis + n + 1, INF);
    q.push({dis[n] = 0, n});
    while (!q.empty()) {
        int u = q.top().second;
        q.pop();
        if (done[u]) continue;
        done[u] = true;
        order.push_back(u);
        for (int e : in[u]) {
            int v = from[e];
            if (dis[u] + len[e] < dis[v]) {
                dis[v] = dis[u] + len[e];
                nxt[v] = e;
                q.push({dis[v], v});
            }
        }
    }

    // 第二步：每个点准备一堆"可以拐弯的路"。从近到远做，下一个点的堆肯定已经有了
    dist[0] = -1;
    for (int u : order) {
        if (u == n) continue;  // 走到 n 就停了，从 n 出去的路用不上
        int h = 0;
        for (int e : out[u])
            if (e != nxt[u]) {  // 走过去就到不了 n 的，会多花 10^18，永远轮不到，不用管
                double c = len[e] + dis[to[e]] - dis[u];
                h = merge(h, newNode(to[e], c), false);
            }
        root[u] = merge(h, root[to[nxt[u]]], true);  // 下一个点的堆，还有别人在用，要抄
    }

    // 第三步：从短到长，一条一条地走，直到能量不够
    int ans = 0;
    // (w, h)：一条路线的总长度是 w，它最后一次拐弯，走的是 h 这条路
    if (dis[1] <= energy) {
        energy -= dis[1], ans++;  // 一次都不拐弯，是最短的
        if (root[1]) q.push({dis[1] + cost[root[1]], root[1]});
    }
    while (!q.empty()) {
        auto [w, h] = q.top();
        q.pop();
        if (w > energy) break;
        energy -= w, ans++;
        // 一，最后一次拐弯，换成贵一点的：堆里 h 的两个孩子
        for (int c : {ls[h], rs[h]})
            if (c) q.push({w - cost[h] + cost[c], c});
        // 二，再多拐一次弯：从拐到的那个点开始，选最便宜的
        int c = root[goal[h]];
        if (c) q.push({w + cost[c], c});
    }
    cout << ans << "\n";
}
