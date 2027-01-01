// 一些挖煤的地方，用隧道连着，随便两个都能互相走到。要挑几个地方，设出口。不管哪一个地方塌了（出口也会塌），
// 别的地方的人，都要能走到一个出口。最少设几个，有几种设法
// 对应原库：class193/Code07_MiningFarm1.java、class193/Code07_MiningFarm2.java
// 测试链接：https://www.luogu.com.cn/problem/P3225
//
// 输入：好几组。每组第一行 m（最大 500），有几条隧道；后面 m 行，每行 s t，是一条隧道的两头。读到 0 就结束
//       编号最大 1000，出现过的最大编号是几，就有几个地方
// 输出：每组一行，Case i: 最少设几个 有几种设法（答案小于 2 的 64 次方）
// 样例输入：
// 9
// 1 3
// 4 1
// 3 5
// 1 2
// 2 6
// 1 5
// 6 3
// 1 6
// 3 2
// 6
// 1 2
// 1 3
// 2 4
// 2 5
// 3 6
// 3 7
// 0
// 样例输出：
// Case 1: 2 4
// Case 2: 4 1

#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;  // 答案可能比 2 的 63 次方大，long long 放不下
const int N = 1005;

int n, m;
vector<int> g[N];
int dfn[N], low[N], tim, sta[N], top;
vector<vector<int>> blocks;
int in[N];  // 这个点在几块里。在两块以上的，就是割点

void tarjan(int u) {  // 点不多，用递归
    dfn[u] = low[u] = ++tim;
    sta[++top] = u;
    for (int v : g[u]) {
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) {
                blocks.push_back({u});
                int x;
                do {
                    x = sta[top--];
                    blocks.back().push_back(x);
                } while (x != v);
            }
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for (int t = 1; cin >> m && m; t++) {
        for (int u = 1; u < N; u++) {
            g[u].clear();
            dfn[u] = in[u] = 0;
        }
        n = tim = top = 0;
        blocks.clear();
        for (int i = 1; i <= m; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
            n = max({n, u, v});
        }
        tarjan(1);

        for (auto& block : blocks)
            for (int x : block) in[x]++;
        ull cnt = 0, ways = 1;
        for (auto& block : blocks) {
            int cuts = 0;
            for (int x : block) cuts += in[x] >= 2;
            if (cuts == 1) {  // 割点塌了，这一块就和外面断开了，所以里面要有一个出口，不能设在割点上
                cnt++;
                ways *= block.size() - 1;
            }
        }
        if (blocks.size() == 1) {  // 没有割点。设一个不够，它自己可能塌；设两个，随便哪两个都行
            cnt = 2;
            ways = (ull)n * (n - 1) / 2;
        }
        cout << "Case " << t << ": " << cnt << " " << ways << "\n";
    }
    return 0;
}
