// 一个连通的图，n 个点，n - 1 条边或者 n 条边。从一个点出发，每次走到一个没去过的点，或者沿着来的路退一步，
// 直到全都去过。第一次到一个点，就把编号写下来。写出来的这一排数，字典序最小是什么
// 对应原库：class199/Code08_Journey1.java、class199/Code08_Journey2.java
// 测试链接：https://www.luogu.com.cn/problem/P5049
//
// 输入：第一行 n 和 m（n 最大 50 万，m 是 n - 1 或者 n）；后面 m 行，每行一条边，没有重复的
// 输出：n 个数
// 样例输入：
// 6 6
// 1 3
// 2 3
// 2 5
// 3 4
// 4 5
// 4 6
// 样例输出：
// 1 3 2 4 5 6

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;

int n, m, deg[N], up[N];  // up[u]：u 被剥掉的时候，连着谁。顺着它走，就走到环上
vector<int> g[N];
int cx, cy;  // 环上不走的那条边

// 环上正好有一条边用不着。找出是哪一条
void find_cut() {
    vector<int> q;
    for (int i = 1; i <= n; i++) {
        deg[i] = g[i].size();
        if (deg[i] == 1) q.push_back(i);
    }
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        deg[u] = 0;
        for (int v : g[u])
            if (deg[v]) {
                up[u] = v;
                if (--deg[v] == 1) q.push_back(v);
            }
    }
    // 从 1 走到环上，第一个到的是 s。from 是从哪个点过来的
    int s = 1, from = 0;
    while (!deg[s]) from = s, s = up[s];
    int u = s, back = 0;  // back：现在往回退的话，下一个去的是谁
    while (true) {
        int v = 0, later = 0;
        for (int x : g[u]) {
            if (x == from) continue;
            if (!v) {
                if (deg[x]) v = x;  // 环上的下一个。在 s 有两个，从小到大排好了，先去小的
            } else {
                later = x;  // 去过 v 以后，u 还有别的点要去，最小的是它
                break;
            }
        }
        // 绕回 s 了，最后这条边用不着；或者 u 别的点都去过了，只剩下 v，可是退回去能去一个更小的
        if (v == s || (!later && back < v)) {
            cx = u, cy = v;
            return;
        }
        if (later) back = later;
        from = u, u = v;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int i = 1; i <= n; i++) sort(g[i].begin(), g[i].end());
    if (m == n) find_cut();
    // 断开以后就是一棵树：从 1 出发，每次先去小的。自己开一个栈，大的先放，小的就先拿出来
    vector<int> st = {1}, pa(n + 1);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        cout << u << " ";
        for (int i = (int)g[u].size() - 1; i >= 0; i--) {
            int v = g[u][i];
            if (v == pa[u] || (u == cx && v == cy) || (u == cy && v == cx)) continue;
            pa[v] = u;
            st.push_back(v);
        }
    }
    cout << "\n";
    return 0;
}
