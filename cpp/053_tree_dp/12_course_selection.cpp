// n 门课，有的课要先学了另一门才能选。正好选 m 门，学分最多是多少（树上的背包，一个一个孩子合并）
// 对应原库：class079/Code05_CourseSelection1.java
// 测试链接：https://www.luogu.com.cn/problem/P2014 （整个文件直接提交）
//
// 输入：第一行 n m（几门课、选几门），接下来 n 行，每行两个数：要先学哪一门（0 表示没有）、学分
// 输出：最多几个学分
// 样例输入：
// 7 4
// 2 2
// 0 1
// 0 4
// 2 1
// 7 1
// 7 6
// 2 2
// 样例输出：
// 13

#include <bits/stdc++.h>
using namespace std;

int n, m;
int credit[305], sz[305];
int dp[305][305];  // dp[u][j]：在 u 的子树里选 j 门（u 一定要选），最多几个学分
vector<int> son[305];

void dfs(int u) {
    sz[u] = 1;
    dp[u][1] = credit[u];
    for (int v : son[u]) {
        dfs(v);
        // 每个孩子是一组：给它 1 门、2 门……只能选一种，就是分组背包，所以 j 从大到小
        for (int j = min(m, sz[u] + sz[v]); j >= 2; j--)
            // 给 v 这边 k 门，前面的还有 j - k 门，不能超过前面一共有的 sz[u] 门
            for (int k = max(1, j - sz[u]); k <= min(sz[v], j - 1); k++)
                dp[u][j] = max(dp[u][j], dp[u][j - k] + dp[v][k]);
        sz[u] += sz[v];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        int pre;
        cin >> pre >> credit[i];
        son[pre].push_back(i);  // 没有先修课的，都接在 0 下面，就变成了一棵树
    }
    m++;  // 0 也占一门，学分是 0
    dfs(0);
    cout << dp[0][m] << "\n";
    return 0;
}
