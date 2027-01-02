// n 个星球连成一棵树，每条航道有长度。有 m 个计划，每个计划从 a 飞到 b。可以选一条航道，把它的长度变成 0。最长的计划，最短能是多长？
// 对应原库：class122/Code05_TransportPlan1.java、class122/Code05_TransportPlan2.java、class122/Code05_TransportPlan3.java
// 测试链接：https://www.luogu.com.cn/problem/P2680
//
// 输入：第一行 n m（最大都是 300000）；下面 n - 1 行，每行两个星球、航道有多长（0 到 1000）；下面 m 行，每行一个计划
// 输出：最长的计划，最短能是多长
// 样例输入：
// 6 3
// 1 2 3
// 1 6 4
// 3 1 7
// 4 3 6
// 3 5 5
// 3 6
// 2 5
// 4 5
// 样例输出：
// 11

#include <bits/stdc++.h>
using namespace std;

const int N = 300005;
vector<pair<int, int>> g[N], ask[N];   // ask[u]：和 u 有关的计划，{另一头, 第几个计划}
vector<int> q;                         // 走到的顺序。父亲总在孩子的前面
int n, m, par[N], up[N], dis[N];       // 父亲、和父亲之间的航道有多长、离根多远
int fa[N];                             // 并查集，求最近公共祖先用
bool come[N];                          // 来过没有
int a[N], b[N], c[N], len[N], cnt[N];  // 每个计划的两头、最近公共祖先、长度
int longest;                           // 最长的计划

int find(int x) {
    while (fa[x] != x) x = fa[x] = fa[fa[x]];
    return x;
}

// 把树走一遍，所有计划的最近公共祖先一次答完，讲解在第 73 章题目 4。时间限制只有 1 秒，这样比倍增快
void walk() {
    for (int i = 1; i <= n; i++) fa[i] = i;
    vector<int> st = {1};
    int last = 0;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        while (last != par[u]) {
            fa[last] = par[last];
            last = par[last];
        }
        last = u;
        come[u] = true;
        q.push_back(u);
        for (auto [v, i] : ask[u])
            if (come[v]) c[i] = find(v);
        for (auto [v, w] : g[u])
            if (v != par[u]) {
                par[v] = u;
                up[v] = w;
                dis[v] = dis[u] + w;
                st.push_back(v);
            }
    }
}

// 去掉一条航道，让每个计划都不超过 x，做得到吗？
bool ok(int x) {
    fill(cnt, cnt + n + 1, 0);
    int k = 0;  // 有几个计划超过了 x
    for (int i = 0; i < m; i++)
        if (len[i] > x) {
            k++;
            cnt[a[i]]++;
            cnt[b[i]]++;
            cnt[c[i]] -= 2;
        }
    for (int i = n - 1; i > 0; i--) {
        int u = q[i];
        // u 和父亲之间的航道，超过的计划全都要走它。去掉它，最长的降到 x 以下，别的就更没有问题了
        if (cnt[u] == k && longest - up[u] <= x) return true;
        cnt[par[u]] += cnt[u];
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    int big = 0;  // 最长的航道
    for (int i = 1; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].push_back({y, w});
        g[y].push_back({x, w});
        big = max(big, w);
    }
    for (int i = 0; i < m; i++) {
        cin >> a[i] >> b[i];
        ask[a[i]].push_back({b[i], i});
        ask[b[i]].push_back({a[i], i});
    }
    walk();
    for (int i = 0; i < m; i++) {
        len[i] = dis[a[i]] + dis[b[i]] - 2 * dis[c[i]];
        longest = max(longest, len[i]);
    }
    // 只能去掉一条航道，所以最多降 big。从这里开始二分，只要试 10 次左右
    int l = max(0, longest - big), r = longest;
    while (l < r) {
        int mid = (l + r) / 2;
        if (ok(mid)) r = mid;
        else l = mid + 1;
    }
    cout << l << "\n";
    return 0;
}
