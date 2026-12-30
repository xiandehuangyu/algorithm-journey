// 有 n 个数，q 次问：第 l 个到第 r 个里面，随便选几个数（可以一个都不选），异或起来最大是多少？
// 对应原库：class169/Code06_IvanAndBurgers1.java、class169/Code06_IvanAndBurgers2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1100F
// 测试链接：https://codeforces.com/problemset/problem/1100/F
//
// 输入：第一行 n（最大 50 万）；第二行 n 个数，每个数在 0 到 10^6 之间；第三行 q（最大 50 万）；后面 q 行，每行 l、r
// 输出：每次问，打印一行
// 样例输入：
// 4
// 7 2 3 4
// 3
// 1 4
// 2 3
// 1 3
// 样例输出：
// 7
// 3
// 7

#include <bits/stdc++.h>
using namespace std;

const int N = 500005, B = 20;  // 10^6 比 2^20 小

struct Basis {  // 线性基，和第 86 章一样
    int p[B];

    void insert(int x) {
        for (int i = B - 1; i >= 0; i--) {
            if (!(x >> i & 1)) continue;
            if (!p[i]) {
                p[i] = x;
                return;
            }
            x ^= p[i];
        }
    }

    int best() {
        int s = 0;
        for (int i = B - 1; i >= 0; i--) s = max(s, s ^ p[i]);
        return s;
    }
} b[N];  // b[i]：第 i 个数和正中间的数之间，所有数的线性基，两头都算

int n, m;
int a[N], x[N], y[N], ans[N];

// q 里的这些问，都在第 l 个到第 r 个数里面
void solve(int l, int r, const vector<int>& q) {
    if (q.empty()) return;
    int mid = (l + r) / 2;
    b[mid] = Basis();
    b[mid].insert(a[mid]);
    for (int i = mid - 1; i >= l; i--) b[i] = b[i + 1], b[i].insert(a[i]);
    for (int i = mid + 1; i <= r; i++) b[i] = b[i - 1], b[i].insert(a[i]);
    vector<int> L, R;
    for (int i : q) {
        if (y[i] < mid) {
            L.push_back(i);  // 整段都在左边
        } else if (x[i] > mid) {
            R.push_back(i);  // 整段都在右边
        } else {             // 跨过正中间：左边一段，右边一段，合起来
            Basis s = b[x[i]];
            for (int v : b[y[i]].p) s.insert(v);
            ans[i] = s.best();
        }
    }
    solve(l, mid - 1, L);
    solve(mid + 1, r, R);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    cin >> m;
    vector<int> q;
    for (int i = 1; i <= m; i++) cin >> x[i] >> y[i], q.push_back(i);
    solve(1, n, q);
    for (int i = 1; i <= m; i++) cout << ans[i] << "\n";
    return 0;
}
