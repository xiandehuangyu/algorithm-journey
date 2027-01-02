// 三种存图的办法：邻接矩阵、邻接表、链式前向星。读入一张有向带权图，用三种办法各存一遍，再各遍历一遍
// 对应原库：class059/Code01_CreateGraph.java
// 测试链接：没有，本地运行看结果
//
// 输入：第一行 n m；接下来 m 行，每行 u v w，表示一条从 u 到 v、长度是 w 的边（点从 1 开始编号，w > 0，没有重复的边）
// 输出：三种办法各输出一遍，每个点的邻居写成 (邻居,长度)
// 样例输入：
// 4 6
// 1 3 6
// 4 3 4
// 2 4 2
// 1 2 7
// 2 3 5
// 3 1 1
// 样例输出：
// matrix
// 1: (2,7) (3,6)
// 2: (3,5) (4,2)
// 3: (1,1)
// 4: (3,4)
// vector
// 1: (3,6) (2,7)
// 2: (4,2) (3,5)
// 3: (1,1)
// 4: (3,4)
// linked
// 1: (2,7) (3,6)
// 2: (3,5) (4,2)
// 3: (1,1)
// 4: (3,4)

#include <bits/stdc++.h>
using namespace std;

const int N = 1005, M = 200005;  // 无向图一条边要存两次，M 要开成边数的两倍

// 1. 邻接矩阵：g1[u][v] 是 u 到 v 的长度，0 表示没有边。占 N * N 的空间，点多了就放不下
int g1[N][N];

// 2. 邻接表：g2[u] 里放着 u 的所有邻居。最常用
vector<pair<int, int>> g2[N];

// 3. 链式前向星：把每条边当成链表的一个节点，每个点有一条自己的链表。只用普通数组，不用 vector
int head[N];               // head[u]：u 的链表里，第一条边的编号。0 表示没有边
int nxt[M], to[M], w[M];   // nxt[e]：同一条链表里，e 后面的那条边；to[e]、w[e]：e 通往哪里，有多长
int cnt;                   // 用掉了几条边。边从 1 开始编号，这样 0 就可以表示"没有"

void addEdge(int u, int v, int len) {
    nxt[++cnt] = head[u];  // 新的边插在链表的最前面，不用找末尾在哪里
    to[cnt] = v;
    w[cnt] = len;
    head[u] = cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    while (m--) {
        int u, v, len;
        cin >> u >> v >> len;
        // 如果是无向图，每一种都要反过来再加一次：v 到 u
        g1[u][v] = len;
        g2[u].push_back({v, len});
        addEdge(u, v, len);
    }
    cout << "matrix\n";
    for (int u = 1; u <= n; u++) {
        cout << u << ":";
        for (int v = 1; v <= n; v++)
            if (g1[u][v]) cout << " (" << v << "," << g1[u][v] << ")";
        cout << "\n";
    }
    cout << "vector\n";
    for (int u = 1; u <= n; u++) {
        cout << u << ":";
        for (auto [v, len] : g2[u]) cout << " (" << v << "," << len << ")";
        cout << "\n";
    }
    cout << "linked\n";
    for (int u = 1; u <= n; u++) {
        cout << u << ":";
        for (int e = head[u]; e; e = nxt[e]) cout << " (" << to[e] << "," << w[e] << ")";
        cout << "\n";
    }
    return 0;
}
