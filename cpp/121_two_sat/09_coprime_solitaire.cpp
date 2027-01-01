// 有 n 张卡片，第 i 张正面写着 a，反面写着 b。每张卡片选一面朝上，要让朝上的数两两互质，能不能做到
// 对应原库：class196/Code07_Coprime1.java、class196/Code07_Coprime2.java
// 测试链接：https://www.luogu.com.cn/problem/AT_abc210_f
// 测试链接：https://atcoder.jp/contests/abc210/tasks/abc210_f
//
// 输入：第一行 n（最大 3 万）；后面 n 行，每行 a b（1～200 万）
// 输出：能，打印 Yes；不能，打印 No
// 样例输入：
// 3
// 2 5
// 10 9
// 4 8
// 样例输出：
// Yes

#include <bits/stdc++.h>
using namespace std;

// 200 万以内的数，最多有 7 种质因数，所以格子最多 30000 × 2 × 7 个
const int N = 30005 * 15 * 2, V = 2000000;

int n, tot;
int mn[V + 1];     // 每个数，最小的质因数
int tail[V + 1];   // 每个质数，都有一排格子，这是最后一格
vector<int> g[N];  // 第 i 张卡片，正面朝上是点 2i，反面朝上是点 2i + 1
int cur[N], dfn[N], low[N], tim, sta[N], top, belong[N], cnt;

// 选了 a，就一定要选 b。反过来，没选 b，就一定没选 a。这两条边，总是一起加
void add(int a, int b) {
    g[a].push_back(b);
    g[b ^ 1].push_back(a ^ 1);
}

// 和第 117 章一样，求强连通分量，自己开一个栈。走得到的先分好，belong 小
void tarjan(int s) {
    vector<int> path = {s};
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
        }
        if (cur[u] < (int)g[u].size()) {
            int v = g[u][cur[u]++];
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

// 选了 x，就用上了 v 的每一种质因数。用上同一个质数的，最多只能选一个
void use(int x, int v) {
    while (v > 1) {
        int p = mn[v], c = ++tot;  // 新的一格：用上 p 的，看到这里，选过没有
        while (v % p == 0) v /= p;
        add(x, 2 * c);
        if (tail[p]) {
            add(2 * tail[p], 2 * c);
            add(2 * tail[p], x ^ 1);
        }
        tail[p] = c;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int i = 2; i <= V; i++)
        if (!mn[i])
            for (int j = i; j <= V; j += i)
                if (!mn[j]) mn[j] = i;
    cin >> n;
    tot = n;
    for (int i = 1; i <= n; i++) {
        int a, b;
        cin >> a >> b;
        use(2 * i, a);
        use(2 * i + 1, b);
    }
    for (int u = 2; u <= 2 * tot + 1; u++)
        if (!dfn[u]) tarjan(u);
    bool ok = true;
    for (int u = 2; u <= 2 * tot + 1; u += 2)
        if (belong[u] == belong[u + 1]) ok = false;
    cout << (ok ? "Yes" : "No") << "\n";
    return 0;
}
