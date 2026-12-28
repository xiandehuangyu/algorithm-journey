// 一棵树有 n 个点。选三个点，要两两之间都一样远，一共有几种选法？
// 对应原库：class162/Code07_HotHotels1.java、class162/Code07_HotHotels2.java
// 测试链接：https://www.luogu.com.cn/problem/P5904
//
// 输入：第一行 n（最大 10 万）；后面 n - 1 行，每行两个点，之间有一条边
// 输出：一行，有几种选法
// 样例输入：
// 7
// 1 2
// 5 7
// 2 5
// 2 3
// 5 6
// 4 5
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;
int n;
vector<int> g[N];
int fa[N], len[N], son[N];
int fat[N], gat[N];  // u 的 one 从第 fat[u] 格开始，two 从第 gat[u] 格开始
ll one[N];           // u 的子树里，离 u 有 i 步的点有几个
ll two[N << 1];      // u 的子树里，有几对点还差一个：第三个点，要在子树外面，离 u 正好 i 步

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
        if (u != 1 && u == son[fa[u]]) {
            fat[u] = fat[fa[u]] + 1;  // 离孩子 i 步，离父亲就是 i + 1 步
            gat[u] = gat[fa[u]] - 1;  // 离孩子还差 i 步，离父亲就只差 i - 1 步。方向是反的
        } else {
            fat[u] = tot;
            gat[u] = tot * 2 + len[u] - 1;  // 一条长链占 2 × len 格。每往下走一个点，就往左挪一格
            tot += len[u];
        }
    }
    ll ans = 0;
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i];
        ll *x = one + fat[u], *y = two + gat[u];
        x[0] = 1;
        ans += y[0];  // 长儿子那边选好了两个，第三个正好就是 u 自己
        for (int v : g[u]) {
            if (v == fa[u] || v == son[u]) continue;
            ll *p = one + fat[v], *q = two + gat[v];
            // 先算答案，再合并。反过来，就会把 v 里面的点和自己配在一起
            for (int j = 0; j < len[v]; j++) {
                ans += p[j] * y[j + 1];             // 以前的选两个，v 里面选一个
                if (j > 0) ans += q[j] * x[j - 1];  // v 里面选两个，以前的选一个
            }
            for (int j = 0; j < len[v]; j++) {
                y[j + 1] += p[j] * x[j + 1];  // 以前的选一个，v 里面选一个，都离 u 有 j + 1 步
                if (j > 0) y[j - 1] += q[j];  // v 里面选好的两个
                x[j + 1] += p[j];
            }
        }
    }
    cout << ans << "\n";
    return 0;
}
