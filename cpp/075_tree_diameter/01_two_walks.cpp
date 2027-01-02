// 一棵有 n 个点的树。最远的两个点，隔着几条边？
// 对应原库：class121/Code01_Diameter1.java
// 测试链接：https://www.luogu.com.cn/problem/B4016
//
// 输入：第一行 n（最大 100000）；下面 n - 1 行，每行两个点，中间有一条边
// 输出：隔着几条边
// 样例输入：
// 7
// 1 2
// 2 3
// 2 4
// 3 5
// 5 7
// 4 6
// 样例输出：
// 5

// 原库的链接是洛谷 U81904，那道题里有的边是负的，走两遍过不了，看 02_negative_edges.cpp

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
vector<int> g[N];
int par[N], dis[N];

// 从 s 出发，走遍整棵树，返回最远的点。dis[u] 是 s 到 u 有多远
int far(int s) {
    vector<int> q = {s};
    par[s] = dis[s] = 0;
    int best = s;
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        if (dis[u] > dis[best]) best = u;
        for (int v : g[u])
            if (v != par[u]) {
                par[v] = u;
                dis[v] = dis[u] + 1;  // 边有长度的话，加上边的长度。只要不是负的，都能用
                q.push_back(v);
            }
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int a = far(1);  // 从随便一个点出发，最远的点，一定是直径的一头
    int b = far(a);  // 从直径的一头出发，最远的点，就是另一头
    cout << dis[b] << "\n";
    return 0;
}
