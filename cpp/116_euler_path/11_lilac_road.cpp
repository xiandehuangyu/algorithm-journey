// 有 n 个点，任何两个点之间都有一条路，从 i 走到 j 要 |i - j| 分钟。其中 m 条路开着丁香花。
// 从 s 出发，开着花的路，每条至少走一次，最后停在 i，最少要几分钟？i 是 1 到 n，每个都要答
// 对应原库：class188/Code11_DingXiangRoad1.java、class188/Code11_DingXiangRoad2.java
// 测试链接：https://www.luogu.com.cn/problem/P6628
//
// 输入：第一行 n（最大 2500）、m（最大 n(n - 1) / 2）、s；后面 m 行，每行 u v：开着花的路
// 输出：一行 n 个数
// 样例输入：
// 4 3 1
// 1 2
// 4 2
// 3 1
// 样例输出：
// 6 7 8 7

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const int N = 2505;

int n, m, s;
int base[N], fa[N];
bool odd[N];   // 这个点的边，是不是单数
bool need[N];  // 一定会走到的点：s，还有开花的路的两头
ll sum;        // 开花的路，每条都要走一次，一共多长

int find(int f[], int x) {
    return f[x] == x ? x : f[x] = find(f, f[x]);
}

ll solve(int i) {
    for (int v = 1; v <= n; v++) fa[v] = find(base, v);
    odd[s] ^= 1, odd[i] ^= 1;  // 从 i 白送一条路回 s，就变成绕一圈
    fa[find(fa, s)] = find(fa, i);
    ll ans = sum;
    vector<array<int, 3>> e;  // 走不走都行的空当：{多长，左边的点，右边的点}
    int last = 0;
    bool half = false;  // 左边一共有几个单数的点，是不是单数个
    for (int v = 1; v <= n; v++) {
        if (!need[v] && v != i) continue;
        int len = v - last;
        if (last && half) ans += len, fa[find(fa, last)] = find(fa, v);  // 一定要再走一次，顺便连上
        else if (last) e.push_back({len, last, v});
        half ^= odd[v], last = v;
    }
    odd[s] ^= 1, odd[i] ^= 1;  // 改回来，下一个 i 还要用
    sort(e.begin(), e.end());
    for (auto [len, u, v] : e)  // 还没连成一片的，用最短的空当连起来。走过去，还要走回来
        if (find(fa, u) != find(fa, v)) {
            fa[find(fa, u)] = find(fa, v);
            ans += len * 2;
        }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> s;
    iota(base, base + n + 1, 0);
    need[s] = true;
    while (m--) {
        int u, v;
        cin >> u >> v;
        odd[u] ^= 1, odd[v] ^= 1;
        need[u] = need[v] = true;
        sum += abs(u - v);
        base[find(base, u)] = find(base, v);
    }
    for (int i = 1; i <= n; i++) cout << solve(i) << " \n"[i == n];
    return 0;
}
