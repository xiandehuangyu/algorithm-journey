// 一棵有 n 个点的树，走一条边算 1 步。每个点是黑的或者白的，一开始全是黑的。m 次操作：
// C x：把 x 的颜色翻一下，黑的变白，白的变黑。
// G：最远的两个黑点，隔几步？只有一个黑点就是 0，一个也没有就是 -1。
// 对应原库：class185/Code07_HideSeek1.java、class185/Code07_HideSeek2.java
// 测试链接：https://www.luogu.com.cn/problem/P2056
//
// 输入：第一行 n（最大 10 万）；后面 n - 1 行，每行一条边；再一行 m（最大 50 万）；再 m 行，每行一个操作
// 输出：每个 G 一行
// 样例输入：
// 8
// 1 2
// 2 3
// 3 4
// 3 5
// 3 6
// 6 7
// 6 8
// 7
// G
// C 1
// G
// C 2
// G
// C 1
// G
// 样例输出：
// 4
// 3
// 3
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, LOG = 18;

struct Heap {  // 能删的堆，最大的在最上面。要删谁，先写在 b 里，等它到了最上面，再真的拿走
    priority_queue<int> a, b;

    void push(int x) { a.push(x); }

    void erase(int x) { b.push(x); }

    int top() {  // 最大的是几。空的就是 -1
        while (!b.empty() && a.top() == b.top()) a.pop(), b.pop();
        return a.empty() ? -1 : a.top();
    }

    int two() {  // 最大的两个加起来。不到两个就是 -1
        if (a.size() - b.size() < 2) return -1;
        int x = top();
        a.pop();
        int y = top();
        a.push(x);
        return x + y;
    }
};

int n, m, total;  // total：现在有几个黑点
int siz[N], fa[N], q[N];
bool del[N], black[N];
vector<int> g[N];
int up[N], lev[N], dis[LOG][N];
Heap part[N];  // c 这一块里，每个黑点，离 up[c] 几步
Heap side[N];  // c 的每一边，最远的一个黑点，离 c 几步。c 自己是黑的，再放一个 0
Heap best;     // 每个重心的 side 里，最大的两个加起来

int walk(int s, int k) {
    int len = 0;
    q[len++] = s, fa[s] = 0, dis[k][s] = 0;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (int v : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, dis[k][v] = dis[k][u] + 1;
            q[len++] = v;
        }
    }
    return len;
}

int centroid(int s, int k) {
    int len = walk(s, k);
    for (int i = len - 1;; i--) {
        int u = q[i];
        if (siz[u] * 2 >= len) return u;
        siz[fa[u]] += siz[u];
    }
}

void build(int s, int p, int k) {
    int c = centroid(s, k);
    up[c] = p, lev[c] = k;
    walk(c, k);
    del[c] = true;
    for (int v : g[c])
        if (!del[v]) build(v, c, k + 1);
}

// c 有一边，最远的黑点，本来是 x 步，现在是 y 步。-1 就是没有黑点
void fix(int c, int x, int y) {
    if (x == y) return;
    int old = side[c].two();
    if (x >= 0) side[c].erase(x);
    if (y >= 0) side[c].push(y);
    int now = side[c].two();
    if (old == now) return;
    if (old >= 0) best.erase(old);
    if (now >= 0) best.push(now);
}

void flip(int x) {
    black[x] = !black[x];
    total += black[x] ? 1 : -1;
    if (black[x]) fix(x, -1, 0);  // x 自己当头的时候，它离自己 0 步，也算一边
    else fix(x, 0, -1);
    for (int c = x; up[c]; c = up[c]) {
        int d = dis[lev[c] - 1][x], old = part[c].top();
        if (black[x]) part[c].push(d);
        else part[c].erase(d);
        fix(up[c], old, part[c].top());
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    build(1, 0, 1);
    for (int i = 1; i <= n; i++) flip(i);
    cin >> m;
    while (m--) {
        char op;
        cin >> op;
        if (op == 'C') {
            int x;
            cin >> x;
            flip(x);
        } else {
            cout << (total < 2 ? total - 1 : best.top()) << "\n";
        }
    }
    return 0;
}
