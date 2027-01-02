// 一个仙人掌。从随便哪个点出发，走到 1 号点。点可以重复经过，边不能重复走，最多能走几条边？
// 对应原库：class200/Code03_CactusLongestRoute1.java、class200/Code03_CactusLongestRoute2.java
// 测试链接：https://www.luogu.com.cn/problem/P6335
//
// 输入：第一行 n（最大 1 万）、m；后面 m 行，每行两个点，之间有一条边
// 输出：最多几条边
// 样例输入：
// 6 6
// 1 2
// 1 3
// 2 4
// 3 4
// 3 5
// 5 6
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 10005;

int n, m;
vector<int> g[N];
int fa[N], dfn[N], cur[N];
vector<int> order;
int on[N], cnt;
vector<int> ring[N];
int loop[N];  // 从 x 往下走，最后要回到 x，最多走几条边
int more[N];  // 要是不用回到 x，停在哪里都行，还能多走几条边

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
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    find_rings();
    for (int i = n - 1; i > 0; i--) {
        int x = order[i], f = fa[x];
        if (!on[x]) {  // 只有这一条边，走下去就回不来了，所以只能当最后一段
            more[f] = max(more[f], 1 + loop[x] + more[x]);
        } else if (x == ring[on[x]].back()) {
            vector<int> c = ring[on[x]];
            int s = 0, best = 0;           // best：走进这个环，不回来了，最多走几条
            for (int t = 0; t < 2; t++) {  // 环的两边，都可以走进去，各算一遍
                s = 0;
                for (int u : c) {
                    best = max(best, s + 1 + loop[u] + more[u]);  // 走到 u，再往 u 的下面走，停在那里
                    s += 1 + loop[u];                             // 路过 u：u 下面能走一圈的，都走了
                }
                reverse(c.begin(), c.end());
            }
            s++;                               // 再走一条边，回到 f，绕完一整圈
            more[f] = max(more[f], best - s);  // 不绕完，换成停在环里，多走几条
            loop[f] += s;
        }
    }
    cout << loop[1] + more[1] << "\n";  // 走到 1，倒过来就是从 1 出发
    return 0;
}
