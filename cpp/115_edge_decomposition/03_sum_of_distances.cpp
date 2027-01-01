// 一棵有 n 个点的树，每条边有长度。还有一排数 a，是 1 到 n 打乱了的。q 次操作：
// 1 l r x：a 的第 l 个到第 r 个，这些点到 x，一共多远？
// 2 x：把 a 的第 x 个和第 x + 1 个，换一下位置。
// 对应原库：class187/Code03_PersistentEdgeDecompositionTree1.java、class187/Code03_PersistentEdgeDecompositionTree2.java
// 测试链接：https://www.luogu.com.cn/problem/CF757G
//
// 输入：第一行 n q（最大都是 20 万）；第二行 n 个数，是 a；后面 n - 1 行，每行 x y w：一条边，长 w（最大 100 万）；
//       再 q 个操作，每个两行。第一行是 1 或者 2，第二行是后面的数。
//       后面的数，都要先异或上一次的答案除以 2^30 的余数，才是真的（还没问过，就异或 0）
// 输出：每次问一行
// 样例输入：
// 5 5
// 4 5 1 3 2
// 4 2 4
// 1 3 9
// 4 1 4
// 4 5 2
// 1
// 1 5 4
// 1
// 22 20 20
// 2
// 38
// 2
// 39
// 1
// 36 38 38
// 样例输出：
// 23
// 37
// 28

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 200005, M = 15000000;

struct Node {   // 边分树上的一格，管着切出来的一块
    int ch[2];  // 剪断一条边以后的两半
    int num;    // 这一块里，放进来了几个点
    ll sum;     // 它们到上面剪断的那条边，一共多远
};

int n, m, Q;
vector<pair<int, int>> g[N];
int e[N * 2][3];
int to[N * 4], w[N * 4], cnt = 2;
bool cut[N * 2];
int q[N * 2], fa[N * 2], from[N * 2], siz[N * 2];
ll dis[N * 2];
Node t[M];
int tot;
int one[N];         // one[x]：只放了 x 一个点的树，就是一条往下的路
int now[N];         // 切的时候用：x 的那条路，写到哪一格了
int a[N], root[N];  // root[i]：放了 a 的前 i 个点的树

void link(int x, int y, int c) {
    *find(e[x], e[x] + 3, 0) = cnt, to[cnt] = y, w[cnt++] = c;
    *find(e[y], e[y] + 3, 0) = cnt, to[cnt] = x, w[cnt++] = c;
}

void rebuild() {
    int len = 0;
    q[len++] = 1, m = n;
    for (int i = 0; i < len; i++) {
        int u = q[i], last = u, k = 0, kids = g[u].size() - (u != 1);
        for (auto [v, c] : g[u]) {
            if (v == fa[u]) continue;
            fa[v] = u, q[len++] = v;
            if (k > 0 && k < kids - 1) {
                link(last, ++m, 0);
                last = m;
            }
            link(last, v, c), k++;
        }
    }
}

int walk(int s, int d) {
    int len = 0;
    q[len++] = s, fa[s] = 0, dis[s] = d;
    for (int i = 0; i < len; i++) {
        int u = q[i];
        siz[u] = 1;
        for (int j : e[u]) {
            int v = to[j];
            if (cut[j >> 1] || v == fa[u]) continue;
            fa[v] = u, from[v] = j, dis[v] = dis[u] + w[j];
            q[len++] = v;
        }
    }
    return len;
}

int pick(int s) {
    int len = walk(s, 0), best = 0, big = len;
    for (int i = len - 1; i > 0; i--) {
        int u = q[i], x = max(siz[u], len - siz[u]);
        if (x < big) big = x, best = from[u];
        siz[fa[u]] += siz[u];
    }
    return best;
}

void solve(int s) {
    int i = pick(s);
    if (!i) return;
    cut[i >> 1] = true;
    for (int k = 0; k < 2; k++) {
        int len = walk(to[i ^ k], k ? w[i] : 0);
        for (int j = 0; j < len; j++) {
            int u = q[j];
            if (u > n) continue;
            t[++tot] = {{0, 0}, 1, dis[u]};  // u 在第 k 边，路往下多写一格
            t[now[u]].ch[k] = tot;
            now[u] = tot;
        }
    }
    solve(to[i]), solve(to[i ^ 1]);
}

// 把只有一个点的树 x，放进树 p 里。p 不能改，还有别的地方要用，所以走过的格子都新建
int add(int p, int x) {
    if (!p || !x) return p + x;  // p 里这一块还是空的，直接把 x 剩下的路接过来
    int i = ++tot;
    t[i].num = t[p].num + 1, t[i].sum = t[p].sum + t[x].sum;
    for (int k = 0; k < 2; k++) t[i].ch[k] = add(t[p].ch[k], t[x].ch[k]);
    return i;
}

// 树 r 里有、树 l 里没有的点，到 x 一共多远
ll ask(int l, int r, int x) {
    ll res = 0;
    for (x = one[x]; t[x].ch[0] || t[x].ch[1];) {
        int k = t[x].ch[1] > 0;  // 剪断以后，x 在第 k 边
        x = t[x].ch[k];
        int i = t[l].ch[!k], j = t[r].ch[!k];  // 另一边的点，都要走过剪断的这条边，才能到 x
        res += t[j].sum - t[i].sum + (t[j].num - t[i].num) * t[x].sum;
        l = t[l].ch[k], r = t[r].ch[k];
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> Q;
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        int x, y, c;
        cin >> x >> y >> c;
        g[x].push_back({y, c});
        g[y].push_back({x, c});
    }
    cut[0] = true;
    rebuild();
    for (int i = 1; i <= n; i++) {
        t[++tot] = {{0, 0}, 1, 0};  // 最上面的一格，管着整棵树
        one[i] = now[i] = tot;
    }
    solve(1);
    for (int i = 1; i <= n; i++) root[i] = add(root[i - 1], one[a[i]]);
    int last = 0;
    while (Q--) {
        int op;
        cin >> op;
        if (op == 1) {
            int l, r, x;
            cin >> l >> r >> x;
            l ^= last, r ^= last, x ^= last;
            ll res = ask(root[l - 1], root[r], x);
            cout << res << "\n";
            last = res % (1 << 30);
        } else {
            int x;
            cin >> x;
            x ^= last;
            swap(a[x], a[x + 1]);
            root[x] = add(root[x - 1], one[a[x]]);  // 只有"前 x 个"变了，别的都没有变
        }
    }
    return 0;
}
