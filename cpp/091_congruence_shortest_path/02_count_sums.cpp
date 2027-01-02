// 有 n 种数，每种可以用任意多个，也可以不用。加起来，在 l 到 r 里面的数，能凑出几个
// 对应原库：class143/Code04_MomoEquation1.java、class143/Code04_MomoEquation2.java、class143/Code04_MomoEquation3.java
// 测试链接：https://www.luogu.com.cn/problem/P2371
//
// 输入：第一行 n l r（n 最大 12，1 <= l <= r <= 10^12）；第二行 n 个数（0 到 5 * 10^5）
// 输出：能凑出几个
// 样例输入：
// 2 5 10
// 3 5
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

const int N = 500005;
const long long INF = 1e18;  // 凑不出来的，放一个很大的数，比 r 大得多
int n, m, x, a[20];
long long l, r, dist[N];  // dist[i]：除以 x 余 i 的那一组里，能凑出来的最小的

// 又多了一种数 w：从余数 u，走到余数 (u + w) % x，路长 w。走的路是几个圈，每个圈转两圈
void add(int w) {
    int d = __gcd(w, x);  // 一共 d 个圈，每个圈上有 x / d 个点
    for (int i = 0; i < d; i++) {
        int u = i;
        for (int k = 1; k <= x / d * 2; k++) {
            int v = (u + w) % x;
            dist[v] = min(dist[v], dist[u] + w);
            u = v;
        }
    }
}

// 从 0 到 t，能凑出几个
long long calc(long long t) {
    long long ans = 0;
    for (int i = 0; i < x; i++)
        if (dist[i] <= t) ans += (t - dist[i]) / x + 1;
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> l >> r;
    for (int i = 1; i <= n; i++) {
        int w;
        cin >> w;
        if (w > 0) a[++m] = w;  // 0 加了等于没加，去掉，也不能拿来当除数
    }
    if (m == 0) {
        cout << 0 << "\n";
        return 0;
    }
    sort(a + 1, a + m + 1);
    x = a[1];  // 用哪个数来分组都行，最小的，组数最少，最快
    fill(dist, dist + x, INF);
    dist[0] = 0;
    for (int i = 2; i <= m; i++) add(a[i]);
    cout << calc(r) - calc(l - 1) << "\n";
    return 0;
}
