// n 个宇航员，三个任务。年龄不比平均年龄小的，可以做 A；比平均年龄小的，可以做 B；C 谁都可以做。
// 有 m 对宇航员互相讨厌，不能做同一个任务。给每个人分一个任务
// 对应原库：class196/Code03_Astronauts1.java、class196/Code03_Astronauts2.java
// 测试链接：https://www.luogu.com.cn/problem/UVA1391
//
// 输入：有很多组，读到 0 0 为止。每组第一行 n、m（最大 10 万）；后面 n 行，每行一个年龄（0～200）；
//       后面 m 行，每行 x y：这两个人互相讨厌
// 输出：每组打印 n 行，每个人做哪个任务，随便哪一种都行；做不到，打印 No solution.
// 样例输入：
// 4 3
// 20
// 20
// 40
// 40
// 1 2
// 2 3
// 3 4
// 2 1
// 30
// 30
// 1 2
// 0 0
// 样例输出：
// B
// C
// A
// C
// A
// C

#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int n, m, age[N];
vector<int> g[N];  // 第 i 个人做自己的任务（A 或者 B），是点 2i；做 C，是点 2i + 1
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n >> m && n) {
        int sum = 0;
        for (int i = 1; i <= n; i++) {
            cin >> age[i];
            sum += age[i];
        }
        for (int u = 2; u <= 2 * n + 1; u++) {
            g[u].clear();
            cur[u] = dfn[u] = belong[u] = 0;
        }
        tim = cnt = 0;
        auto old = [&](int i) { return age[i] * n >= sum; };  // 乘过来比，不用除，就没有小数
        while (m--) {
            int x, y;
            cin >> x >> y;
            add(2 * x + 1, 2 * y);                          // 不能都做 C
            if (old(x) == old(y)) add(2 * x, 2 * y + 1);    // 自己的任务是同一个，就不能都做自己的
        }
        for (int u = 2; u <= 2 * n + 1; u++)
            if (!dfn[u]) tarjan(u);
        bool ok = true;
        for (int i = 1; i <= n; i++)
            if (belong[2 * i] == belong[2 * i + 1]) ok = false;
        if (!ok) {
            cout << "No solution.\n";
            continue;
        }
        for (int i = 1; i <= n; i++) {
            if (belong[2 * i + 1] < belong[2 * i]) cout << "C\n";
            else cout << (old(i) ? "A\n" : "B\n");
        }
    }
    return 0;
}
