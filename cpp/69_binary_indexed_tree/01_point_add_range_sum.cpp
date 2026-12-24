// 数组有 n 个数。两种操作：把第 x 个数加上 k；求第 x 个到第 y 个的和
// 对应原库：class108/Code01_IndexTreeSingleAddIntervalQuery.java
// 测试链接：https://www.luogu.com.cn/problem/P3374
//
// 输入：第一行 n 和 m（最大都是 500000）；第二行 n 个数；下面 m 行：1 x k 是加，2 x y 是求和
// 输出：每次求和，输出一行
// 样例输入：
// 8 3
// 3 1 4 1 5 9 2 6
// 2 3 7
// 1 5 2
// 2 3 7
// 样例输出：
// 21
// 23

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 500005;
int n, m;
ll t[N];  // t[i] 管着从 i 往左数 i & -i 个数，存它们的和。下标一定从 1 开始，0 & -0 是 0，会一直原地不动

// 第 i 个数加上 v。所有管着它的格子，都要加
void add(int i, ll v) {
    for (; i <= n; i += i & -i) t[i] += v;  // 往右跳：下一个管着它的，是更大的一段
}

// 前 i 个数的和
ll sum(int i) {
    ll s = 0;
    for (; i > 0; i -= i & -i) s += t[i];  // 往左跳：t[i] 管的这一段算完了，去算它左边剩下的
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        ll v;
        cin >> v;
        add(i, v);  // 一开始都是 0，当作一个一个加上去的
    }
    while (m--) {
        ll op, x, y;
        cin >> op >> x >> y;
        if (op == 1) add(x, y);
        else cout << sum(y) - sum(x - 1) << "\n";  // 前 y 个，去掉前 x - 1 个
    }
    return 0;
}
