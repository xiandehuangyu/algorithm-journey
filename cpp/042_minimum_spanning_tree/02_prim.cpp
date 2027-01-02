// 最小生成树模板（Prim）：题目和 01_kruskal.cpp 一样，换一种做法，从一个点开始，一个一个把点拉进来
// 对应原库：class061/Code02_PrimDynamic.java
// 测试链接：https://www.luogu.com.cn/problem/P3366 （整个文件直接提交）
//
// 输入：第一行 n m；接下来 m 行，每行 u v w（1 <= n <= 5000，1 <= m <= 200000，1 <= w <= 10000）
// 输出：长度的和，或者 orz
// 样例输入：
// 4 5
// 1 2 2
// 1 3 2
// 1 4 3
// 2 3 4
// 3 4 3
// 样例输出：
// 7

#include <bits/stdc++.h>
using namespace std;

const int N = 5005;
vector<pair<int, int>> g[N];  // g[u] 里放 {长度, 邻居}。长度放前面，因为 pair 比较大小时先看第一个
bool in[N];                   // in[x]：x 是不是已经连进来了

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    while (m--) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({w, v});  // 无向图，两个方向都要加
        g[v].push_back({w, u});
    }
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;  // 小根堆
    int sum = 0, cnt = 0;
    pq.push({0, 1});  // 从 1 号点开始。假装有一条长度是 0 的边通往它，就不用单独处理第一个点
    while (!pq.empty()) {
        auto [w, x] = pq.top();
        pq.pop();
        if (in[x]) continue;  // 放进堆里的时候，x 还没有连进来，但是后来被更短的边连进来了，这条边没用了
        in[x] = true;
        sum += w;
        cnt++;
        for (auto& p : g[x])
            if (!in[p.second]) pq.push(p);
    }
    if (cnt == n) cout << sum << "\n";
    else cout << "orz\n";
    return 0;
}
