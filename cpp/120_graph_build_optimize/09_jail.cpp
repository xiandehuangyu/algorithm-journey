// n 个房间，连成一棵树。m 个囚犯，第 i 个要从 S 走到 T，只能走最短的路。每次下一道命令，让一个囚犯走一步，
// 随便哪个房间里，都不能同时有两个囚犯。能不能让所有的囚犯都走到？
// 对应原库：class195/Code09_Jail1.java、class195/Code09_Jail2.java
// 测试链接：https://www.luogu.com.cn/problem/P9520
//
// 输入：第一行有几组（最多 1000）。每组第一行 n；后面 n - 1 行，每行两个房间，之间有一条边；
//       再一行 m（2～n）；后面 m 行，每行 S T。所有的 n 加起来，最多 12 万
//       S 各不相同，T 也各不相同，同一个囚犯的 S 和 T 不一样。一个囚犯的 T，可以是另一个囚犯的 S
// 输出：每组打印一行，能就是 Yes，不能就是 No
// 样例输入：
// 2
// 7
// 1 2
// 2 3
// 3 4
// 4 5
// 3 6
// 6 7
// 2
// 4 1
// 5 7
// 4
// 1 2
// 1 3
// 1 4
// 3
// 2 3
// 3 4
// 4 2
// 样例输出：
// Yes
// No

#include <bits/stdc++.h>
using namespace std;

const int N = 120005, H = 17;  // 最深 12 万层，比 2 的 17 次方小
const int T = N * 33;          // m 个囚犯；每个房间最多 16 种长度，出、入各一个格子
const int E = N * 128;         // 每个格子 2 条边；每个囚犯，最多拆成 62 格

int n, m;
vector<int> tr[N];
int dep[N], to[N][H];
int outId[N][H], inId[N][H], tot;  // 1～m 是囚犯，后面的是格子
int head[T], nxt[E], ver[E], cnt, deg[T], q[T];
int S[N], G[N];  // 第 i 个囚犯从 S[i] 走到 G[i]

void add(int u, int v) {  // u 要比 v 先走
    if (!u || !v) return;  // 这个房间没有人住，或者没有人要来
    ver[++cnt] = v;
    nxt[cnt] = head[u];
    head[u] = cnt;
    deg[v]++;
}

void build() {
    vector<int> order = {1};
    dep[1] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int p = 1; 1 << p <= dep[u]; p++) {
            int v = to[u][p - 1];
            to[u][p] = to[v][p - 1];
            outId[u][p] = ++tot;  // 住在这几个房间里的人，都走了，才轮到它
            add(outId[u][p - 1], tot);
            add(outId[v][p - 1], tot);
            inId[u][p] = ++tot;  // 轮到它了，要来这几个房间的人，才能走
            add(tot, inId[u][p - 1]);
            add(tot, inId[v][p - 1]);
        }
        for (int v : tr[u])
            if (v != to[u][0]) {
                to[v][0] = u;
                dep[v] = dep[u] + 1;
                order.push_back(v);
            }
    }
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    int d = dep[a] - dep[b];
    for (int p = 0; p < H; p++)
        if (d >> p & 1) a = to[a][p];
    if (a == b) return a;
    for (int p = H - 1; p >= 0; p--)
        if (to[a][p] != to[b][p]) {
            a = to[a][p];
            b = to[b][p];
        }
    return to[a][0];
}

// 从 u 开始，往上数 k 个房间。out：住在里面的人，都要比 i 先走；不然，就是要来的人，都要比 i 后走
void link(int u, int k, int i, bool out) {
    for (int p = 0; p < H; p++)
        if (k >> p & 1) {
            if (out) add(outId[u][p], i);
            else add(i, inId[u][p]);
            u = to[u][p];
        }
}

bool solve() {
    cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        tr[a].push_back(b);
        tr[b].push_back(a);
    }
    cin >> m;
    for (int i = 1; i <= m; i++) {
        cin >> S[i] >> G[i];
        outId[S[i]][0] = i;  // 每个房间最多住一个人，最多来一个人，所以最小的格子就是那个人
        inId[G[i]][0] = i;
    }
    tot = m;
    build();
    for (int i = 1; i <= m; i++) {
        int a = S[i], b = G[i], l = lca(a, b), x = dep[a] - dep[l], y = dep[b] - dep[l];
        // 路上除了 a，别的房间里住的人，都要先走开
        link(to[a][0], x, i, true);
        link(b, y, i, true);
        // 路上除了 b，别的房间有人要来，都要等 i 走过去
        link(to[b][0], y, i, false);
        link(a, x, i, false);
    }
    int h = 0, t = 0;
    for (int i = 1; i <= tot; i++)
        if (deg[i] == 0) q[t++] = i;
    while (h < t) {
        int u = q[h++];
        for (int e = head[u]; e; e = nxt[e])
            if (--deg[ver[e]] == 0) q[t++] = ver[e];
    }
    return t == tot;  // 没有绕成一圈，就能一个一个地走完
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cout << (solve() ? "Yes" : "No") << "\n";
        for (int i = 1; i <= tot; i++) head[i] = deg[i] = 0;
        for (int i = 1; i <= n; i++) {
            tr[i].clear();
            fill(to[i], to[i] + H, 0);
            outId[i][0] = inId[i][0] = 0;
        }
        cnt = 0;
    }
    return 0;
}
