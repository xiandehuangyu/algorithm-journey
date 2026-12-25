// 一张连通的图，每条边上有一个数。从第 1 个点走到第 n 个点，点和边都可以走很多次，走几次就异或几次
// 路上的数全部异或起来，最大是多少？
// 对应原库：class137/Code04_MaximumXorOfPath1.java、class137/Code04_MaximumXorOfPath2.java
// 测试链接：https://www.luogu.com.cn/problem/P4151
//
// 输入：第一行 n（最大 50000）m（最大 100000）；接着 m 行，每行一条边：两个点，和边上的数（最大 10^18）
//       两个点之间可能有好几条边，也可能有从自己到自己的边
// 输出：最大是多少
// 样例输入：
// 5 7
// 1 2 2
// 1 3 2
// 2 4 1
// 2 5 1
// 4 5 3
// 5 3 4
// 4 3 2
// 样例输出：
// 6

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 50005, M = 100005;
int n, m;
int x[M], y[M];  // 每条边的两头
ll z[M];         // 边上的数
vector<pair<int, ll>> g[N];
bool vis[N];
ll p[N];   // p[u]：从 1 随便找一条路走到 u，路上的数异或起来
ll b[60];  // b[i]：留下来的数里，最高的 1 在第 i 位的那一个。0 是还没有

// 从 1 开始，走到每一个点。不用递归：图可能是一条 5 万个点的链，递归太深，程序会崩溃
void walk() {
    vector<int> q = {1};
    vis[1] = true;
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        for (auto [v, w] : g[u])
            if (!vis[v]) {
                vis[v] = true;
                p[v] = p[u] ^ w;
                q.push_back(v);
            }
    }
}

void add(ll v) {
    for (int i = 59; i >= 0; i--) {
        if (!(v >> i & 1)) continue;
        if (!b[i]) {
            b[i] = v;
            return;
        }
        v ^= b[i];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> x[i] >> y[i] >> z[i];
        g[x[i]].push_back({y[i], z[i]});
        g[y[i]].push_back({x[i], z[i]});
    }
    walk();
    // 每条边都能绕一圈：从 1 走到 x，走过这条边到 y，再从 y 回到 1
    // walk 里走过的边，绕一圈是 0，放进去什么都不会变，所以不用分开写
    for (int i = 1; i <= m; i++) add(p[x[i]] ^ z[i] ^ p[y[i]]);
    ll ans = p[n];  // 先随便走一条路到 n，再看加上哪几圈会变大
    for (int i = 59; i >= 0; i--) ans = max(ans, ans ^ b[i]);
    cout << ans << "\n";
    return 0;
}
