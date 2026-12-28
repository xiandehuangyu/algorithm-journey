// 一棵树有 n 个场景，每个场景有一个价值。玩一次游戏，就是从根走到一个叶子。玩 k 次，看过的场景的价值加起来，
// 最大是多少？同一个场景看了几次，也只算一次
// 对应原库：class162/Code05_Walkthrough1.java、class162/Code05_Walkthrough2.java
// 测试链接：https://www.luogu.com.cn/problem/P10641
//
// 输入：第一行 n（最大 20 万）、k；第二行 n 个数，是每个场景的价值（1 到 2^31 - 1）；
//       后面 n - 1 行，每行 u、v：u 是 v 的父亲。1 号是根
// 输出：一行，最大的和
// 样例输入：
// 5 2
// 4 3 2 1 1
// 1 2
// 1 5
// 2 3
// 2 4
// 样例输出：
// 10

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 200005;
int n, k;
ll w[N];
vector<int> g[N];  // 只放孩子
ll best[N];        // 从 u 开始，一直往下走到叶子，最多能拿多少

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> w[i];
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }
    vector<int> order = {1};
    for (int i = 0; i < (int)order.size(); i++)
        for (int v : g[order[i]]) order.push_back(v);

    vector<ll> chain;  // 每条链一共值多少
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], son = 0;  // son：最值钱的那个孩子
        for (int v : g[u])
            if (best[v] > best[son]) son = v;
        best[u] = w[u] + best[son];  // u 接在 son 的链上面
        for (int v : g[u])
            if (v != son) chain.push_back(best[v]);  // 别的孩子，链到自己这里就断了
    }
    chain.push_back(best[1]);

    sort(chain.begin(), chain.end(), greater<ll>());
    ll ans = 0;
    for (int i = 0; i < k && i < (int)chain.size(); i++) ans += chain[i];  // k 比链还多，就全都要
    cout << ans << "\n";
    return 0;
}
