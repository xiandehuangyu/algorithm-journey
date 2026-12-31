// n 座楼排成一排，编号 0 到 n - 1。m 只狗，每只在一座楼上，一次正好跳 p 座，往左、往右都可以，每只的 p 可能不一样。
// 0 号狗有一条消息，要传给 1 号狗。两只狗在同一座楼上，就能直接传，不用跳。所有的狗加起来，最少要跳几次
// 对应原库：class175/Code05_Skyscraper1.java、class175/Code05_Skyscraper2.java
// 测试链接：https://www.luogu.com.cn/problem/P3645
//
// 输入：第一行 n、m（最大都是 30000）；后面 m 行，从 0 号狗开始，每行两个数：
//       在第几座楼（0 到 n - 1）、一次跳几座（1 到 30000）
// 输出：最少跳几次，传不到就是 -1
// 样例输入：
// 5 3
// 0 2
// 1 1
// 4 1
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 30005;

int n, m, s, t;
vector<int> dog[N];      // dog[i]：在第 i 座楼上，还没收到消息的狗，一次跳几座
bitset<N> vis[N];        // vis[p][i]：有没有一次跳 p 座的狗，带着消息到过第 i 座楼
queue<array<int, 3>> q;  // {在第几座楼, 一次跳几座, 跳了几次}

// 一次跳 p 座的狗，带着消息来到第 i 座楼，一共跳了 d 次
void visit(int i, int p, int d) {
    if (vis[p][i]) return;  // 一样的狗来过了，后面能做的事都一样，不用再来一次
    vis[p][i] = 1;
    q.push({i, p, d});
}

// 消息到了第 i 座楼，这里的狗全都收到了
void arrive(int i, int d) {
    for (int p : dog[i]) visit(i, p, d);
    dog[i].clear();  // 都已经收到了，下次再来，不用再看一遍
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int k = 0; k < m; k++) {
        int i, p;
        cin >> i >> p;
        dog[i].push_back(p);
        if (k == 0) s = i;
        if (k == 1) t = i;
    }
    arrive(s, 0);
    while (!q.empty()) {
        auto [i, p, d] = q.front();
        q.pop();
        if (i == t) {
            cout << d << "\n";
            return 0;
        }
        for (int j : {i - p, i + p})
            if (j >= 0 && j < n) {
                visit(j, p, d + 1);
                arrive(j, d + 1);
            }
    }
    cout << -1 << "\n";
    return 0;
}
