// n 个岛，每个岛往别的岛建了一座桥，桥两边都能走。这些岛分成几块，每块里找一条最长的路，一个岛最多经过一次。
// 这些路加起来，一共多长
// 对应原库：class199/Code06_Island1.java、class199/Code06_Island2.java
// 测试链接：https://www.luogu.com.cn/problem/P4381
//
// 输入：第一行 n（最大 100 万）；后面 n 行，第 i 行两个数：岛 i 建的桥通到哪个岛（不会是自己），桥多长（最大 10^8）
// 输出：一个数
// 样例输入：
// 7
// 3 8
// 7 2
// 4 2
// 1 4
// 1 9
// 3 4
// 2 3
// 样例输出：
// 24

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 1000005;
const ll INF = 1e18;

int n, a[N], w[N], in[N];
ll h[N];     // 从 u 出发，往挂在它下面的树里走，最远能走多远
ll best[N];  // 挂在 u 下面的树，连上 u 自己，里面最长的一条路

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i] >> w[i], in[a[i]]++;
    // 没有箭头指着的，一个一个拿掉，算好的交给它指着的那个。最后剩下的，入度都是 1，就是环
    vector<int> q;
    for (int i = 1; i <= n; i++)
        if (!in[i]) q.push_back(i);
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i], f = a[u];
        best[f] = max({best[f], best[u], h[f] + h[u] + w[u]});  // 在 f 这里拐弯：以前最远的，接上 u 这一边
        h[f] = max(h[f], h[u] + w[u]);
        if (--in[f] == 0) q.push_back(f);
    }
    ll ans = 0;
    for (int i = 1; i <= n; i++) {
        if (!in[i]) continue;
        // 从 i 出发绕一圈，s 是走了多远。前面的点 x 和现在的点 u，能走两边：
        // 顺着走，s[u] - s[x]；反着走，一整圈减去它。x 的那部分，挑最大的记下来
        ll s = 0, near = 0, around = -INF;
        ll small = -INF, big = -INF;  // 前面的点里，h[x] - s[x] 最大是几，h[x] + s[x] 最大是几
        for (int u = i; in[u]; u = a[u]) {
            in[u] = 0;
            near = max({near, best[u], h[u] + s + small});
            around = max(around, h[u] - s + big);  // 还差一整圈的长度，绕完才知道，最后加
            small = max(small, h[u] - s);
            big = max(big, h[u] + s);
            s += w[u];
        }
        ans += max(near, around + s);
    }
    cout << ans << "\n";
    return 0;
}
