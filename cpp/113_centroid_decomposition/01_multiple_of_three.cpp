// 一棵有 n 个点的树，每条边上有一个数。两个人各随便选一个点，可以选到同一个。
// 两个点之间的路上，所有的数加起来，是 3 的倍数的可能性有多大？
// 对应原库：class183/Code01_Ratio1.java、class183/Code01_Ratio2.java
// 测试链接：https://www.luogu.com.cn/problem/P2634
//
// 输入：第一行 n（最大 2 万）；后面 n - 1 行，每行 x y w：x 和 y 之间有一条边，上面的数是 w（1 到 2 万）
// 输出：最简的分数，写成 a/b
// 样例输入：
// 5
// 1 2 1
// 1 3 2
// 1 4 1
// 2 5 3
// 样例输出：
// 13/25

#include <bits/stdc++.h>
using namespace std;

const int N = 20005;

int n, ans;                   // ans：距离是 3 的倍数的，有几对不同的点
int siz[N], fa[N], dis[N];    // 子树有几个点，从哪里走来的，走了多远
int q[N];                     // walk 走到的点，从上往下
bool del[N];                  // 当过重心的点，算完就拿掉
vector<pair<int, int>> g[N];  // 连着谁，边上的数

// 从 s 走下去，不走回 p，也不走拿掉了的点。s 一开始就算走了 d 远。返回走到了几个点
int walk(int s, int p, int d) {
    int len = 0;
    q[len++] = s, fa[s] = p, dis[s] = d;
    for (int i = 0; i < len; i++) {  // 一层一层地走，不用递归：可能是一条很长的链
        int u = q[i];
        siz[u] = 1;
        for (auto [v, w] : g[u]) {
            if (v == fa[u] || del[v]) continue;
            fa[v] = u, dis[v] = dis[u] + w;
            q[len++] = v;
        }
    }
    return len;
}

// s 在哪一棵小树里，就找出那一棵的重心
int centroid(int s) {
    int len = walk(s, 0, 0);
    for (int i = len - 1;; i--) {  // 倒着，就是从下往上
        int u = q[i];
        if (siz[u] * 2 >= len) return u;  // 第一个够一半的：下面的每一块都不到一半，上面的也不超过一半
        siz[fa[u]] += siz[u];
    }
}

// 算出 s 在的那一棵小树里，所有的点对
void solve(int s) {
    int c = centroid(s);
    del[c] = true;
    int cnt[3] = {1, 0, 0};  // 前面走过的点，到 c 的距离除以 3，余 0、1、2 的各有几个。c 自己是 0
    for (auto [v, w] : g[c]) {
        if (del[v]) continue;
        int len = walk(v, c, w), now[3] = {0, 0, 0};
        for (int i = 0; i < len; i++) now[dis[q[i]] % 3]++;
        // 先问：这一边的点，和前面的点配成一对。余数要么都是 0，要么一个 1、一个 2
        ans += now[0] * cnt[0] + now[1] * cnt[2] + now[2] * cnt[1];
        // 再放。要是先放，同一边的两个点也会配在一起，可是它们的路不经过 c
        for (int r = 0; r < 3; r++) cnt[r] += now[r];
    }
    for (auto [v, w] : g[c])  // 不经过 c 的路，都在这几棵小树里面
        if (!del[v]) solve(v);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y, w;
        cin >> x >> y >> w;
        g[x].push_back({y, w});
        g[y].push_back({x, w});
    }
    solve(1);
    int a = ans * 2 + n, b = n * n;  // (x, y) 和 (y, x) 算两种；自己和自己是 0，也是 3 的倍数
    int k = __gcd(a, b);
    cout << a / k << "/" << b / k << "\n";
    return 0;
}
