// 有 n 个人，分在 k 个组里（有的组可能没有人）。有 m 对人认识。
// 挑两个组，把这两个组里所有的人，重新分成两队，每一队里都不能有认识的人。有几种挑法，能分得开？
// 对应原库：class165/Code04_TeamBuilding1.java、class165/Code04_TeamBuilding2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1444C
// 测试链接：https://codeforces.com/problemset/problem/1444/C
//
// 输入：第一行 n、m、k（最大都是 50 万）；第二行 n 个数，每个人在哪个组；下面 m 行，每行两个人，互相认识
// 输出：有几种挑法
// 样例输入：
// 6 8 3
// 1 1 2 2 3 3
// 1 3
// 1 5
// 1 6
// 2 5
// 2 6
// 3 4
// 3 5
// 5 6
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;

struct Edge {
    int a, b, u, v;  // u 在 a 组，v 在 b 组，a 比 b 小
    bool operator<(const Edge& o) const { return tie(a, b) < tie(o.a, o.b); }
} e[N];
int n, m, k, cnt;
int c[N];     // 每个人在哪个组
bool bad[N];  // bad[i]：第 i 组自己就分不开

// 每个人拆成两个：u 表示"u 去甲队"，u + n 表示"u 去乙队"。连在一起的，就是一定同时发生的
int f[2 * N], sz[2 * N];
int st[2 * N], top;

int find(int x) {
    while (f[x] != x) x = f[x];
    return x;
}

void merge(int x, int y) {
    x = find(x), y = find(y);
    if (x == y) return;
    if (sz[x] < sz[y]) swap(x, y);
    f[y] = x, sz[x] += sz[y];
    st[++top] = y;
}

void undo() {
    int y = st[top--], x = f[y];
    f[y] = y, sz[x] -= sz[y];
}

// u 和 v 要分在两队。做不到，返回 false
bool split(int u, int v) {
    if (find(u) == find(v)) return false;  // u 去甲队，v 就一定也去甲队，分不开了
    merge(u, v + n);                       // u 去甲队，v 就去乙队
    merge(v, u + n);                       // v 去甲队，u 就去乙队
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> k;
    for (int i = 1; i <= n; i++) cin >> c[i];
    for (int i = 1; i <= 2 * n; i++) f[i] = i, sz[i] = 1;
    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        if (c[u] > c[v]) swap(u, v);
        if (c[u] < c[v]) e[++cnt] = {c[u], c[v], u, v};  // 两个组之间的，先存起来
        else if (!split(u, v)) bad[c[u]] = true;         // 同一组里的，现在就加上，以后不用退
    }
    long long good = 0;
    for (int i = 1; i <= k; i++) good += !bad[i];
    long long ans = good * (good - 1) / 2;  // 先当成随便挑两个都行，再一对一对地减
    sort(e + 1, e + cnt + 1);               // 同样的两个组，排在一起
    for (int l = 1, r; l <= cnt; l = r + 1) {
        // 从 l 到 r，是同样的两个组
        r = l;
        while (r < cnt && e[r + 1].a == e[l].a && e[r + 1].b == e[l].b) r++;
        if (bad[e[l].a] || bad[e[l].b]) continue;  // 有一组自己就分不开，一开始就没有算进去
        int old = top;
        for (int i = l; i <= r; i++)
            if (!split(e[i].u, e[i].v)) {
                ans--;
                break;
            }
        while (top > old) undo();
    }
    cout << ans << "\n";
    return 0;
}
