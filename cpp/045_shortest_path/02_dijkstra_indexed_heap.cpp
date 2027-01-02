// 单源最短路（Dijkstra，手写堆优化）：堆里每个点最多一条记录，发现更短的路就直接改记录。选学
// 对应原库：class064/Code01_DijkstraLuogu.java、class064/Code01_DijkstraLeetcode.java
// 测试链接：https://www.luogu.com.cn/problem/P4779 （整个文件直接提交）
//
// 输入：第一行 n m s；接下来 m 行，每行 u v w，表示从 u 到 v 有一条长 w 的边（1 <= n <= 10^5，1 <= m <= 2*10^5，0 <= w <= 10^9，所有 w 加起来不超过 10^9）
// 输出：s 到 1、2、……、n 的距离（保证都能走到）
// 样例输入：
// 4 6 1
// 1 2 2
// 2 3 2
// 2 4 1
// 1 3 5
// 3 4 3
// 1 4 4
// 样例输出：
// 0 2 4 3

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, M = 200005;
int head[N], nxt[M], to[M], w[M], cnt;

int dist[N];
int heap[N];    // 小根堆，放的是点的编号，按 dist 比较大小。下标从 0 开始
int where_[N];  // where_[x]：x 在堆的哪个位置。-1 是从来没进过堆，-2 是已经取出来了
int size_;

void addEdge(int u, int v, int len) {
    nxt[++cnt] = head[u];
    to[cnt] = v;
    w[cnt] = len;
    head[u] = cnt;
}

void swapAt(int i, int j) {
    swap(heap[i], heap[j]);
    where_[heap[i]] = i;
    where_[heap[j]] = j;
}

void up(int i) {
    while (i > 0 && dist[heap[i]] < dist[heap[(i - 1) / 2]]) {
        swapAt(i, (i - 1) / 2);
        i = (i - 1) / 2;
    }
}

void down(int i) {
    while (i * 2 + 1 < size_) {
        int c = i * 2 + 1;
        if (c + 1 < size_ && dist[heap[c + 1]] < dist[heap[c]]) c++;
        if (dist[heap[c]] >= dist[heap[i]]) break;
        swapAt(i, c);
        i = c;
    }
}

int pop() {
    int x = heap[0];
    swapAt(0, --size_);
    where_[x] = -2;
    down(0);
    return x;
}

// 发现一条从起点到 x 的路，长度是 d。和 42 章的 Prim 只有这里传进来的数不一样：那里是一条边的长度，这里是整条路的长度
void update(int x, int d) {
    if (where_[x] == -2) return;
    if (where_[x] == -1) {
        dist[x] = d;
        where_[x] = size_;
        heap[size_++] = x;
    } else if (d < dist[x]) {
        dist[x] = d;
    } else {
        return;
    }
    up(where_[x]);  // dist 只会变小，所以只可能往上走
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s;
    cin >> n >> m >> s;
    while (m--) {
        int u, v, len;
        cin >> u >> v >> len;
        addEdge(u, v, len);
    }
    fill(where_ + 1, where_ + n + 1, -1);
    update(s, 0);
    while (size_) {
        int x = pop();
        for (int e = head[x]; e; e = nxt[e]) update(to[e], dist[x] + w[e]);
    }
    for (int i = 1; i <= n; i++) cout << dist[i] << " \n"[i == n];
    return 0;
}
