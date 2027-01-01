// 一张图，m 条边，边没有方向，点的编号是 1 到 500。一口气走完所有的边，每条边正好走一次。
// 有好几种走法的，打印最小的：先比第一个点，一样再比第二个点，一直比下去。走不完，就打印 No
// 对应原库：class188/Code02_UndirectedEuler1.java、class188/Code02_UndirectedEuler2.java
// 测试链接：https://www.luogu.com.cn/problem/P2731
//
// 输入：第一行 m（最大 1024）；后面 m 行，每行 u v：一条边。同样的两个点，中间可能有好几条边
// 输出：m + 1 行，依次走到哪些点；走不完就打印 No
// 样例输入：
// 9
// 1 2
// 2 3
// 3 4
// 4 2
// 4 5
// 2 5
// 5 6
// 5 7
// 4 6
// 样例输出：
// 1
// 2
// 3
// 4
// 2
// 5
// 4
// 6
// 5
// 7

#include <bits/stdc++.h>
using namespace std;

const int N = 505, M = 1030;

int m;
vector<pair<int, int>> g[N];  // {走到哪里，是第几条边}
int cur[N];
bool used[M];  // 第几条边走过了没有。一条边两头都能走，所以在两边各放一份，走了一份，另一份也不能再走
vector<int> path;

// 从哪里开始。一定走不完的，返回 0
int findStart() {
    int odd = 0, start = 0, any = 0;
    for (int u = N - 1; u > 0; u--) {  // 从大到小看，留下来的就是最小的
        if (g[u].size() % 2) odd++, start = u;
        if (!g[u].empty()) any = u;
    }
    if (odd > 2) return 0;  // 单数的点，一定有双数个，所以只会是 0 个、2 个，或者更多
    return odd ? start : any;
}

void walk(int s) {
    vector<int> st = {s};
    while (!st.empty()) {
        int u = st.back();
        if (cur[u] == (int)g[u].size()) {
            path.push_back(u);
            st.pop_back();
            continue;
        }
        auto [v, id] = g[u][cur[u]++];
        if (!used[id]) used[id] = true, st.push_back(v);  // 从另一头走过的，跳过去
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }
    for (int u = 1; u < N; u++) sort(g[u].begin(), g[u].end());
    int s = findStart();
    if (s) walk(s);
    if ((int)path.size() != m + 1) {
        cout << "No\n";
        return 0;
    }
    for (int i = m; i >= 0; i--) cout << path[i] << "\n";
    return 0;
}
