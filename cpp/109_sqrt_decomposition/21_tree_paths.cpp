// 一棵树，n 个点。在上面选一些路，每条路正好有 k 个点，一个点最多只能在一条路上。最多能选几条？
// k 是 1、2……n 的时候，都要回答
// 对应原库：class175/Code07_GivenTree1.java、class175/Code07_GivenTree2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1039D
//
// 输入：第一行 n（2 到 10^5）；后面 n - 1 行，每行两个点，中间有一条边
// 输出：n 行，第 k 行是每条路正好 k 个点的时候，最多几条
// 样例输入：
// 6
// 1 2
// 2 3
// 2 4
// 1 5
// 5 6
// 样例输出：
// 6
// 2
// 2
// 1
// 1
// 0

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n;
vector<int> to[N];
int fa[N];  // 点都重新编了号，从根开始一层一层地编。父亲的编号，一定比孩子小
int f[N];   // f[u]：从 u 往下走，最长的一条有几个点。0 是 u 已经在一条路上，不能再用了
int ans[N];

// 每条路 k 个点（k 至少是 2），最多几条：从下往上，凑得出来就凑
int pick(int k) {
    int res = 0;
    fill(f, f + n, 1);
    for (int u = n - 1; u > 0; u--) {  // 编号从大到小，轮到 u 的时候，u 下面的都已经算完了
        int p = fa[u];
        if (!f[p]) continue;
        if (f[p] + f[u] >= k) {  // p 下面最长的一条，加上 u 这一条，够了
            res++;
            f[p] = 0;
        } else {
            f[p] = max(f[p], f[u] + 1);
        }
    }
    return res;
}

// ans[l] 和 ans[r] 已经算好了，把中间的都填上
void solve(int l, int r) {
    if (r - l < 2) return;
    if (ans[l] == ans[r]) {  // k 越大，条数只会越少。两头一样，中间的就全都一样，不用算了
        fill(ans + l + 1, ans + r, ans[l]);
        return;
    }
    int mid = (l + r) / 2;
    ans[mid] = pick(mid);
    solve(l, mid);
    solve(mid, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        to[x].push_back(y);
        to[y].push_back(x);
    }
    vector<int> q = {1}, up = {0};  // q[i]：新编号是 i 的，原来是几号。up[i]：它的父亲，原来是几号
    for (int i = 0; i < (int)q.size(); i++)
        for (int v : to[q[i]])
            if (v != up[i]) {
                fa[q.size()] = i;
                q.push_back(v);
                up.push_back(q[i]);
            }
    ans[1] = n;
    ans[n] = pick(n);
    solve(1, n);
    for (int k = 1; k <= n; k++) cout << ans[k] << "\n";
    return 0;
}
