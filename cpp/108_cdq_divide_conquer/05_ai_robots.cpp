// 直线上有 n 个机器人，每个有位置 x、视野 r、智商 q，看得见 x-r 到 x+r。
// 两个机器人互相看得见，而且智商相差不超过 k，就会聊天。有几对会聊天
// 对应原库：class171/Code02_AiRobots1.java、class171/Code02_AiRobots2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1045G
//
// 输入：第一行 n（最大 10 万）、k（最大 20）；后面 n 行，每行 x、r、q（0 到 10^9）
// 输出：几对
// 样例输入：
// 3 2
// 3 6 1
// 7 3 10
// 10 5 8
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;

int n, k, m;
struct Robot {
    int x, r, q;
    int p;       // x 是第几小的位置
    int lo, hi;  // 看得见的，是第 lo 小到第 hi 小的位置
} a[N];
int t[N];  // 树状数组：第几小的位置上，现在放了几个机器人
long long ans;

void add(int p, int v) {
    for (; p <= m; p += p & -p) t[p] += v;
}

int ask(int p) {
    int s = 0;
    for (; p; p -= p & -p) s += t[p];
    return s;
}

bool byQ(const Robot& u, const Robot& v) { return u.q < v.q; }

// 进来的时候，按视野从大到小排着；出去的时候，变成按智商从小到大排着
void cdq(int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);
    cdq(mid + 1, r);
    // 左半边的视野都不比右半边的小。右边的看得见左边的，左边的就一定也看得见它
    int i = l, e = l;  // 智商合适的，是左半边的 a[i] 到 a[e-1]，都放在树状数组里
    for (int j = mid + 1; j <= r; j++) {
        while (e <= mid && a[e].q <= a[j].q + k) add(a[e++].p, 1);
        while (i < e && a[i].q < a[j].q - k) add(a[i++].p, -1);
        ans += ask(a[j].hi) - ask(a[j].lo - 1);
    }
    while (i < e) add(a[i++].p, -1);  // 剩下的拿走，变回空的
    inplace_merge(a + l, a + mid + 1, a + r + 1, byQ);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    vector<int> xs;
    for (int i = 1; i <= n; i++) {
        cin >> a[i].x >> a[i].r >> a[i].q;
        xs.push_back(a[i].x);
    }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    m = xs.size();
    for (int i = 1; i <= n; i++) {
        auto [x, r, q, p, lo, hi] = a[i];
        a[i].p = lower_bound(xs.begin(), xs.end(), x) - xs.begin() + 1;
        a[i].lo = lower_bound(xs.begin(), xs.end(), x - r) - xs.begin() + 1;
        a[i].hi = upper_bound(xs.begin(), xs.end(), x + r) - xs.begin();
    }
    sort(a + 1, a + n + 1, [](const Robot& u, const Robot& v) { return u.r > v.r; });
    cdq(1, n);
    cout << ans << "\n";
    return 0;
}
