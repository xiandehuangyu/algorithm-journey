// 公司的上下级是一棵树。每个人来参加舞会，有一个快乐值，但是一个人和他的直接上司不能都来。快乐值的和最大是多少
// 对应原库：class078/Code05_Dancing.java
// 测试链接：https://www.luogu.com.cn/problem/P1352 （整个文件直接提交）
//
// 输入：第一行 n，接下来 n 行是每个人的快乐值（可能是负数），再接下来 n - 1 行，每行两个数 l k，表示 k 是 l 的上司
// 输出：最大的和
// 样例输入：
// 7
// 1
// 1
// 1
// 1
// 1
// 1
// 1
// 1 3
// 2 3
// 6 4
// 7 4
// 4 5
// 3 5
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

int happy[6005], yes[6005], no[6005];  // yes[u]：u 来，这棵子树最多有多少快乐。no[u]：u 不来
vector<int> son[6005];

void dfs(int u) {
    yes[u] = happy[u];
    for (int v : son[u]) {
        dfs(v);
        yes[u] += no[v];              // 上司来了，下属就不来
        no[u] += max(yes[v], no[v]);  // 上司不来，下属来不来都可以，选好的
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> happy[i];
    vector<bool> hasBoss(n + 1);
    for (int i = 1; i < n; i++) {
        int l, k;
        cin >> l >> k;
        son[k].push_back(l);
        hasBoss[l] = true;
    }
    int root = 1;
    while (hasBoss[root]) root++;  // 没有上司的，就是头
    dfs(root);
    cout << max(yes[root], no[root]) << "\n";
    return 0;
}
