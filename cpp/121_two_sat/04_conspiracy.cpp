// n 个人分成两队，两队都不能空。一队是支援队，里面的人两两都要认识；一队是密谋队，里面的人两两都不认识。
// 一共有几种分法
// 对应原库：class196/Code05_Conspiracy1.java、class196/Code05_Conspiracy2.java
// 测试链接：https://www.luogu.com.cn/problem/P3513、https://loj.ac/p/2155
//
// 输入：第一行 n（2～5000）；后面 n 行，第 i 行先是 k，再是 k 个编号：第 i 个人认识谁
// 输出：有几种分法
// 样例输入：
// 4
// 2 2 3
// 2 1 3
// 3 1 2 4
// 1 3
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 5005;

int n;
bool know[N][N];
vector<int> g[N * 2];  // 第 i 个人去密谋队，是点 2i；去支援队，是点 2i + 1
int cur[N * 2], dfn[N * 2], low[N * 2], tim, sta[N * 2], top, belong[N * 2], cnt;
int bad[N];  // 让第 i 个人换到另一队，那一队里有几个人不答应

// 和第 117 章一样，求强连通分量，自己开一个栈。走得到的先分好，belong 小
void tarjan(int s) {
    vector<int> path = {s};
    while (!path.empty()) {
        int u = path.back();
        if (!dfn[u]) {
            dfn[u] = low[u] = ++tim;
            sta[++top] = u;
        }
        if (cur[u] < (int)g[u].size()) {
            int v = g[u][cur[u]++];
            if (!dfn[v]) path.push_back(v);
            else if (!belong[v]) low[u] = min(low[u], dfn[v]);
            continue;
        }
        if (dfn[u] == low[u]) {
            cnt++;
            int v;
            do {
                v = sta[top--];
                belong[v] = cnt;
            } while (v != u);
        }
        path.pop_back();
        if (!path.empty()) low[path.back()] = min(low[path.back()], low[u]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        int k, x;
        cin >> k;
        while (k--) {
            cin >> x;
            know[i][x] = true;
        }
    }
    // 每两个人 i 和 j，这里都会看两次：i j 一次，j i 一次。所以每次只加一条边，两条边就都有了
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) {
            if (i == j) continue;
            if (know[i][j]) g[2 * i].push_back(2 * j + 1);  // 认识，就不能都去密谋队
            else g[2 * i + 1].push_back(2 * j);             // 不认识，就不能都去支援队
        }
    for (int u = 2; u <= 2 * n + 1; u++)
        if (!dfn[u]) tarjan(u);
    vector<int> A, B;  // 先随便找到一种分法：A 是支援队，B 是密谋队
    for (int i = 1; i <= n; i++) {
        if (belong[2 * i] == belong[2 * i + 1]) {
            cout << 0 << "\n";
            return 0;
        }
        if (belong[2 * i + 1] < belong[2 * i]) A.push_back(i);
        else B.push_back(i);
    }
    for (int a : A)
        for (int b : B) {
            if (know[a][b]) bad[a]++;  // a 去密谋队，b 不答应
            else bad[b]++;             // b 去支援队，a 不答应
        }
    // 别的分法，每一队最多只有一个人换过去：同一队的两个人，不能都去另一队
    int ans = !A.empty() && !B.empty();  // 谁都不换
    for (int a : A)
        if (!bad[a] && A.size() > 1) ans++;  // 支援队只换一个人过去。只有一个人的话，换走就空了
    for (int b : B)
        if (!bad[b] && B.size() > 1) ans++;
    for (int a : A)
        for (int b : B)  // 两个人对换：除了对方，没有别人不答应
            if (bad[a] == know[a][b] && bad[b] == !know[a][b]) ans++;
    cout << ans << "\n";
    return 0;
}
