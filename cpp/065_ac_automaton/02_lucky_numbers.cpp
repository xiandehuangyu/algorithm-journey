// 给一些数字串。1 到 n 里，有几个数，里面一个数字串都没有出现
// 对应原库：class102/Code02_Counting.java
// 测试链接：https://www.luogu.com.cn/problem/P3311
//
// 输入：第一行 n（最多 1201 位）；第二行 m；接下来 m 行，每行一个数字串，最前面可能有 0
//       数字串加起来不超过 1500 个字符
// 输出：有几个，对 1000000007 取余
// 样例输入：
// 20
// 3
// 2
// 3
// 14
// 样例输出：
// 14

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
const int N = 1505;
string num;
int tr[N][10], fail[N], cnt;  // AC 自动机，根是 0 号
bool bad[N];                  // 走到这个节点，是不是已经出现了某个数字串
int dp[1205][N];              // dp[i][u]：第 i 位开始随便填，现在在 u，有几种。-1 是没算过

void insert(const string& s) {
    int u = 0;
    for (char ch : s) {
        int c = ch - '0';
        if (!tr[u][c]) tr[u][c] = ++cnt;
        u = tr[u][c];
    }
    bad[u] = true;
}

void build() {
    queue<int> q;
    for (int c = 0; c < 10; c++)
        if (tr[0][c]) q.push(tr[0][c]);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        // fail[u] 是 u 的结尾。它里面有，u 里面就有。它比 u 浅，已经算好了，看一次就够
        if (bad[fail[u]]) bad[u] = true;
        for (int c = 0; c < 10; c++) {
            int go = tr[fail[u]][c];
            if (tr[u][c]) {
                fail[tr[u][c]] = go;
                q.push(tr[u][c]);
            } else {
                tr[u][c] = go;
            }
        }
    }
}

// 从第 i 位开始往后填，现在在 AC 自动机的 u 号节点
// limit：前面是不是都和 num 一样。lead：前面是不是全都空着，还没有开始
int f(int i, int u, bool limit, bool lead) {
    if (bad[u]) return 0;
    if (i == (int)num.size()) return !lead;  // 一个都没有填，不是数
    if (!limit && !lead && dp[i][u] != -1) return dp[i][u];
    int up = limit ? num[i] - '0' : 9;
    long long ans = 0;
    // 这一位也空着，就留在根上。不能当成填了 0，不然会错误地对上 0233 这种 0 开头的
    if (lead) ans += f(i + 1, 0, false, true);
    for (int d = lead ? 1 : 0; d <= up; d++)  // 第一个数字不能是 0
        ans += f(i + 1, tr[u][d], limit && d == up, false);
    ans %= MOD;
    if (!limit && !lead) dp[i][u] = ans;
    return ans;
}

int main() {
    int m;
    string s;
    cin >> num >> m;
    while (m--) {
        cin >> s;
        insert(s);
    }
    build();
    memset(dp, -1, sizeof(dp));
    cout << f(0, 0, true, true) << "\n";
    return 0;
}
