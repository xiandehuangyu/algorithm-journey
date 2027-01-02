// n 个未知数，m 个条件，每个条件都是：x[b] - x[a] 不超过 c。随便找一组答案，没有答案就打印 NO
// 对应原库：class142/Code01_DifferenceConstraints1.java、class142/Code01_DifferenceConstraints2.java
// 测试链接：https://www.luogu.com.cn/problem/P5960
//
// 输入：第一行 n m（最大 5000）；接着 m 行，每行 b a c，表示 x[b] - x[a] <= c（c 从 -10000 到 10000）
// 输出：x[1] 到 x[n]。答案有很多组，打印哪一组都可以
// 样例输入：
// 3 3
// 1 2 3
// 2 3 -2
// 1 3 1
// 样例输出：
// 0 -2 0

#include <bits/stdc++.h>
using namespace std;

const int N = 5005;
int n, m, a[N], b[N], c[N];
long long x[N];  // 有矛盾的时候，会一轮一轮地变小，int 放不下

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) cin >> b[i] >> a[i] >> c[i];
    // 一开始全是 0。哪个条件不对，就把 x[b] 减小到刚刚好。
    // 这就是求最短路的 Bellman-Ford：从 a 到 b，有一条长 c 的边
    for (int t = 1; t <= n; t++) {
        bool change = false;
        for (int i = 1; i <= m; i++)
            if (x[b[i]] > x[a[i]] + c[i]) {
                x[b[i]] = x[a[i]] + c[i];
                change = true;
            }
        if (!change) {  // 一轮下来，谁也没有变，所有的条件都对了
            for (int i = 1; i <= n; i++) cout << x[i] << " ";
            cout << "\n";
            return 0;
        }
    }
    cout << "NO\n";  // 做了 n 轮，还在变小，就是有负环，也就是有矛盾
    return 0;
}
