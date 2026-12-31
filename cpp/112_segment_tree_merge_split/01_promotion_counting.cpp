// 公司里有 n 个人，组成一棵树，1 号是老板。每个人有一个能力值，都不一样。
// 对每个人求：下属里（下属的下属也算），有几个人的能力值比自己大？
// 对应原库：class181/Code01_PromotionCounting1.java、class181/Code01_PromotionCounting2.java
// 测试链接：https://www.luogu.com.cn/problem/P3605
//
// 输入：第一行 n（最大 10 万）；后面 n 行，每行一个能力值（1 到 10^9）；
//       再 n - 1 行，依次是第 2 个人到第 n 个人的上司
// 输出：n 行
// 样例输入：
// 5
// 804289384
// 846930887
// 681692778
// 714636916
// 957747794
// 1
// 1
// 2
// 3
// 样例输出：
// 2
// 0
// 1
// 0
// 0

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, T = N * 18;  // 一个人一条线，从头走到叶子。10 万个数值，一条线最多 18 格

int n, val[N], fa[N], ans[N];
vector<int> g[N];
int root[N];                    // root[u]：u 和所有下属的能力值，放在哪棵线段树里
int ls[T], rs[T], cnt[T], tot;  // cnt[i]：这一格管着一段数值，里面有几个人。0 号表示空的

// 新建一棵树，里面只有一个数 x。从头到叶子，就是一条线
int build(int l, int r, int x) {
    int i = ++tot;
    cnt[i] = 1;
    if (l == r) return i;
    int mid = (l + r) / 2;
    if (x <= mid) ls[i] = build(l, mid, x);
    else rs[i] = build(mid + 1, r, x);
    return i;
}

// 把 q 这棵树合到 p 里，返回合好的。p、q 管的是同一段数值
int merge(int p, int q) {
    if (!p || !q) return p + q;  // 有一边是空的：直接用另一边，它下面的都不用看
    cnt[p] += cnt[q];            // 两边都有：合成一格，用 p，q 这一格不要了
    ls[p] = merge(ls[p], ls[q]);
    rs[p] = merge(rs[p], rs[q]);
    return p;
}

// 第 i 棵树里，比 x 大的有几个
int bigger(int i, int l, int r, int x) {
    if (!i || l == r) return 0;  // 走到叶子，就是 x 自己，不算
    int mid = (l + r) / 2;
    if (x > mid) return bigger(rs[i], mid + 1, r, x);
    return cnt[rs[i]] + bigger(ls[i], l, mid, x);  // 右边一半，全都比 x 大
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> val[i];
    for (int i = 2; i <= n; i++) cin >> fa[i], g[fa[i]].push_back(i);
    vector<int> b(val + 1, val + n + 1);  // 离散化：能力值换成第几小
    sort(b.begin(), b.end());
    for (int i = 1; i <= n; i++) {
        val[i] = lower_bound(b.begin(), b.end(), val[i]) - b.begin() + 1;
        root[i] = build(1, n, val[i]);
    }
    vector<int> order = {1};  // 一层一层地走。不用递归：可能是一个人管一个人，一条很长的链
    for (int i = 0; i < (int)order.size(); i++)
        for (int v : g[order[i]]) order.push_back(v);
    for (int i = n - 1; i >= 0; i--) {  // 倒着，就是从下往上：走到 u 的时候，下属都合进来了
        int u = order[i];
        ans[u] = bigger(root[u], 1, n, val[u]);     // 要先问。合给上司以后，这棵树就不是 u 的了
        root[fa[u]] = merge(root[fa[u]], root[u]);  // 1 号的上司是 0，合到 root[0]，没有影响
    }
    for (int i = 1; i <= n; i++) cout << ans[i] << "\n";
    return 0;
}
