// n 个人，每个人有花费 s 和战斗力 p，还有一个推荐人。要招一个人，必须先招这个人的推荐人
// 正好招 k 个，让：战斗力的和 ÷ 花费的和，最大
// 对应原库：class138/Code05_BestTeam.java、class138/Other5.java
// 测试链接：https://www.luogu.com.cn/problem/P4322
//
// 输入：第一行 k n（最大 2500）；接着 n 行，第 i 行是第 i 个人的 s p r。r 是推荐人，比 i 小，0 就是没有。s、p 最大 10000
// 输出：保留三位小数
// 样例输入：
// 1 2
// 1000 1 0
// 1 1000 1
// 样例输出：
// 0.001

#include <bits/stdc++.h>
using namespace std;

const int N = 2505;
int k, n, cnt;
int s[N], p[N];
vector<int> son[N];
int id[N], sz[N];  // 次序是 i 的是谁；这棵子树有几个人
double dp[N][N];   // dp[i][j]：只看次序 i 和后面的，招 j 个，得分的和最大是多少

int dfs(int u) {
    int i = ++cnt;
    id[i] = u;
    sz[i] = 1;
    for (int v : son[u]) sz[i] += dfs(v);
    return sz[i];
}

// 比值能不能到 x？每个人的得分是 p - x × s，正好招 k 个，得分的和最大，是不是负数。和第 53 章的选课一样
bool check(double x) {
    for (int i = cnt; i >= 2; i--) {
        double c = p[id[i]] - x * s[id[i]];
        for (int j = 1; j <= k; j++) dp[i][j] = max(dp[i + sz[i]][j], dp[i + 1][j - 1] + c);
    }
    return dp[2][k] >= 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> k >> n;
    for (int i = 1; i <= n; i++) {
        int f;
        cin >> s[i] >> p[i] >> f;
        son[f].push_back(i);
    }
    dfs(0);
    fill(dp[cnt + 1] + 1, dp[cnt + 1] + k + 1, -1e18);  // 后面没有人了，招不到
    double l = 0, r = 10000;                            // 战斗力最大 10000，花费最小 1
    for (int t = 1; t <= 40; t++) {
        double m = (l + r) / 2;
        if (check(m)) l = m;
        else r = m;
    }
    cout << fixed << setprecision(3) << l << "\n";
    return 0;
}
