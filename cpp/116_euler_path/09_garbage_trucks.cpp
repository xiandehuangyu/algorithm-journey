// 一张图，n 个点，m 条边，边没有方向，每条边是 0 或者 1。垃圾车走过一条边，0 变成 1，1 变成 0。
// 一辆车从一个点出发，走一圈回到这个点，路上别的点不能走两次。
// 给出每条边现在是什么、最后要变成什么，安排几辆车，把所有的边都变对。哪一种安排都行；做不到，打印 NIE
// 对应原库：class188/Code09_GarbageTruck1.java、class188/Code09_GarbageTruck2.java
// 测试链接：https://www.luogu.com.cn/problem/P3520
//
// 输入：第一行 n（最大 10 万）、m（最大 100 万）；后面 m 行，每行 u v s t：一条边，现在是 s，要变成 t
// 输出：第一行有几辆车；后面每行一辆：走几条边，再依次是走到哪些点，第一个和最后一个一样
// 样例输入：
// 6 8
// 1 2 0 1
// 2 3 1 0
// 1 3 0 1
// 2 4 0 0
// 3 5 1 1
// 4 5 0 1
// 5 6 0 1
// 4 6 0 1
// 样例输出：
// 2
// 3 1 3 2 1
// 3 4 6 5 4

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, M = 1000005;

int n, m;
vector<pair<int, int>> g[N];  // {走到哪里，是第几条边}。只放要变的边
int cur[N];
bool used[M], on[N];  // on[u]：u 在手里的路上
vector<vector<int>> ans;

// 从 s 开始走，每走出一圈，就把这一圈剪下来
void walk(int s) {
    vector<int> st = {s};
    on[s] = true;
    while (true) {
        int u = st.back();
        if (cur[u] == (int)g[u].size()) break;  // 每个点的边都是双数，只有退回到 s，才会没有路
        auto [v, id] = g[u][cur[u]++];
        if (used[id]) continue;
        used[id] = true;
        if (!on[v]) {
            on[v] = true;
            st.push_back(v);
            continue;
        }
        vector<int> c = {v};  // 走回了路上的 v：从 v 走到 u，再走回 v，是一圈
        while (st.back() != v) {
            c.push_back(st.back());
            on[st.back()] = false;
            st.pop_back();
        }
        c.push_back(v);
        ans.push_back(c);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v, s, t;
        cin >> u >> v >> s >> t;
        if (s == t) continue;  // 不用变的边，不走它就行
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }
    for (int u = 1; u <= n; u++)
        if (g[u].size() % 2) {  // 走一圈，每个点进一次、出一次，所以要变的边一定是双数
            cout << "NIE\n";
            return 0;
        }
    for (int u = 1; u <= n; u++) walk(u);  // 图可能分成好几块，每个点都试一次
    cout << ans.size() << "\n";
    for (auto& c : ans) {
        cout << c.size() - 1;
        for (int x : c) cout << " " << x;
        cout << "\n";
    }
    return 0;
}
