// n 个小镇连成一棵树，每个小镇属于一个城市，一共 k 个城市。
// 想选一个城市当首都：在首都的任何两个小镇之间走，都不用走到首都外面去。
// 可以把别的城市合并进来，合并一次，少一个城市。最少合并几次？
// 对应原库：class184/Code01_Capital1.java、class184/Code01_Capital2.java
// 测试链接：https://www.luogu.com.cn/problem/P7215
//
// 输入：第一行 n k（最大 20 万）；后面 n - 1 行，每行一条边；再 n 行，每个小镇属于哪个城市
// 输出：最少合并几次
// 样例输入：
// 6 3
// 2 1
// 3 5
// 6 2
// 3 4
// 2 3
// 1
// 3
// 1
// 2
// 3
// 2
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, INF = 1e9;

int n, k, city[N];
int ans = INF;
int siz[N], fa[N], q[N];
bool del[N];
vector<int> g[N], town[N];  // town[x]：x 号城市有哪些小镇
int root[N];                // 最近一次，是拿谁当重心走到这里的。不是 c，就是不在这一块里
bool in[N];                 // 这个城市选了没有

int walk(int s) {
    int len = 0;
    q[len++] = s, fa[s] = 0;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (int v : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u;
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s) {
    int len = walk(s);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

// 首都里一定有 c，而且只在这一块里面，最少要几个城市
int cities(int c) {
    int len = walk(c);
    for (int i = 0; i < len; i++) root[q[i]] = c, in[city[q[i]]] = false;
    vector<int> todo = {city[c]};  // 选了哪些城市。选了一个，还会带进来别的
    in[city[c]] = true;
    for (size_t i = 0; i < todo.size(); i++)
        for (int u : town[todo[i]]) {
            if (root[u] != c) return INF;  // 有小镇在这一块外面，要走过拿掉了的点。那种情况，前面算过了
            if (u == c) continue;
            // u 要能走到 c，父亲就得在首都里。只看父亲就够了：父亲的城市选了，也会去看父亲的父亲
            int x = city[fa[u]];
            if (!in[x]) in[x] = true, todo.push_back(x);
        }
    return todo.size();
}

void solve(int s) {
    int c = centroid(s);
    ans = min(ans, cities(c));
    del[c] = true;
    for (int v : g[c])
        if (!del[v]) solve(v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    for (int i = 1; i <= n; i++) {
        cin >> city[i];
        town[city[i]].push_back(i);
    }
    solve(1);
    cout << ans - 1 << "\n";  // 选了几个城市，就合并几次再减 1
    return 0;
}
