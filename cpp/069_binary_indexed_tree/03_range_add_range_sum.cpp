// 数组有 n 个数。两种操作：把第 x 个到第 y 个都加上 k；求第 x 个到第 y 个的和
// 对应原库：class108/Code03_IndexTreeIntervalAddIntervalQuery.java
// 测试链接：https://www.luogu.com.cn/problem/P3372
//
// 输入：第一行 n 和 m（最大都是 100000）；第二行 n 个数；下面 m 行：1 x y k 是加，2 x y 是求和
// 输出：每次求和，输出一行，最大约 2 * 10^18
// 样例输入：
// 4 3
// 2 5 1 4
// 1 2 4 3
// 2 1 3
// 2 3 4
// 样例输出：
// 14
// 11

#include <bits/stdc++.h>
using namespace std;

// 答案不超过 2 * 10^18，但是算到一半的时候，(x + 1) * d 可能会超过 long long。
// unsigned 超过了，会自动对 2^64 取余，加减乘都不影响，最后的答案放得下，所以还是对的。（有符号的超过了，结果就不能保证）
typedef unsigned long long ull;
const int N = 100005;
int n, m;
ull t1[N], t2[N];  // d 是差分。t1 里放 d[i]，t2 里放 i * d[i]

// 差分的第 i 个加上 v
void add(int i, ull v) {
    ull w = i * v;
    for (; i <= n; i += i & -i) {
        t1[i] += v;
        t2[i] += w;  // 每一格加的都一样，是最开始的 i 乘 v，不是跳到哪里就乘哪里
    }
}

// 原来的数组，前 x 个的和
ull sum(int x) {
    ull s1 = 0, s2 = 0;
    for (int i = x; i > 0; i -= i & -i) {
        s1 += t1[i];
        s2 += t2[i];
    }
    return (x + 1) * s1 - s2;  // d[i] 被用到了 x + 1 - i 次
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    ull last = 0;
    for (int i = 1; i <= n; i++) {
        ull v;
        cin >> v;
        add(i, v - last);
        last = v;
    }
    while (m--) {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1) {
            ull k;
            cin >> k;
            add(x, k);
            add(y + 1, -k);
        } else {
            cout << sum(y) - sum(x - 1) << "\n";
        }
    }
    return 0;
}
