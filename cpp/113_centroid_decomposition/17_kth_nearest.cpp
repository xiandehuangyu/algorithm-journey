// 一棵有 n 个点的树，边有长度。对每个点 x，别的点里，离它第 k 近的有多远？
// 对应原库：class185/Code03_AtmTree1.java、class185/Code03_AtmTree2.java
// 测试链接：https://www.luogu.com.cn/problem/P10604
//
// 输入：第一行 n k（n 最大 15000，k 最大 5000，k 比 n 小）；后面 n - 1 行，每行 x y w（1 <= w <= 10）
// 输出：n 行，第 i 行是 i 号点的答案
// 样例输入：
// 5 2
// 1 5 2
// 1 2 4
// 2 3 6
// 2 4 5
// 样例输出：
// 4
// 5
// 10
// 9
// 6

#include <bits/stdc++.h>
using namespace std;

const int N = 15005, LOG = 15;

int siz[N], fa[N], q[N];
bool del[N];
vector<pair<int, int>> g[N];
int up[N], lev[N], dis[LOG][N];
// c 这一块里的点，离 c 多远，离 up[c] 多远，都从小到大排好。不会再改，所以不用树状数组
vector<int> all[N], part[N];

int walk(int s, int k) {
    int len = 0;
    q[len++] = s, fa[s] = 0, dis[k][s] = 0;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (auto [v, w] : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, dis[k][v] = dis[k][u] + w;
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s, int k) {
    int len = walk(s, k);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

void build(int s, int p, int k) {
    int c = centroid(s, k);
    up[c] = p, lev[c] = k;
    int len = walk(c, k);
    for (int i = 0; i < len; i++) {
        all[c].push_back(dis[k][q[i]]);
        if (p) part[c].push_back(dis[k - 1][q[i]]);
    }
    sort(all[c].begin(), all[c].end());
    sort(part[c].begin(), part[c].end());
    del[c] = true;
    for (auto [v, w] : g[c])
        if (!del[v]) build(v, c, k + 1);
}

int upto(vector<int>& a, int x) {  // 排好的数里，不超过 x 的有几个
    return upper_bound(a.begin(), a.end(), x) - a.begin();
}

// 离 x 不超过 d 的，有几个点？x 自己也算
int count(int x, int d) {
    int res = 0;
    for (int c = x, son = 0; c; son = c, c = up[c]) {
        int e = d - dis[lev[c]][x];
        if (e < 0) continue;
        res += upto(all[c], e);
        if (son) res -= upto(part[son], e);
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k, total = 0;  // total：所有的边加起来，答案不会比它大
    cin >> n >> k;
    for (int i = 1; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].push_back({y, w});
        g[y].push_back({x, w});
        total += w;
    }
    build(1, 0, 1);
    for (int x = 1; x <= n; x++) {
        int l = 1, r = total;  // 猜一个 d：不超过 d 的，有没有 k 个
        while (l < r) {
            int mid = (l + r) / 2;
            if (count(x, mid) - 1 >= k) r = mid;  // x 自己不算，所以减 1
            else l = mid + 1;
        }
        cout << l << "\n";
    }
    return 0;
}
