// n 种工具，每种做一件要几天，不知道，只知道是 3 到 9 天。有 m 条记录：
// 一个人从星期几开始，到星期几结束，一件接一件，做了哪些工具。每种工具，各要几天？
// 对应原库：class135/Code02_WidgetFactory.java、class135/ShowDetails.java
// 测试链接：https://www.luogu.com.cn/problem/SP2883
// 测试链接：https://www.spoj.com/problems/WIDGET/
// 测试链接：https://ac.nowcoder.com/acm/problem/51080
//
// 输入：有很多组，0 0 结束。每组第一行 n m；接着 m 条记录，每条两行：k 星期几 星期几，和 k 件工具的编号
// 输出：对不上，打印 Inconsistent data. 有很多种可能，打印 Multiple solutions. 不然打印 n 个天数
// 样例输入：
// 2 3
// 2 MON THU
// 1 2
// 3 MON FRI
// 1 1 2
// 3 MON SUN
// 1 2 2
// 10 2
// 1 MON TUE
// 3
// 1 MON WED
// 3
// 0 0
// 样例输出：
// 8 3
// Inconsistent data.

#include <bits/stdc++.h>
using namespace std;

const int P = 7;
const int INV[7] = {0, 1, 4, 5, 2, 3, 6};  // 逆元：x * INV[x] 除以 7，余 1。除以 x，就是乘 INV[x]
const string DAY[7] = {"MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN"};
int n, m;
int a[305][305];

int day(const string& s) {
    for (int i = 0; i < 7; i++)
        if (s == DAY[i]) return i;
    return -1;
}

void solve() {
    memset(a, 0, sizeof a);
    for (int i = 1; i <= m; i++) {
        int k, x;
        string s, t;
        cin >> k >> s >> t;
        while (k--) {
            cin >> x;
            a[i][x] = (a[i][x] + 1) % P;
        }
        // 星期三到星期天，是 5 天，头和尾都算。可能过了好几个星期，所以只知道除以 7 余几
        a[i][n + 1] = (day(t) - day(s) + 1 + P) % P;
    }
    int r = 0;
    for (int c = 1; c <= n; c++) {
        int p = r + 1;
        while (p <= m && !a[p][c]) p++;  // 没有误差，不是 0 就行，不用挑最大的
        if (p > m) continue;
        r++;
        for (int j = c; j <= n + 1; j++) swap(a[p][j], a[r][j]);
        int v = INV[a[r][c]];
        for (int j = c; j <= n + 1; j++) a[r][j] = a[r][j] * v % P;
        for (int i = 1; i <= m; i++) {
            if (i == r) continue;
            int t = a[i][c];
            // 减 t 倍，写成加 P - t 倍，就不会出现负数
            for (int j = c; j <= n + 1; j++) a[i][j] = (a[i][j] + (P - t) * a[r][j]) % P;
        }
    }
    for (int i = r + 1; i <= m; i++)
        if (a[i][n + 1]) {
            cout << "Inconsistent data.\n";
            return;
        }
    if (r < n) {
        cout << "Multiple solutions.\n";
        return;
    }
    for (int i = 1; i <= n; i++) {
        int x = a[i][n + 1];
        if (x < 3) x += 7;  // 3 到 9，除以 7 的余数都不一样，所以正好是一个
        cout << x << (i < n ? " " : "\n");
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    while (cin >> n >> m && n) solve();
    return 0;
}
