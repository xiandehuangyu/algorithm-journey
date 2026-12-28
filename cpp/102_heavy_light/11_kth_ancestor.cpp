// 一棵有根的树，有 n 个点。问 q 次：从 x 往上走 k 步，是谁。q 很大，每次问只能看几个地方。
// 每次问什么，要用上一次的答案算出来，所以不能先全部读进来，一起做
// 对应原库：class162/Code04_TreeKthAncestor1.java、class162/Code04_TreeKthAncestor2.java
// 测试链接：https://www.luogu.com.cn/problem/P5903
//
// 输入：第一行 n（最大 50 万）、q（最大 500 万）、s；第二行 n 个数，是每个点的父亲，0 表示这个点是根。
//       第 i 次问的 x 和 k，按题目给的 get 函数算出来
// 输出：一行，把每个 i × 第 i 次的答案，全部异或在一起
// 样例输入：
// 6 3 7
// 5 5 2 2 0 3
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

typedef unsigned int ui;
const int N = 500005, H = 19;
int n, q, root;
ui s;
vector<int> g[N];
int to[N][H], dep[N];  // to[u][p]：从 u 往上走 2 的 p 次方步，是谁
int len[N], son[N];    // len[u]：从 u 往下，最多能排几个点；son[u]：长儿子，len 最大的那个孩子
// 一条长链有 len 个点，上面再接 len - 1 个祖先，从上到下排成一架梯子。pos[u]：u 在第几格
int ladder[N * 2], pos[N];

ui get(ui x) {  // 题目给的
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return s = x;
}

void prepare() {
    vector<int> order = {root};
    dep[root] = 1;
    for (int i = 0; i < (int)order.size(); i++) {
        int u = order[i];
        for (int p = 1; p < H; p++) to[u][p] = to[to[u][p - 1]][p - 1];
        for (int v : g[u]) to[v][0] = u, dep[v] = dep[u] + 1, order.push_back(v);
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], f = to[u][0];
        len[u] = len[son[u]] + 1;  // 比长儿子多一个
        if (len[u] > len[son[f]]) son[f] = u;
    }
    int tot = 0;
    for (int u : order) {
        if (u != root && u == son[to[u][0]]) continue;  // 不是链头
        // 这条长链有 len[u] 个点。链头放在第 mid 格，往左放祖先，往右放链上的点
        int mid = tot + len[u];
        for (int i = 0, a = u, b = u; i < len[u]; i++, a = to[a][0], b = son[b]) {
            ladder[mid - i] = a;
            ladder[mid + i] = b, pos[b] = mid + i;
        }
        tot += len[u] * 2;  // 所有的长链加起来是 n 个点，所以梯子一共 2n 格
    }
}

int query(int x, int k) {
    if (k == 0) return x;
    int h = 31 - __builtin_clz(k);           // 最大的 h，让 2 的 h 次方不超过 k
    int y = to[x][h];                        // 先走一大步，比 k 的一半还多
    return ladder[pos[y] - (k - (1 << h))];  // 剩下的，在 y 的梯子上往回数
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q >> s;
    for (int i = 1; i <= n; i++) {
        int f;
        cin >> f;
        if (f == 0) root = i;
        else g[f].push_back(i);
    }
    prepare();
    long long all = 0;
    int last = 0;
    for (int i = 1; i <= q; i++) {
        int x = (get(s) ^ last) % n + 1;
        int k = (get(s) ^ last) % dep[x];
        last = query(x, k);
        all ^= (long long)i * last;  // 500 万乘 50 万，int 放不下
    }
    cout << all << "\n";
    return 0;
}
