// 一个连通的图，n 个点，n 条边，每条边有长度。拆掉一条边，剩下的还要连通。拆完以后，最远的两个点隔多远？
// 让它尽量小，最小是几
// 对应原库：class199/Code05_DiameterMinimize1.java、class199/Code05_DiameterMinimize2.java
// 测试链接：https://www.luogu.com.cn/problem/CF835F
//
// 输入：第一行 n（3～20 万）；后面 n 行，每行 u v w：u 和 v 之间有一条边，长 w（最大 10^9）。没有重复的边
// 输出：一个数
// 样例输入：
// 5
// 2 3 7
// 3 1 9
// 4 1 8
// 3 5 4
// 4 5 5
// 样例输出：
// 18

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 200005;
const ll INF = 1e18;

int n, deg[N];
vector<pair<int, int>> g[N];
ll h[N];  // 从 u 出发，往挂在它下面的树里走，最远能走多远

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    // 剥叶子，和题目 2 一样。顺便算出树高，还有树里面最远的两个点
    ll inside = 0;
    vector<int> q;
    for (int i = 1; i <= n; i++) {
        deg[i] = g[i].size();
        if (deg[i] == 1) q.push_back(i);
    }
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i];
        deg[u] = 0;
        for (auto [v, w] : g[u])
            if (deg[v]) {
                inside = max(inside, h[v] + h[u] + w);
                h[v] = max(h[v], h[u] + w);
                if (--deg[v] == 1) q.push_back(v);
            }
    }
    // 剩下的是环。随便从一个点出发绕一圈，按顺序记下来：树高，从出发的点走过来多远
    int start = 1;
    while (!deg[start]) start++;
    vector<ll> H, S;
    ll all = 0;  // 绕完以后，就是一整圈的长度
    int u = start, from = 0;
    do {
        H.push_back(h[u]);
        S.push_back(all);
        for (auto [v, w] : g[u])
            if (deg[v] && v != from) {  // 环上的两个邻居，不回头，就是下一个
                from = u, u = v, all += w;
                break;
            }
    } while (u != start);
    int k = H.size();
    // 后面的一段，i～k-1：
    // len[i]：从 0 号点反着走，走进这一段，最远多远；dia[i]：这一段里，最远的两棵树隔多远
    vector<ll> len(k + 1), dia(k + 1);
    ll best = -INF;
    for (int i = k - 1; i >= 0; i--) {
        len[i] = max(len[i + 1], all - S[i] + H[i]);
        dia[i] = max(dia[i + 1], H[i] - S[i] + best);
        best = max(best, H[i] + S[i]);
    }
    // 前面的一段，0～i，一边走一边算：l 是从 0 号点顺着走，最远多远；d 是这一段里，最远的两棵树隔多远
    ll ans = INF, l = 0, d = 0;
    best = -INF;
    for (int i = 0; i < k; i++) {
        l = max(l, S[i] + H[i]);
        d = max(d, H[i] + S[i] + best);
        best = max(best, H[i] - S[i]);
        // 拆掉 i 和下一个点之间的边：两个点都在前面，都在后面，或者一个在前面一个在后面，要经过 0 号点
        ans = min(ans, max({d, dia[i + 1], l + len[i + 1]}));
    }
    cout << max(ans, inside) << "\n";
    return 0;
}
