// 一棵树，1 号是根，每个点的父亲，编号都比自己小。q 次操作：第 l 个到第 r 个点，父亲的编号都减少 x，最小减到 1；
// 或者问：u 和 v 的最近公共祖先是谁
// 对应原库：class173/Code08_FatherMinus1.java、class173/Code08_FatherMinus2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1491H
//
// 输入：第一行 n、q（最大都是 10^5）；第二行 n - 1 个数，2 号到 n 号点的父亲；后面 q 行，有两种：
//       1 l r x：第 l 个到第 r 个点，父亲的编号都减少 x（1 到 10^5），最小减到 1。l 不会是 1
//       2 u v：问 u 和 v 的最近公共祖先
// 输出：每问一行，最近公共祖先的编号
// 样例输入：
// 6 4
// 1 2 3 3 4
// 2 3 4
// 1 2 3 1
// 2 5 6
// 2 2 3
// 样例输出：
// 3
// 3
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, B = 320;

int n, q;
int fa[N];           // 编号从 0 开始，根是 0 号，它的父亲就写成它自己
int out[N];          // 从 i 开始，在自己这一块里一直往上走，走出这一块的时候，到的是谁
int tag[N / B + 1];  // 这一块的父亲，都还要再减几
int cnt[N / B + 1];  // 这一块被整块减了几次

// 先把欠的减掉，再从前往后算 out：父亲的编号更小，一定已经算好了
void build(int k) {
    int l = k * B, r = min(n, l + B);
    for (int i = l; i < r; i++) fa[i] = max(0, fa[i] - tag[k]);
    tag[k] = 0;
    for (int i = l; i < r; i++) out[i] = fa[i] < l ? fa[i] : out[fa[i]];
}

void sub(int l, int r, int x) {
    for (int i = l; i <= r;)
        if (i % B == 0 && i + B - 1 <= r) {
            int k = i / B;
            tag[k] = min(n, tag[k] + x);  // 减 n 就已经全都到根了，不用更多。这样也不会越加越大，放不下
            if (++cnt[k] <= B) build(k);  // 减够了 B 次，所有的父亲都在块的外面了，以后不用再算
            i += B;
        } else {
            fa[i] = max(0, fa[i] - x);
            i++;
        }
    build(l / B);
    build(r / B);
}

int up(int i) { return max(0, fa[i] - tag[i / B]); }     // 往上走一步
int jump(int i) { return max(0, out[i] - tag[i / B]); }  // 一下子走出这一块

int lca(int u, int v) {
    while (u / B != v / B || jump(u) != jump(v)) {
        if (u / B < v / B) swap(u, v);
        u = jump(u);  // 不在一块：后面的那个先出去。同一块，可是出去的地方不一样：这一块里碰不到，谁先出去都行
    }
    while (u != v) {  // 同一块，出去的地方也一样：一步一步走，大的那个先走
        if (u < v) swap(u, v);
        u = up(u);
    }
    return u;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    for (int i = 1; i < n; i++) cin >> fa[i], fa[i]--;
    for (int k = 0; k * B < n; k++) build(k);
    while (q--) {
        int op, x, y, z;
        cin >> op >> x >> y;
        x--, y--;
        if (op == 1) {
            cin >> z;
            sub(x, y, z);
        } else {
            cout << lca(x, y) + 1 << "\n";
        }
    }
    return 0;
}
