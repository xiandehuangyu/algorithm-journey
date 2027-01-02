// 从数组里选 3 个数，位置从左到右，数值从小到大（不能相等），有几种选法？
// 对应原库：class109/Code02_IncreasingTriples.java
// 测试链接：https://www.luogu.com.cn/problem/P1637
//
// 输入：第一行 n（最大 30000）；第二行 n 个数，每个不超过 100000
// 输出：有几种
// 样例输入：
// 5
// 1 3 2 5 4
// 样例输出：
// 4

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int N = 100005;
// 下标是数值。one：以这个数值结尾的，选 1 个数的，有几种；two：以这个数值结尾的，选 2 个数的，有几种
ll one[N], two[N];

void add(ll* t, int i, ll v) {
    for (; i < N; i += i & -i) t[i] += v;
}

ll sum(ll* t, int i) {
    ll s = 0;
    for (; i > 0; i -= i & -i) s += t[i];
    return s;
}

int main() {
    int n;
    cin >> n;
    ll ans = 0;
    while (n--) {
        int x;
        cin >> x;                          // 最大只有 100000，可以直接当下标，不用离散化
        ans += sum(two, x - 1);            // 让 x 当第 3 个，前面接一个以更小的数结尾的 2 个
        add(two, x, sum(one, x - 1));      // 让 x 当第 2 个
        add(one, x, 1);                    // 让 x 当第 1 个
    }
    cout << ans << "\n";
    return 0;
}
