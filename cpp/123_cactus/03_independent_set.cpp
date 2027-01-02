// 一个仙人掌，每个点有一个数。选几个点，挨着的两个不能都选，加起来最大是几？可以一个也不选
// 对应原库：class200/Code04_CactusIndependentSet1.java、class200/Code04_CactusIndependentSet2.java
// 测试链接：https://www.luogu.com.cn/problem/P4410
// 测试链接：https://www.luogu.com.cn/problem/P10779（每个点的数都是 1，不用读）
//
// 输入：第一行 n（最大 10 万）、m（最大 20 万）；后面 m 行，每行两个点，之间有一条边；最后一行 n 个数，可能是负数
// 输出：最大的和
// 样例输入：
// 6 7
// 1 2
// 2 3
// 3 4
// 4 1
// 3 6
// 3 5
// 5 6
// 20 10 30 15 20 10
// 样例输出：
// 50

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, INF = 1e9;

int n, m;
vector<int> g[N];
int fa[N], dfn[N], cur[N];
vector<int> order;    // 先走到的在前面
int on[N], cnt;       // on[x]：x 和 fa[x] 之间的边，在第几个环上，0 是不在环上；一共 cnt 个环
vector<int> ring[N];  // 一个环上，除了最上面的点，还有谁，从下往上
int no[N], yes[N];    // x 和挂在它下面的点里，x 不选、x 选，最大各是几

void find_rings() {
    vector<int> path = {1};
    order = {1};
    dfn[1] = 1;
    while (!path.empty()) {
        int u = path.back();
        if (cur[u] == (int)g[u].size()) {
            path.pop_back();
            continue;
        }
        int v = g[u][cur[u]++];
        if (!dfn[v]) {
            fa[v] = u;
            order.push_back(v);
            dfn[v] = order.size();
            path.push_back(v);
        } else if (v != fa[u] && dfn[v] < dfn[u]) {
            cnt++;
            for (int x = u; x != v; x = fa[x]) on[x] = cnt, ring[cnt].push_back(x);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    while (m--) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int i = 1; i <= n; i++) cin >> yes[i];
    find_rings();
    for (int i = n - 1; i > 0; i--) {  // 后走到的先算。轮到 x 的时候，x 下面的都算好了，也都交给 x 了
        int x = order[i], f = fa[x];
        if (!on[x]) {  // 不在环上，和树上一样，交给父亲
            no[f] += max(no[x], yes[x]);
            yes[f] += no[x];
        } else if (x == ring[on[x]].back()) {  // 这个环上，紧挨着 f 下面的那个。轮到它，环上别的点也都算好了
            int n0 = 0, y0 = -INF;             // f 不选。走到一个点，它不选、它选，最大各是几
            int n1 = -INF, y1 = 0;             // f 选。一开始站在 f 上
            for (int u : ring[on[x]]) {
                int t = n0;
                n0 = max(n0, y0) + no[u], y0 = t + yes[u];
                t = n1;
                n1 = max(n1, y1) + no[u], y1 = t + yes[u];
            }
            no[f] += max(n0, y0);
            yes[f] += n1;  // 最后一个点也挨着 f，f 选了，它就不能选
        }
    }
    cout << max(no[1], yes[1]) << "\n";
    return 0;
}
