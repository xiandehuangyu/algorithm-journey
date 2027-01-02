// k 的正整数倍里，每一位加起来，最小是多少
// 对应原库：class143/Code03_SmallMultiple.java
// 测试链接：https://www.luogu.com.cn/problem/AT_arc084_b
//
// 输入：k（2 到 10^5）
// 输出：最小的和
// 样例输入：
// 6
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int k, dist[N];  // dist[i]：除以 k 余 i 的数里，每一位加起来最小是多少
bool vis[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> k;
    fill(dist, dist + k, INT_MAX);
    // 从 1 开始，不从 0 开始：要的是正整数倍，不能是 0 倍
    deque<int> q;
    dist[1] = 1;
    q.push_back(1);
    while (!q.empty()) {  // 花费只有 0 和 1，所以是 01 BFS
        int u = q.front();
        q.pop_front();
        if (vis[u]) continue;
        vis[u] = true;
        int v = u * 10 % k;  // 后面添一个 0，每一位加起来不变
        if (dist[v] > dist[u]) {
            dist[v] = dist[u];
            q.push_front(v);
        }
        v = (u + 1) % k;  // 加 1，每一位加起来多 1
        if (dist[v] > dist[u] + 1) {
            dist[v] = dist[u] + 1;
            q.push_back(v);
        }
    }
    cout << dist[0] << "\n";
    return 0;
}
