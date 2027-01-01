// n 层电网，m 条高压线，连在一起，破坏 i 号线要 t[i] 个人。敌人会偷偷再加一条线，加在哪里不知道，加的这条不能去破坏。
// 你只破坏一条线，要让电网断成两半。至少带几个人，不管敌人加在哪里，都做得到？怎么都做不到，打印 -1
// 对应原库：class192/Code03_PrisonBreak1.java、class192/Code03_PrisonBreak2.java
// 测试链接：https://www.luogu.com.cn/problem/P5234
//
// 输入：第一行 n（最大 50 万）、m（最大 100 万）；后面 m 行，每行 a b t，t 最大 10 万
// 输出：至少带几个人
// 样例输入：
// 4 3
// 1 2 1
// 1 3 2
// 1 4 3
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, M = 1000005, T = 100000;

int n, m, a[M], b[M], t[M];
vector<pair<int, int>> g[N];
int cur[N], dfn[N], low[N], tim, from[N], sta[N], top, belong[N], cnt;
int fa[N], cost[N];  // 缩成一棵树以后，第 x 块上面是哪一块；上面的那条割边，要几个人
int down[N];

void tarjan(int s) {
    vector<int> path = {s};
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
        }
        if (cur[u] < (int)g[u].size()) {
            auto [v, i] = g[u][cur[u]++];
            if (i == from[u]) continue;
            if (!dfn[v]) {
                from[v] = i;
                path.push_back(v);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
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

// 带 limit 个人，够不够
bool check(int limit) {
    fill(down + 1, down + cnt + 1, 0);
    int sum = 0, longest = 0;  // 破坏得了的割边，一共几条；敌人加一条线，最多能护住几条
    for (int x = 1; x < cnt; x++) {
        int y = fa[x], w = cost[x] <= limit;  // 破坏得了的，长度算 1；破坏不了的，护不护住都一样，算 0
        sum += w;
        longest = max(longest, down[y] + down[x] + w);
        down[y] = max(down[y], down[x] + w);
    }
    return longest < sum;  // 护不完，就还剩下能破坏的
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> a[i] >> b[i] >> t[i];
        g[a[i]].push_back({b[i], i});
        g[b[i]].push_back({a[i], i});
    }
    tarjan(1);
    for (int i = 1; i <= m; i++) {
        int x = belong[a[i]], y = belong[b[i]];
        if (x > y) swap(x, y);
        if (x != y) fa[x] = y, cost[x] = t[i];
    }

    int l = 0, r = T, ans = -1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (check(mid)) ans = mid, r = mid - 1;
        else l = mid + 1;
    }
    cout << ans << "\n";
    return 0;
}
