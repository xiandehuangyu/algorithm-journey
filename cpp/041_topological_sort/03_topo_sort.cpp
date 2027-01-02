// 拓扑排序模板：有向图有 n 个点、m 条边，输出一种拓扑排序，有环就输出 -1。用链式前向星存图
// 对应原库：class059/Code02_TopoSortDynamicNowcoder.java、class059/Code02_TopoSortStaticNowcoder.java
// 测试链接：https://www.nowcoder.com/practice/88f7e156ca7d43a1a535f619cd3f495c （整个文件直接提交）
//
// 输入：第一行 n m；接下来 m 行，每行 u v，表示 u 到 v 有一条边（1 <= n, m <= 200000）
// 输出：一种拓扑排序，数字之间用空格隔开；有环就输出 -1。有多种时，输出任意一种都算对
// 样例输入：
// 5 4
// 1 2
// 2 3
// 3 4
// 4 5
// 样例输出：
// 1 2 3 4 5

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, M = 200005;
int head[N], nxt[M], to[M], cnt;
int in[N], q[N];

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
        in[v]++;  // 有重复的边也没关系：这里加了两次，后面遍历到两次，也会减两次
    }
    int l = 0, r = 0;
    for (int x = 1; x <= n; x++)
        if (in[x] == 0) q[r++] = x;
    while (l < r) {
        int x = q[l++];
        for (int e = head[x]; e; e = nxt[e])
            if (--in[to[e]] == 0) q[r++] = to[e];
    }
    if (r < n) {
        cout << "-1\n";
        return 0;
    }
    for (int i = 0; i < n; i++) cout << q[i] << " \n"[i + 1 == n];  // 行末不留空格
    return 0;
}
