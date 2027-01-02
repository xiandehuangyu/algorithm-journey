// 1 到 n 的所有排列，从小到大排好，给出其中一个，问它是第几个。打印除以 998244353 的余数
// 对应原库：class146/Code01_CantorExpansion.java
// 测试链接：https://www.luogu.com.cn/problem/P5367
//
// 输入：第一行 n（最大 10^6）；第二行一个排列
// 输出：第几个（从 1 开始数），除以 998244353 的余数
// 样例输入：
// 3
// 2 1 3
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 998244353;
const int N = 1000005;

int n;
int tree[N];  // 树状数组：每一格管一段，记着这一段里还有几个数没用过
ll fac[N];

// 1 到 i 里，还有几个没用过
int sum(int i) {
    int ans = 0;
    for (; i > 0; i -= i & -i) ans += tree[i];
    return ans;
}

void add(int i, int v) {
    for (; i <= n; i += i & -i) tree[i] += v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    fac[0] = 1;
    for (int i = 1; i <= n; i++) fac[i] = fac[i - 1] * i % MOD;
    for (int i = 1; i <= n; i++) tree[i] = i & -i;  // 一开始都没用过。第 i 格管 i & -i 个数，直接写上
    ll ans = 1;                                     // 从 1 开始数，所以多加 1
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        // 这一位本来可以放更小的数，有 sum(x - 1) 种。放了以后，后面 n - i 个随便排，都排在它前面
        ans = (ans + sum(x - 1) * fac[n - i]) % MOD;
        add(x, -1);
    }
    cout << ans << "\n";
    return 0;
}
