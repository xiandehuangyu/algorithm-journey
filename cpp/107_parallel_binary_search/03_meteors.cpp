// 一圈地方分成 m 块，每块属于一个国家，一共 n 个国家，每个国家想收集 p 颗陨石。
// 一共下 k 场陨石雨，每场从第 l 块顺时针下到第 r 块，每一块都掉 a 颗。每个国家，下完第几场才收集够？
// 对应原库：class168/Code03_Meteors1.java、class168/Code03_Meteors2.java
// 对应原库：class168/Code03_Meteors3.java、class168/Code03_Meteors4.java
// 测试链接：https://www.luogu.com.cn/problem/P3527
//
// 输入：第一行 n、m（最大都是 3 × 10^5）；第二行 m 个数，每块属于哪个国家；
//       第三行 n 个数，每个国家要几颗（最大 10^9）；第四行 k（最大 3 × 10^5）；
//       后面 k 行，每行 l、r、a（a 最大 10^9）。l 比 r 大，就是绕过了最后一块
// 输出：每个国家打印一行。一直都不够，打印 NIE
// 样例输入：
// 3 5
// 1 3 2 1 3
// 10 5 7
// 3
// 4 2 4
// 1 3 1
// 3 5 2
// 样例输出：
// 3
// NIE
// 1

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 300005;

int n, m, k;
vector<int> own[N];    // own[i]：第 i 个国家有哪几块
int need[N], ans[N];   // need[i]：第 i 个国家还差几颗
int x[N], y[N], w[N];  // 第 i 场：从第 x[i] 块下到第 y[i] 块，每块 w[i] 颗
ll t[N];               // 树状数组里放的是差分，前 i 个加起来，就是第 i 块掉了几颗

void add(int p, int v) {
    for (; p <= m; p += p & -p) t[p] += v;
}

ll sum(int p) {
    ll s = 0;
    for (; p; p -= p & -p) s += t[p];
    return s;
}

// s 是 1，下第 i 场；s 是 -1，把第 i 场收回去
void rain(int i, int s) {
    add(x[i], s * w[i]);
    add(y[i] + 1, -s * w[i]);
    if (x[i] > y[i]) add(1, s * w[i]);  // 绕过了最后一块，又从第 1 块开始下
}

// q 里的这些国家，都是下完第 l 场到第 r 场里的某一场才够。第 k + 1 场是假的，意思是一直都不够
void solve(int l, int r, const vector<int>& q) {
    if (q.empty()) return;
    if (l == r) {
        for (int i : q) ans[i] = l;
        return;
    }
    int mid = (l + r) / 2;
    for (int i = l; i <= mid; i++) rain(i, 1);
    vector<int> L, R;
    for (int i : q) {
        ll c = 0;
        for (int p : own[i]) {
            c += sum(p);
            if (c >= need[i]) break;  // 够了就停。全都加起来，long long 也可能放不下
        }
        if (c >= need[i]) L.push_back(i);
        else need[i] -= c, R.push_back(i);
    }
    for (int i = l; i <= mid; i++) rain(i, -1);
    solve(l, mid, L);
    solve(mid + 1, r, R);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        int o;
        cin >> o;
        own[o].push_back(i);
    }
    vector<int> q;
    for (int i = 1; i <= n; i++) cin >> need[i], q.push_back(i);
    cin >> k;
    for (int i = 1; i <= k; i++) cin >> x[i] >> y[i] >> w[i];
    solve(1, k + 1, q);
    for (int i = 1; i <= n; i++)
        if (ans[i] <= k) cout << ans[i] << "\n";
        else cout << "NIE\n";
    return 0;
}
