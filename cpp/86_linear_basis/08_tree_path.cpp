// 一棵树，每个点上有一个数。q 次问：从 x 走到 y，路上的数随便选几个（两头也算），异或起来最大是多少？
// 对应原库：class137/Code03_LuckyNumber1.java、class137/Code03_LuckyNumber2.java
// 测试链接：https://www.luogu.com.cn/problem/P3292
//
// 输入：第一行 n（最大 20000）q（最大 200000）；第二行 n 个数，不超过 2 的 60 次方
//       接着 n - 1 行，每行两个点，中间有一条边；接着 q 行，每行 x y
// 输出：q 行
// 样例输入：
// 4 2
// 11 5 7 9
// 1 2
// 1 3
// 1 4
// 2 3
// 1 4
// 样例输出：
// 14
// 11

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 20005, H = 15;  // 最多往上走 19999 步，比 2 的 15 次方小
vector<int> g[N];
ll a[N];
int dep[N], to[N][H];  // 第几层；从 u 往上跳 2 的 p 次方步到谁。和第 73 章一样
ll b[N][61];           // b[u][i]：从根到 u 的这些数，留下来的，最高的 1 在第 i 位的那一个。0 是还没有
int d[N][61];          // d[u][i]：b[u][i] 是用第 d[u][i] 层和更深的点凑出来的。没有就是 0

// 把第 u 个点的数，放进 b[u]。能留深的，就留深的
void add(int u) {
    ll x = a[u];
    int k = dep[u];
    for (int i = 60; i >= 0; i--) {
        if (!(x >> i & 1)) continue;
        if (!b[u][i]) {
            b[u][i] = x;
            d[u][i] = k;
            return;
        }
        if (k > d[u][i]) {  // 手上的更深：手上的留在这里，把原来的换出来，接着往低位放
            swap(x, b[u][i]);
            swap(k, d[u][i]);
        }
        x ^= b[u][i];
    }
}

void build() {
    vector<int> q = {1};
    dep[1] = 1;
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i], f = to[u][0];
        for (int p = 1; p < H; p++) to[u][p] = to[to[u][p - 1]][p - 1];
        for (int j = 0; j <= 60; j++) {  // 先抄父亲的，再放自己
            b[u][j] = b[f][j];
            d[u][j] = d[f][j];
        }
        add(u);
        for (int v : g[u])
            if (v != f) {
                to[v][0] = u;
                dep[v] = dep[u] + 1;
                q.push_back(v);
            }
    }
}

int lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    int k = dep[x] - dep[y];
    for (int p = 0; p < H; p++)
        if (k >> p & 1) x = to[x][p];
    if (x == y) return x;
    for (int p = H - 1; p >= 0; p--)
        if (to[x][p] != to[y][p]) {
            x = to[x][p];
            y = to[y][p];
        }
    return to[x][0];
}

ll ask(int x, int y) {
    int k = dep[lca(x, y)];  // 第 k 层上面的点，都不在路上
    ll s[61];
    // x 这边够深的，直接拿过来
    for (int i = 0; i <= 60; i++) s[i] = d[x][i] >= k ? b[x][i] : 0;
    // y 这边够深的，一个一个放进去
    for (int i = 60; i >= 0; i--) {
        if (d[y][i] < k) continue;
        ll v = b[y][i];
        for (int j = i; j >= 0; j--) {
            if (!(v >> j & 1)) continue;
            if (!s[j]) {
                s[j] = v;
                break;
            }
            v ^= s[j];
        }
    }
    ll ans = 0;
    for (int i = 60; i >= 0; i--) ans = max(ans, ans ^ s[i]);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    build();
    while (q--) {
        int x, y;
        cin >> x >> y;
        cout << ask(x, y) << "\n";
    }
    return 0;
}
