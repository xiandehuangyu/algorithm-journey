// 一张连着的图，没有自环，也没有重复的边。加上几条新的边，还是不能有自环和重复的边。
// 加完要是一个仙人掌：每条边最多在一个环上。有几种加法？一条也不加，也算一种。答案对 998244353 取余
// 对应原库：class200/Code02_CactusAddEdge1.java、class200/Code02_CactusAddEdge2.java
// 测试链接：https://www.luogu.com.cn/problem/P3687
//
// 输入：第一行 T，有几组；每组第一行 n、m；后面 m 行，每行两个点，之间有一条边
//       所有的 n 加起来最大 50 万，所有的 m 加起来最大 100 万
// 输出：每组一行
// 样例输入：
// 2
// 3 2
// 1 2
// 1 3
// 5 4
// 1 2
// 2 3
// 2 4
// 1 5
// 样例输出：
// 2
// 8

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 500005;
const ll MOD = 998244353;

int n, m;
vector<int> g[N];
int fa[N], dfn[N], cur[N], tim;
bool on[N];  // x 和 fa[x] 之间的边，在不在环上
int deg[N];  // 一个点连着几条不在环上的边
ll f[N];     // f[k]：k 条边，挑几对接起来，每条最多接一次，有几种挑法

// 和题目 1 一样：深搜一遍，把环上的边都标上。有一条边在两个环上，就返回 false
bool find_rings() {
    vector<int> path = {1};
    dfn[1] = ++tim;
    while (!path.empty()) {
        int u = path.back();
        if (cur[u] == (int)g[u].size()) {
            path.pop_back();
            continue;
        }
        int v = g[u][cur[u]++];
        if (!dfn[v]) {
            fa[v] = u;
            dfn[v] = ++tim;
            path.push_back(v);
        } else if (v != fa[u] && dfn[v] < dfn[u]) {
            for (int x = u; x != v; x = fa[x]) {
                if (on[x]) return false;
                on[x] = true;
            }
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 看最后一条边：不接，剩下 k - 1 条随便挑；接，有 k - 1 条可以接，剩下 k - 2 条随便挑
    f[0] = f[1] = 1;
    for (int k = 2; k < N; k++) f[k] = (f[k - 1] + (k - 1) * f[k - 2]) % MOD;
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        for (int i = 1; i <= n; i++) {  // 只清空这一组用到的。每组都清空整个数组，组数多了就慢了
            g[i].clear();
            dfn[i] = cur[i] = deg[i] = 0;
            on[i] = false;
        }
        tim = 0;
        while (m--) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        if (!find_rings()) {
            cout << "0\n";
            continue;
        }
        for (int x = 2; x <= n; x++)
            if (!on[x]) deg[x]++, deg[fa[x]]++;
        ll ans = 1;
        for (int x = 1; x <= n; x++) ans = ans * f[deg[x]] % MOD;
        cout << ans << "\n";
    }
    return 0;
}
