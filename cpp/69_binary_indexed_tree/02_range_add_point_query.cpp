// 数组有 n 个数。两种操作：把第 x 个到第 y 个都加上 k；问第 x 个数现在是几
// 对应原库：class108/Code02_IndexTreeIntervalAddSingleQuery.java
// 测试链接：https://www.luogu.com.cn/problem/P3368
//
// 输入：第一行 n 和 m（最大都是 500000）；第二行 n 个数；下面 m 行：1 x y k 是加，2 x 是问
// 输出：每次问，输出一行
// 样例输入：
// 5 4
// 3 1 4 1 5
// 1 2 4 10
// 2 3
// 1 1 3 -2
// 2 2
// 样例输出：
// 14
// 9

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 500005;
int n, m;
ll t[N];  // 和 01 一模一样的树状数组，只是里面放的不是原来的数，是差分：d[i] = a[i] - a[i - 1]

void add(int i, ll v) {
    for (; i <= n; i += i & -i) t[i] += v;
}

ll sum(int i) {
    ll s = 0;
    for (; i > 0; i -= i & -i) s += t[i];
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    ll last = 0;
    for (int i = 1; i <= n; i++) {
        ll v;
        cin >> v;
        add(i, v - last);
        last = v;
    }
    while (m--) {
        ll op, x, y, k;
        cin >> op >> x;
        if (op == 1) {
            cin >> y >> k;
            add(x, k);       // 从 x 开始，后面的都多了 k
            add(y + 1, -k);  // 从 y + 1 开始，又恢复原样。y = n 的时候，y + 1 太大，循环一次都不走
        } else {
            cout << sum(x) << "\n";  // 差分的前缀和，就是原来的数
        }
    }
    return 0;
}
