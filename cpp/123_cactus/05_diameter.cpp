// 一个仙人掌，每条边长 1。两个点隔多远，说的是走最短的路。最远的两个点，隔多远？
// 对应原库：class200/Code05_CactusDiameter1.java、class200/Code05_CactusDiameter2.java
// 测试链接：https://www.luogu.com.cn/problem/P4244
//
// 输入：第一行 n（最大 5 万）、m；后面 m 行，每行先是 k，再是 k 个点，挨着的两个点之间有一条边。每条边只会出现一次
// 输出：隔多远
// 样例输入：
// 15 3
// 9 1 2 3 4 5 6 7 8 3
// 7 2 9 10 11 12 13 10
// 5 2 14 9 15 10
// 样例输出：
// 8

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;

int n, m;
vector<int> g[N];
int fa[N], dfn[N], cur[N];
vector<int> order;
int on[N], cnt;
vector<int> ring[N];
int h[N];        // 从 x 往下走，最远的点有多远
int que[N * 2];  // 单调队列
int ans;

void find_rings() {  // 和题目 3 一样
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
        int k, x, y;
        cin >> k >> x;
        while (--k) {
            cin >> y;
            g[x].push_back(y);
            g[y].push_back(x);
            x = y;
        }
    }
    find_rings();
    for (int i = n - 1; i > 0; i--) {
        int x = order[i], f = fa[x];
        if (!on[x]) {
            ans = max(ans, h[f] + 1 + h[x]);  // 在 f 这里拐弯：以前最远的，接上 x 这一边
            h[f] = max(h[f], 1 + h[x]);
        } else if (x == ring[on[x]].back()) {
            vector<int> b = {h[f]};  // 环上的每个点，往下最远多远。f 排第 0 个
            for (int u : ring[on[x]]) b.push_back(h[u]);
            int k = b.size(), l = 0, r = 0;    // 环上有 k 个点，一圈长 k。que[l..r-1] 是队列
            for (int p = 0; p < 2 * k; p++) {  // 环抄两遍，第 p 个就是 b[p % k]
                while (l < r && (p - que[l]) * 2 > k) l++;  // 超过半圈的不要，那不是短的那一边
                if (l < r) ans = max(ans, b[p % k] + p + b[que[l] % k] - que[l]);
                while (l < r && b[que[r - 1] % k] - que[r - 1] <= b[p % k] - p) r--;
                que[r++] = p;
            }
            // 从 f 走到 p，走短的那一边
            for (int p = 1; p < k; p++) h[f] = max(h[f], b[p] + min(p, k - p));
        }
    }
    cout << ans << "\n";
    return 0;
}
