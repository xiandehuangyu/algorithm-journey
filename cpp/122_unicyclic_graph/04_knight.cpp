// n 个骑士，每个都有战斗力，都正好有一个最讨厌的骑士。一个骑士和自己最讨厌的，不能都去。去的骑士，战斗力加起来最大是几
// 对应原库：class199/Code03_Knight1.java、class199/Code03_Knight2.java
// 测试链接：https://www.luogu.com.cn/problem/P2607
//
// 输入：第一行 n（最大 100 万）；后面 n 行，第 i 行两个数：骑士 i 的战斗力（最大 10^6），最讨厌几号（不会是自己）
// 输出：一个数
// 样例输入：
// 3
// 10 2
// 20 3
// 30 1
// 样例输出：
// 30

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 1000005;
const ll INF = 1e18;

int n, a[N], in[N];
ll no[N], yes[N];  // u 和挂在它下面的，战斗力加起来最大是几：u 不去，u 去

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> yes[i] >> a[i], in[a[i]]++;
    // 从 i 往 a[i] 画箭头。没有箭头指着的，一个一个拿掉，算好的交给它指着的那个，就是树形 dp
    vector<int> q;
    for (int i = 1; i <= n; i++)
        if (!in[i]) q.push_back(i);
    for (int i = 0; i < (int)q.size(); i++) {
        int u = q[i], f = a[u];
        no[f] += max(no[u], yes[u]);  // f 不去，u 去不去都行
        yes[f] += no[u];              // f 去，u 就不能去
        if (--in[f] == 0) q.push_back(f);
    }
    // 剩下的都在环上，树里的都收进来了。一个环一个环地算
    ll ans = 0;
    for (int i = 1; i <= n; i++) {
        if (!in[i]) continue;
        // 绕一圈，最后一个点又和 i 挨着。所以先定好 i 去不去，两种都绕一圈
        ll n0 = no[i], y0 = -INF;   // i 不去。走到现在这个点，它不去，它去，最大各是几
        ll n1 = -INF, y1 = yes[i];  // i 去
        for (int u = a[i]; u != i; u = a[u]) {
            in[u] = 0;
            ll t = n0;
            n0 = max(n0, y0) + no[u], y0 = t + yes[u];
            t = n1;
            n1 = max(n1, y1) + no[u], y1 = t + yes[u];
        }
        ans += max({n0, y0, n1});  // i 去了，最后一个就不能去，所以没有 y1
    }
    cout << ans << "\n";
    return 0;
}
