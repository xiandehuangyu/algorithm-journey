// 有向无环图有 n 个点、m 条边，求字典序最小的拓扑排序：第一个数尽量小，在这个前提下第二个数尽量小，依次类推
// 对应原库：class059/Code03_TopoSortStaticLuogu.java
// 测试链接：https://www.luogu.com.cn/problem/U107394 （整个文件直接提交）
//
// 输入：第一行 n m；接下来 m 行，每行 u v，表示 u 到 v 有一条边，可能有重复的边（1 <= n, m <= 100000）
// 输出：字典序最小的拓扑排序
// 样例输入：
// 5 3
// 1 2
// 2 4
// 4 3
// 样例输出：
// 1 2 4 3 5

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, M = 100005;
int head[N], nxt[M], to[M], cnt;
int in[N];

void addEdge(int u, int v) {
    nxt[++cnt] = head[u];
    to[cnt] = v;
    head[u] = cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    while (m--) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        in[v]++;
    }
    // 队列里的点现在都可以选，选哪一个都对。想要字典序最小，每次就选最小的，所以把队列换成小根堆。
    // 只在一开始把入度为 0 的排好序是不够的，后面新加进来的可能更小
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int x = 1; x <= n; x++)
        if (in[x] == 0) pq.push(x);
    bool first = true;
    while (!pq.empty()) {
        int x = pq.top();
        pq.pop();
        cout << (first ? "" : " ") << x;
        first = false;
        for (int e = head[x]; e; e = nxt[e])
            if (--in[to[e]] == 0) pq.push(to[e]);
    }
    cout << "\n";
    return 0;
}
