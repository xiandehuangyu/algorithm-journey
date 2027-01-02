// n 门课，有的课要先学了另一门才能选。正好选 m 门，学分最多是多少（按走到的次序做背包）
// 对应原库：class079/Code05_CourseSelection2.java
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

int n, m, cnt;
int credit[305];
vector<int> son[305];
int val[310], sz[310];  // 下标是走到的次序
int dp[310][305];       // dp[i][j]：只看次序 i 和它后面的，选 j 门，最多几个学分

int dfs(int u) {
    int i = ++cnt;
    val[i] = credit[u];
    sz[i] = 1;
    for (int v : son[u]) sz[i] += dfs(v);
    return sz[i];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        int pre;
        cin >> pre >> credit[i];
        son[pre].push_back(i);
    }
    dfs(0);
    for (int i = cnt; i >= 2; i--)  // 次序 1 是 0 号，不是真的课，不用选
        for (int j = 1; j <= m; j++)
            // 不选 i：它下面的都不能选了，跳过整棵子树。选 i：下一个就是 i + 1
            dp[i][j] = max(dp[i + sz[i]][j], dp[i + 1][j - 1] + val[i]);
    cout << dp[2][m] << "\n";
    return 0;
}
