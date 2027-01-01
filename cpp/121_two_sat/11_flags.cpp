// 有 n 面旗，要插在一条直线上，第 i 面只能插在 x 或者 y。离得最近的两面旗，最远能隔多远
// 对应原库：class197/Code02_Flags1.java、class197/Code02_Flags2.java
// 测试链接：https://www.luogu.com.cn/problem/AT_arc069_d
// 测试链接：https://atcoder.jp/contests/arc069/tasks/arc069_d
//
// 输入：第一行 n（2～10000）；后面 n 行，每行 x y（1～10^9）
// 输出：一个数
// 样例输入：
// 3
// 1 3
// 2 5
// 1 9
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 20005, T = N * 2;

int n, k;
pair<int, int> p[N];  // 所有的位置，从左到右排好。每个记着：在哪里，是哪个点
int ls[T], rs[T], tot;
vector<int> g[T];  // 第 i 面旗插在 x，是点 2i；插在 y，是点 2i + 1
int cur[T], dfn[T], low[T], tim, sta[T], top, belong[T], cnt;

// 线段树的一格：走到这一格，里面的位置就都不能插
int build(int l, int r) {
    if (l == r) return p[l].second ^ 1;  // 这个位置不能插，就是要插另一个位置
    int i = tot++, mid = (l + r) / 2;
    ls[i] = build(l, mid);
    rs[i] = build(mid + 1, r);
    g[i].push_back(ls[i]);
    g[i].push_back(rs[i]);
    return i;
}

void toRange(int i, int l, int r, int x, int y, int v) {
    if (x > y) return;  // 这一边，没有这么近的
    if (x <= l && r <= y) {
        g[v].push_back(i);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid) toRange(ls[i], l, mid, x, y, v);
    if (y > mid) toRange(rs[i], mid + 1, r, x, y, v);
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

// 最近的两面旗，至少隔 d，能不能做到
bool check(int d) {
    for (int u = 0; u < T; u++) {
        g[u].clear();
        cur[u] = dfn[u] = belong[u] = 0;
    }
    tim = cnt = 0;
    tot = k;
    int root = build(0, k - 1);
    for (int i = 0; i < k; i++) {
        // 离第 i 个位置不到 d 的，是第 a 个到第 b 个。自己也在里面，要跳过去
        int a = lower_bound(p, p + k, make_pair(p[i].first - d + 1, 0)) - p;
        int b = lower_bound(p, p + k, make_pair(p[i].first + d, 0)) - p - 1;
        toRange(root, 0, k - 1, a, i - 1, p[i].second);  // 插了第 i 个，这些就都不能插
        toRange(root, 0, k - 1, i + 1, b, p[i].second);
    }
    for (int u = 0; u < k; u++)
        if (!dfn[u]) tarjan(u);
    for (int u = 0; u < k; u += 2)
        if (belong[u] == belong[u + 1]) return false;
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    k = 2 * n;
    for (int i = 0; i < k; i++) {
        cin >> p[i].first;
        p[i].second = i;
    }
    sort(p, p + k);
    int l = 0, r = 1000000000;
    while (l < r) {
        int mid = (l + r + 1) / 2;
        if (check(mid)) l = mid;
        else r = mid - 1;
    }
    cout << l << "\n";
    return 0;
}
