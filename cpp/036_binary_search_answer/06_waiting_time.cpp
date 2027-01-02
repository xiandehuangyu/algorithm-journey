// 有 n 个服务员，第 i 个服务一位客人要 a[i] 分钟。你来的时候，前面已经有 m 个人在排队，服务员都空着。
// 每个人都是有空的服务员就马上去。你要等多少分钟，才能开始接受服务
// 对应原库：class051/Code06_WaitingTime.java
// 没有测试链接（大厂面试题）。07_complete_trips.cpp 是几乎一样的题，可以在力扣提交
//
// 输入：第一行 n m；第二行 n 个整数（1 <= n <= 1000，0 <= m <= 1e9，1 <= a[i] <= 1e9）
// 输出：等待的分钟数
// 样例输入：
// 3 5
// 3 1 2
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int N = 1005;
int n, m, a[N];

// 笨办法：用堆模拟。谁最早有空，下一位客人就去谁那里。O(m log n)，m 是 1e9 时太慢，只用来检查答案
ll simulate() {
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> q;  // {什么时候有空, 服务一位要多久}
    for (int i = 0; i < n; i++) q.push({0, a[i]});
    for (int i = 0; i < m; i++) {
        pair<ll, int> t = q.top();
        q.pop();
        t.first += t.second;
        q.push(t);
    }
    return q.top().first;
}

// 二分：找最早的时刻 t，使得到 t 为止（包括 t 这一刻），开始接受服务的客人至少有 m + 1 位，这时就轮到你了
ll solve() {
    // 上界：全都让最快的那个人服务，m 个人要 m * 最小值。最大是 1e18，要用 long long
    ll l = 0, r = (ll)*min_element(a, a + n) * m, ans = r;
    while (l <= r) {
        ll t = l + (r - l) / 2, cnt = 0;
        // 一个人在 0、a、2a……时刻，各开始服务一位新的客人，到 t 为止一共 t / a + 1 位。
        // 加 1 是因为 0 时刻就开始服务第一位了
        for (int i = 0; i < n; i++) cnt += t / a[i] + 1;
        if (cnt >= m + 1) ans = t, r = t - 1;
        else l = t + 1;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> a[i];
    ll ans = solve();
    if (m <= 100000) assert(ans == simulate());
    cout << ans << "\n";
    return 0;
}
