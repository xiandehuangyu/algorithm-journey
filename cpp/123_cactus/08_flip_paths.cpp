// 一个仙人掌，没有重复的边，每个环都有奇数条边，所以从 x 走到 1，不重复经过点，最短的路只有一条，最长的路也只有一条。
// 一开始，点都是黑的。三种操作：
//   1 x：从 x 到 1，最短的路上的点，都换颜色，黑变白，白变黑
//   2 x：从 x 到 1，最长的路上的点，都换颜色
//   3 x：从 1 到 x，所有走法会走到的边，全都断开，这时候和 x 连着的点（包括 x）里，有几个是黑的？
// 对应原库：class200/Code08_CactusPathFlip1.java、class200/Code08_CactusPathFlip2.java
// 测试链接：https://uoj.ac/problem/158
//
// 输入：第一行 n、m、q（最大都是 5 万）；后面 m 行，每行两个点，之间有一条边；再 q 行，每行一个操作
// 输出：每次问，打印一行
// 样例输入：
// 9 10 6
// 1 2
// 2 3
// 3 4
// 4 5
// 5 1
// 2 8
// 4 6
// 6 7
// 7 4
// 7 9
// 1 9
// 3 4
// 2 6
// 3 4
// 3 2
// 3 1
// 样例输出：
// 1
// 2
// 1
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 50005;

int n, m, q;
vector<int> g[N];
int fa[N], dfn[N], cur[N];
vector<int> order;
int on[N], cnt;
int pos[N];  // 顺着环数，x 是最上面那个点后面的第几个

// 圆方树。方点下面的点，顺着环排
int up[N * 2], sz[N * 2], son[N * 2], top[N * 2];
vector<int> kids[N * 2];
vector<int> seq;

void find_rings() {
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
            for (int x = u; x != v; x = fa[x]) {
                on[x] = cnt;
                kids[n + cnt].push_back(x);
                pos[x] = kids[n + cnt].size();
            }
        }
    }
}

// 每个点排一个号。一种点放一个记号：
// 1：在重链上，往上走一定经过它
// 2：在环上，从这个环的重儿子往上走，短的那一边经过它
// 4：长的那一边经过它
// 走最短的路，就换 1 和 2；走最长的路，就换 1 和 4
int num[N * 2], now, kind[N * 2];
int L[N * 2], R[N * 2];  // x 下面的点，排在 L[x]～R[x]，x 自己不算

void number(int t) {  // t 是链头。先排这条链，再从下往上，排挂在链上的
    vector<int> chain;
    for (int x = t; x; x = son[x]) {
        chain.push_back(x);
        top[x] = t;
        if (!num[x]) num[x] = ++now, kind[now] = x <= n ? 1 : 0;  // 方点也占一个号，只是不算数
        L[x] = now + 1;
        if (x <= n) continue;
        int h = son[x], len = kids[x].size() + 1;
        for (int v : kids[x])
            if (v != h) num[v] = ++now, kind[now] = (pos[v] < pos[h]) == (pos[h] * 2 < len) ? 2 : 4;
    }
    reverse(chain.begin(), chain.end());
    for (int x : chain) {
        for (int v : kids[x])
            if (v != son[x]) number(v);  // 换一条轻边，子树至少小一半，所以递归最多十几层
        R[x] = now;
    }
}

void build() {
    for (int x : order) {
        int p = fa[x];
        if (on[x]) {
            p = n + on[x];
            if (!up[p]) up[p] = fa[x], kids[fa[x]].push_back(p), seq.push_back(p);
        } else if (p) {
            kids[p].push_back(x);
        }
        up[x] = p;
        seq.push_back(x);
    }
    for (int i = (int)seq.size() - 1; i >= 0; i--) {
        int x = seq[i], p = up[x];
        sz[x]++, sz[p] += sz[x];
        if (sz[x] > sz[son[p]]) son[p] = x;
    }
    number(1);
}

// 线段树。三种点分开数：一共几个，几个是黑的
int total[N * 8][3], black[N * 8][3], tag[N * 8];

void flip(int i, int mask) {  // mask 里有的那几种，都换颜色
    for (int k = 0; k < 3; k++)
        if (mask >> k & 1) black[i][k] = total[i][k] - black[i][k];
    tag[i] ^= mask;
}

void pull(int i) {
    for (int k = 0; k < 3; k++) black[i][k] = black[i * 2][k] + black[i * 2 + 1][k];
}

void init(int i, int l, int r) {
    if (l == r) {
        for (int k = 0; k < 3; k++) total[i][k] = black[i][k] = kind[l] >> k & 1;
        return;
    }
    int mid = (l + r) / 2;
    init(i * 2, l, mid);
    init(i * 2 + 1, mid + 1, r);
    for (int k = 0; k < 3; k++) total[i][k] = total[i * 2][k] + total[i * 2 + 1][k];
    pull(i);
}

void change(int i, int l, int r, int a, int b, int mask) {  // 排在 a～b 的
    if (a > b) return;
    if (a <= l && r <= b) return flip(i, mask);
    if (tag[i]) flip(i * 2, tag[i]), flip(i * 2 + 1, tag[i]), tag[i] = 0;
    int mid = (l + r) / 2;
    if (a <= mid) change(i * 2, l, mid, a, b, mask);
    if (b > mid) change(i * 2 + 1, mid + 1, r, a, b, mask);
    pull(i);
}

int count(int i, int l, int r, int a, int b) {
    if (a > b) return 0;
    if (a <= l && r <= b) return black[i][0] + black[i][1] + black[i][2];
    if (tag[i]) flip(i * 2, tag[i]), flip(i * 2 + 1, tag[i]), tag[i] = 0;
    int mid = (l + r) / 2, s = 0;
    if (a <= mid) s += count(i * 2, l, mid, a, b);
    if (b > mid) s += count(i * 2 + 1, mid + 1, r, a, b);
    return s;
}

void walk(int x, bool shortest) {
    while (x) {
        int t = top[x], mask = shortest ? 1 | 2 : 1 | 4;
        if (t > n || !on[t]) {  // 整条链，一直换到链头
            change(1, 1, now, num[t], num[x], mask);
            x = up[t];
            continue;
        }
        // 链头 t 是环上的点，它和环上别的点排在一起，不在链这一段里
        if (x != t) change(1, 1, now, num[son[t]], num[x], mask);
        // 从 t 绕着环走到最上面，经过的点都要换，不管是哪一种
        int p = up[t], h = son[p];
        bool front = (pos[t] * 2 < (int)kids[p].size() + 1) == shortest;  // 是不是走排在前面的那一边
        if (front) change(1, 1, now, num[p] + 1, num[t], 7);
        else change(1, 1, now, num[t], num[h] - 1, 7);
        if ((pos[h] < pos[t]) == front) change(1, 1, now, num[h], num[h], 7);  // 重儿子排在链上，要单独换
        x = up[p];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> q;
    while (m--) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    find_rings();
    build();
    init(1, 1, now);
    while (q--) {
        int op, x;
        cin >> op >> x;
        if (op < 3) walk(x, op == 1);
        else cout << count(1, 1, now, num[x], num[x]) + count(1, 1, now, L[x], R[x]) << "\n";
    }
    return 0;
}
