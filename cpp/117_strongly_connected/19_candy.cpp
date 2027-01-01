// n 个小朋友分糖果，每个人至少 1 颗，还有 k 个要求。至少要几颗？满足不了就打印 -1
// 对应原库：class190/Code08_Candy1.java、class190/Code08_Candy2.java
// 测试链接：https://www.luogu.com.cn/problem/P3275
//
// 输入：第一行 n、k（最大 10 万）；后面 k 行，每行 x a b：
//       1：a 和 b 一样多；2：a 比 b 少；3：a 不比 b 少；4：a 比 b 多；5：a 不比 b 多。a 和 b 可能是同一个人
// 输出：至少要几颗，满足不了打印 -1
// 样例输入：
// 5 7
// 1 1 2
// 2 3 2
// 4 4 1
// 3 4 5
// 5 4 5
// 2 3 5
// 4 5 1
// 样例输出：
// 11

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, k;
vector<pair<int, int>> g[N];  // g[a] 里有 {b, c}：a 至少比 b 多 c 颗，c 是 0 或者 1
int cur[N], dfn[N], low[N], tim, sta[N], top, belong[N], cnt;
vector<pair<int, int>> h[N];
int siz[N], candy[N];  // 每一块：有几个人，每个人至少几颗

void tarjan(int s) {
    vector<int> path = {s};  // 不用递归：可能是一条很长的链
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
        }
        if (cur[u] < (int)g[u].size()) {
            int v = g[u][cur[u]++].first;
            if (!dfn[v]) path.push_back(v);
            else if (!belong[v]) low[u] = min(low[u], dfn[v]);
            continue;
        }
        if (dfn[u] == low[u]) {
            cnt++;
            int v;
            do {
                v = sta[top--];
                belong[v] = cnt;
            } while (v != u);
        }
        path.pop_back();
        if (!path.empty()) low[path.back()] = min(low[path.back()], low[u]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    for (int i = 0; i < k; i++) {
        int x, a, b;
        cin >> x >> a >> b;
        if (x == 1) {  // 一样多：谁也不比谁少
            g[a].push_back({b, 0});
            g[b].push_back({a, 0});
        } else if (x == 2) {
            g[b].push_back({a, 1});
        } else if (x == 3) {
            g[a].push_back({b, 0});
        } else if (x == 4) {
            g[a].push_back({b, 1});
        } else {
            g[b].push_back({a, 0});
        }
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i]) tarjan(i);
    for (int u = 1; u <= n; u++) {
        int x = belong[u];
        siz[x]++;
        for (auto [v, c] : g[u]) {
            if (belong[v] != x) {
                h[x].push_back({belong[v], c});
            } else if (c) {  // 绕了一圈，自己要比自己多
                cout << -1 << "\n";
                return 0;
            }
        }
    }
    long long sum = 0;  // 10 万个人，最多的一个要 10 万颗，int 放不下
    for (int x = 1; x <= cnt; x++) {
        candy[x] = 1;
        for (auto [y, c] : h[x]) candy[x] = max(candy[x], candy[y] + c);
        sum += (long long)candy[x] * siz[x];
    }
    cout << sum << "\n";
    return 0;
}
