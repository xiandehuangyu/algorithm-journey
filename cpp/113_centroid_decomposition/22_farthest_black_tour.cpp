// 和上一题一样：一棵有 n 个点的树，走一条边算 1 步。每个点是黑的或者白的，一开始全是黑的。m 次操作：
// C x：把 x 的颜色翻一下，黑的变白，白的变黑。
// G：最远的两个黑点，隔几步？只有一个黑点就是 0，一个也没有就是 -1。
// 这里不切树：把整棵树走一圈，排成一排，再用线段树。
// 对应原库：class185/Code07_HideSeek3.java、class185/Code07_HideSeek4.java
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

const int N = 100005, INF = 1e9;

// 隔几步 = dep[u] + dep[v] - 2 * 路上最浅的 dep。走一圈，从 u 走到 v，最浅的一次，就是路上最浅的。
// 要的是最大的，那就在中间随便挑一格来减：挑到最浅的，正好是对的；挑到别的，减多了，只会更小
struct Node {
    int one;    // 挑一个黑点，dep 最大
    int low;    // 随便挑一格，-2 * dep 最大
    int left;   // 先挑一个黑点，再挑一格，加起来最大
    int right;  // 先挑一格，再挑一个黑点，加起来最大
    int best;   // 三个都挑：黑点，一格，黑点
};

int n, m, len;
int fa[N], dep[N], nxt[N];  // nxt[u]：下一次要去 u 的第几个邻居
int pos[N];                 // u 第一次出现在第几格
int who[N * 2];             // 走一圈，第 i 格走到了谁
bool black[N];
vector<int> g[N];
Node t[N * 8];

Node join(const Node& a, const Node& b) {  // a 在左边，b 在右边
    return {max(a.one, b.one), max(a.low, b.low), max({a.left, b.left, a.one + b.low}),
            max({a.right, b.right, a.low + b.one}),
            max({a.best, b.best, a.one + b.right, a.left + b.one})};
}

Node make(int i) {  // 只有第 i 格
    int u = who[i], d = dep[u];
    if (black[u] && pos[u] == i) return {d, -2 * d, -d, -d, 0};
    return {-INF, -2 * d, -INF, -INF, -INF};
}

void build(int i, int l, int r) {
    if (l == r) {
        t[i] = make(l);
        return;
    }
    int mid = (l + r) >> 1;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    t[i] = join(t[i << 1], t[i << 1 | 1]);
}

void change(int i, int l, int r, int x) {
    if (l == r) {
        t[i] = make(l);
        return;
    }
    int mid = (l + r) >> 1;
    if (x <= mid) change(i << 1, l, mid, x);
    else change(i << 1 | 1, mid + 1, r, x);
    t[i] = join(t[i << 1], t[i << 1 | 1]);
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
    for (int u = 1; u;) {  // 走一圈，每走一步就写一格。不用递归：可能是一条很长的链
        who[++len] = u;
        if (!pos[u]) pos[u] = len;
        int& i = nxt[u];
        if (i < (int)g[u].size() && g[u][i] == fa[u]) i++;  // 上面的，最后才回去
        if (i < (int)g[u].size()) {
            int v = g[u][i++];
            fa[v] = u, dep[v] = dep[u] + 1, u = v;
        } else {
            u = fa[u];  // 下面都去过了，回到上面
        }
    }
    fill(black + 1, black + n + 1, true);
    build(1, 1, len);
    cin >> m;
    while (m--) {
        char op;
        cin >> op;
        if (op == 'C') {
            int x;
            cin >> x;
            black[x] = !black[x];
            change(1, 1, len, pos[x]);
        } else {
            cout << max(t[1].best, -1) << "\n";  // 只有一个黑点，两次都挑它，就是 0；一个也没有，就是 -INF
        }
    }
    return 0;
}
