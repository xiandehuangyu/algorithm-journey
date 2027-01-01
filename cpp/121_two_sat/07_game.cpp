// n 场比赛，三辆车 A、B、C。第 i 场的地图是 a，就不能用 A；是 b，不能用 B；是 c，不能用 C；是 x，哪辆都能用。
// x 最多 8 场。有 m 条要求，每条是：第 i 场用了 h1，第 j 场就要用 h2。给每一场选一辆车
// 对应原库：class197/Code04_Game1.java、class197/Code04_Game2.java
// 测试链接：https://www.luogu.com.cn/problem/P3825
//
// 输入：第一行 n（最大 5 万）、d（有几场是 x）；第二行 n 个字母；第三行 m（最大 10 万）；后面 m 行，每行 i h1 j h2
// 输出：n 个字母，每一场用哪辆车，随便哪一种都行；做不到，打印 -1
// 样例输入：
// 3 1
// xcc
// 1
// 1 A 2 B
// 样例输出：
// BAA

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, d, m;
string kind;  // 每一场的地图是哪一种
int p1[N], p2[N];
char h1[N], h2[N];
vector<int> g[N];  // 去掉不能用的车，剩下两辆。用前面的一辆，是点 2i；用后面的一辆，是点 2i + 1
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

// 第 i 场用 h 这辆车，是哪一个点。这张地图不能用它，就是 -1
int node(int i, char h) {
    int car = h - 'A', no = kind[i] - 'a';
    if (car == no) return -1;
    return 2 * i + (car > no ? car - 1 : car);
}

// 地图里已经没有 x 了，能不能做到
bool solve() {
    for (int u = 0; u < 2 * n; u++) {
        g[u].clear();
        cur[u] = dfn[u] = belong[u] = 0;
    }
    tim = cnt = 0;
    for (int i = 0; i < m; i++) {
        int a = node(p1[i], h1[i]), b = node(p2[i], h2[i]);
        if (a == -1) continue;       // 第一句不可能成立，这条要求就不用管
        if (b == -1) add(a, a ^ 1);  // 第二句做不到，所以第一句不能成立：让 a 变成矛盾
        else add(a, b);
    }
    for (int u = 0; u < 2 * n; u++)
        if (!dfn[u]) tarjan(u);
    for (int u = 0; u < 2 * n; u += 2)
        if (belong[u] == belong[u + 1]) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> d >> kind >> m;
    for (int i = 0; i < m; i++) {
        cin >> p1[i] >> h1[i] >> p2[i] >> h2[i];
        p1[i]--, p2[i]--;
    }
    vector<int> x;
    for (int i = 0; i < n; i++)
        if (kind[i] == 'x') x.push_back(i);
    for (int k = 0; k < 1 << d; k++) {
        // 当成 a，可以用 B 和 C；当成 b，可以用 A 和 C。两种都试过，三辆车就都试到了，不用再当成 c
        for (int i = 0; i < d; i++) kind[x[i]] = k >> i & 1 ? 'b' : 'a';
        if (!solve()) continue;
        for (int i = 0; i < n; i++) {
            int t = belong[2 * i + 1] < belong[2 * i], no = kind[i] - 'a';
            cout << char('A' + (t >= no ? t + 1 : t));
        }
        cout << "\n";
        return 0;
    }
    cout << -1 << "\n";
    return 0;
}
