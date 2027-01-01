// 和上一题一样：一棵有根的树，有 n 个点。问 m 次：a 和 b 的最近公共祖先是谁？
// 写法 2：每个点只写一格（dfn 序），写的是它父亲的号码，再用 ST 表。表只要一半大
// 对应原库：class186/Code02_DfnLCA1.java、class186/Code02_DfnLCA2.java
// 测试链接：https://www.luogu.com.cn/problem/P3379
//
// 输入：第一行 n、m（最大都是 50 万）、根是谁；后面 n - 1 行，每行两个点，之间有一条边；再 m 行，每行 a、b
// 输出：每次问，打印一行
// 样例输入：
// 9 4 1
// 1 2
// 1 3
// 2 4
// 2 5
// 3 6
// 4 7
// 4 8
// 7 9
// 9 6
// 5 9
// 4 8
// 7 7
// 样例输出：
// 1
// 2
// 4
// 7

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, H = 19;  // 只有 50 万格，不到 2 的 19 次方，所以 p 是 0 到 18
int n, m, root;
vector<int> g[N];
int fa[N];
int dfn[N], at[N];  // dfn[u]：u 是第几个走到的，当成它的新号码。at 反过来：号码是 i 的，是谁
int mn[H][N];       // mn[0][i]：号码是 i 的点，它父亲的号码。mn[p][i]：从第 i 格开始，2 的 p 次方格里最小的

void build() {
    vector<int> st = {root};  // 用栈，不用递归：可能是一条很长的链
    int cnt = 0;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        dfn[u] = ++cnt, at[cnt] = u;
        mn[0][cnt] = dfn[fa[u]];                      // 父亲先走到，号码已经有了
        for (int i = g[u].size() - 1; i >= 0; i--) {  // 倒着放进去，拿出来的时候，就是从前往后
            int v = g[u][i];
            if (v != fa[u]) fa[v] = u, st.push_back(v);
        }
    }
    for (int p = 1; (1 << p) <= n; p++)
        for (int i = 1; i + (1 << p) - 1 <= n; i++)
            mn[p][i] = min(mn[p - 1][i], mn[p - 1][i + (1 << (p - 1))]);
}

int lca(int a, int b) {
    if (a == b) return a;  // 下面要从 l 的后面一格看起，a 和 b 一样，就一格也没有了
    int l = dfn[a], r = dfn[b];
    if (l > r) swap(l, r);
    l++;  // 先走到的那个，它自己的父亲不算
    int p = __lg(r - l + 1);
    return at[min(mn[p][l], mn[p][r - (1 << p) + 1])];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> root;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    build();
    while (m--) {
        int a, b;
        cin >> a >> b;
        cout << lca(a, b) << "\n";
    }
    return 0;
}
