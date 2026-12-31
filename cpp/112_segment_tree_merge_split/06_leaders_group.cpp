// 公司里有 n 个人，组成一棵树，1 号在最上面。每个人有一个级别 w。
// 从里面选一些人，要求：选中的两个人，如果一个在另一个的下面，下面那个的级别不能比上面的小。最多选几个人？
// 对应原库：class182/Code01_LeadersGroup1.java、class182/Code01_LeadersGroup2.java
// 测试链接：https://www.luogu.com.cn/problem/P4577
//
// 输入：第一行 n（最大 20 万）；第二行 n 个数，是每个人的级别（1 到 10^9）；
//       后面 n - 1 行，依次是第 2 个人到第 n 个人的上司
// 输出：一个数
// 样例输入：
// 6
// 2 5 1 3 5 4
// 1
// 1
// 2
// 2
// 4
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

const int N = 200005, T = N * 19;  // 一个人一条线，最多 19 格

int n, w[N], fa[N];
vector<int> g[N];
int got[N];  // got[u]：选了 u 的话，下面最多还能选几个
// u 的线段树，下标是级别 x，里面放：u 的子树里选人，选中的最低级别正好是 x，最多选几个
int root[N];
int ls[T], rs[T], best[T], tag[T], tot;  // best[i]：这一格里最大的；tag[i]：下面每个数都还要加几

void plusAll(int i, int v) {
    if (i) best[i] += v, tag[i] += v;  // 0 号是空的，不能改，不然所有空的地方都有数了
}

void push(int i) {
    plusAll(ls[i], tag[i]), plusAll(rs[i], tag[i]);
    tag[i] = 0;
}

// 下标 x 上，放一个 v。原来有的，留大的
void put(int &i, int l, int r, int x, int v) {
    if (!i) i = ++tot;
    if (l == r) {
        best[i] = max(best[i], v);
        return;
    }
    push(i);
    int mid = (l + r) / 2;
    if (x <= mid) put(ls[i], l, mid, x, v);
    else put(rs[i], mid + 1, r, x, v);
    best[i] = max(best[ls[i]], best[rs[i]]);
}

// 最低级别不小于 x 的，最多选几个
int ask(int i, int l, int r, int x) {
    if (!i || x <= l) return best[i];
    push(i);
    int mid = (l + r) / 2;
    if (x > mid) return ask(rs[i], mid + 1, r, x);
    return max(best[rs[i]], ask(ls[i], l, mid, x));
}

// p 和 q 里各选一种，人数加起来，最低级别是两个里面小的那个
// addp：q 里面，下标比 r 还大的，最多是几，要加给 p 里的每个数。addq 反过来
int merge(int p, int q, int l, int r, int addp, int addq) {
    if (!p || !q) {
        plusAll(p, addp), plusAll(q, addq);  // 只有一边有：整段加上同一个数，不用往下走
        return p + q;
    }
    if (l == r) {  // p 正好是这一级，q 不比它低；或者 q 正好是这一级，p 比它高
        best[p] = max(best[p] + max(addp, best[q]), best[q] + addq);
        return p;
    }
    push(p), push(q);
    int mid = (l + r) / 2, a = best[rs[p]], b = best[rs[q]];
    ls[p] = merge(ls[p], ls[q], l, mid, max(addp, b), max(addq, a));  // 对左边一半来说，右边一半都比自己高
    rs[p] = merge(rs[p], rs[q], mid + 1, r, addp, addq);
    best[p] = max(best[ls[p]], best[rs[p]]);
    return p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> w[i];
    for (int i = 2; i <= n; i++) cin >> fa[i], g[fa[i]].push_back(i);
    vector<int> b(w + 1, w + n + 1);  // 离散化
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    int s = b.size();
    for (int i = 1; i <= n; i++) w[i] = lower_bound(b.begin(), b.end(), w[i]) - b.begin() + 1;
    vector<int> order = {1};
    for (int i = 0; i < (int)order.size(); i++)
        for (int v : g[order[i]]) order.push_back(v);
    for (int i = n - 1; i >= 0; i--) {
        int u = order[i], f = fa[u];
        put(root[u], 1, s, w[u], got[u] + 1);  // 不选 u 的，孩子合并的时候都有了。这里加上选 u 的
        if (u == 1) break;
        got[f] += ask(root[u], 1, s, w[f]);  // 选了上司，这棵子树里选的人，级别都不能比上司低。要在合并以前问
        root[f] = merge(root[f], root[u], 1, s, 0, 0);
    }
    cout << best[root[1]] << "\n";
    return 0;
}
