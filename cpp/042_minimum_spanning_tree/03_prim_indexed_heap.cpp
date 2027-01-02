// 最小生成树（Prim，手写堆优化）：堆里放点，不放边，每个点最多一条记录，发现更短的边就直接改记录。选学
// 对应原库：class061/Code02_PrimStatic.java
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

const int N = 5005, M = 400005;  // 无向边存两次
int head[N], nxt[M], to[M], w[M], cnt;

int dis[N];     // dis[x]：把 x 连进来，现在最短要多长的边
int heap[N];    // 小根堆，放的是点的编号，按 dis 比较大小。下标从 0 开始
int where_[N];  // where_[x]：x 在堆的哪个位置。-1 是从来没进过堆，-2 是已经连进来了。标准库的堆做不到这一点，所以要手写
int size_;

void addEdge(int u, int v, int len) {
    nxt[++cnt] = head[u];
    to[cnt] = v;
    w[cnt] = len;
    head[u] = cnt;
}

void swapAt(int i, int j) {  // 交换堆的两个位置，where_ 必须跟着改
    swap(heap[i], heap[j]);
    where_[heap[i]] = i;
    where_[heap[j]] = j;
}

void up(int i) {
    while (i > 0 && dis[heap[i]] < dis[heap[(i - 1) / 2]]) {
        swapAt(i, (i - 1) / 2);
        i = (i - 1) / 2;
    }
}

void down(int i) {
    while (i * 2 + 1 < size_) {
        int c = i * 2 + 1;
        if (c + 1 < size_ && dis[heap[c + 1]] < dis[heap[c]]) c++;
        if (dis[heap[c]] >= dis[heap[i]]) break;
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

// 发现一条通往 x 的边，长度是 len
void update(int x, int len) {
    if (where_[x] == -2) return;
    if (where_[x] == -1) {
        dis[x] = len;
        where_[x] = size_;
        heap[size_++] = x;
    } else if (len < dis[x]) {
        dis[x] = len;
    } else {
        return;
    }
    up(where_[x]);  // dis 只会变小，所以只可能往上走
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    while (m--) {
        int u, v, len;
        cin >> u >> v >> len;
        addEdge(u, v, len);
        addEdge(v, u, len);
    }
    fill(where_ + 1, where_ + n + 1, -1);
    int sum = 0, done = 0;
    update(1, 0);
    while (size_) {
        int x = pop();
        sum += dis[x];
        done++;
        for (int e = head[x]; e; e = nxt[e]) update(to[e], w[e]);
    }
    if (done == n) cout << sum << "\n";
    else cout << "orz\n";
    return 0;
}
