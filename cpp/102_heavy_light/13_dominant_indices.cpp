// 一棵树有 n 个点，根是 1。看 u 的子树：离 u 有 0 步的有几个点，1 步的有几个，2 步的有几个……
// 几步的点最多？一样多的，要步数最小的。每个点都要回答
// 对应原库：class162/Code06_DominantIndices1.java、class162/Code06_DominantIndices2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1009F
// 测试链接：https://codeforces.com/problemset/problem/1009/F
//
// 输入：第一行 n（最大 100 万）；后面 n - 1 行，每行两个点，之间有一条边
// 输出：n 行，第 i 行是点 i 的答案
// 样例输入：
// 4
// 1 2
// 1 3
// 1 4
// 样例输出：
// 1
// 0
// 0
// 0

#include <bits/stdc++.h>
using namespace std;

const int N = 1000005;
int n;
vector<int> g[N];
int fa[N], len[N], son[N];  // len[u]：从 u 往下，最多能排几个点；son[u]：长儿子
int at[N], f[N];            // 离 u 有 i 步的点有几个，放在 f[at[u] + i]
int ans[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> order = {1};
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int v : g[u])
            if (v != fa[u]) fa[v] = u, order.push_back(v);
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        len[u] = len[son[u]] + 1;
        if (len[u] > len[son[fa[u]]]) son[fa[u]] = u;
    }
    int tot = 0;
    for (int u : order) {
        // 长儿子从父亲的下一格开始：离长儿子 i 步的，离父亲就是 i + 1 步，本来就该在同一格
        if (u != 1 && u == son[fa[u]]) at[u] = at[fa[u]] + 1;
        else at[u] = tot, tot += len[u];  // 新开一条长链，有几个点，就占几格
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], b = son[u] ? ans[son[u]] + 1 : 0;  // 只有长儿子的时候，答案是它的答案加 1
        int* x = f + at[u];
        x[0] = 1;  // 自己
        for (int v : g[u]) {
            if (v == fa[u] || v == son[u]) continue;  // 长儿子的已经在里面了，一个都不用动
            int* y = f + at[v];
            for (int j = 0; j < len[v]; j++) {
                x[j + 1] += y[j];
                // 只有变多了的地方，才可能变成新的答案。所以边加边看，不要最后把 x 整个看一遍
                if (x[j + 1] > x[b] || (x[j + 1] == x[b] && j + 1 < b)) b = j + 1;
            }
        }
        ans[u] = x[b] == 1 ? 0 : b;  // 最多的也只有 1 个，那就是 0 步，也就是自己
    }
    for (int i = 1; i <= n; i++) cout << ans[i] << "\n";
    return 0;
}
