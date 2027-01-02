// n 种木料，每种有无数根。每一根都可以削短，最多削掉 m 米，削掉的是整数。把木料接起来做围栏，做不出来的长度里，最大的是多少
// 对应原库：class143/Code02_CattleFence.java
// 测试链接：https://www.luogu.com.cn/problem/P2662
//
// 输入：第一行 n m（n 最大 100，m 最大 3000）；接着 n 行，每行一种木料的长度（最大 3000）
// 输出：最大的做不出来的长度。什么长度都能做，或者没有最大的，打印 -1
// 样例输入：
// 2 1
// 7
// 11
// 样例输出：
// 15

#include <bits/stdc++.h>
using namespace std;

const int N = 3005, INF = 1e9;
int n, m, x = 1, dist[N];  // dist[i]：除以 x 余 i 的那一组里，能做的最短的
bool has[N];               // has[w]：有没有长 w 的木料，削短以后的也算

// 又多了一种长 w 的木料，和题目 2 一样，转两圈
void add(int w) {
    int d = __gcd(w, x);
    for (int i = 0; i < d; i++) {
        int u = i;
        for (int k = 1; k <= x / d * 2; k++) {
            int v = (u + w) % x;
            dist[v] = min(dist[v], dist[u] + w);
            u = v;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        int len;
        cin >> len;
        for (int w = max(1, len - m); w <= len; w++) has[w] = true;  // 最多削到剩 1 米
    }
    while (!has[x]) x++;  // 最短的一种，用来分组
    fill(dist, dist + x, INF);
    dist[0] = 0;
    for (int w = x + 1; w < N; w++)
        if (has[w]) add(w);
    int ans = -1;  // x 是 1，只有一组，什么都能做，下面一次也不做
    for (int i = 1; i < x; i++) {
        if (dist[i] == INF) {  // 这一组，一个都做不出来，没有最大的
            ans = -1;
            break;
        }
        ans = max(ans, dist[i] - x);  // 这一组最短的，再往前一个，就做不出来
    }
    cout << ans << "\n";
    return 0;
}
