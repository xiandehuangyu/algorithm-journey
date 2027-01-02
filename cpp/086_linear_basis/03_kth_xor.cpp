// n 个数，最少选一个，异或起来。能得到的数去掉重复的，从小到大排好，第 k 小的是几？
// 对应原库：class136/Code02_KthXor.java、class136/Code02_XOR.java
// 测试链接：https://loj.ac/p/114
//
// 输入：第一行 n（最大 10^5）；第二行 n 个数，不超过 2 的 50 次方；第三行 q（最大 10^5）；第四行 q 个 k
// 输出：q 行。没有第 k 小的，就打印 -1
// 样例输入：
// 3
// 7 10 4
// 8
// 1 2 3 4 5 6 7 8
// 样例输出：
// 3
// 4
// 7
// 9
// 10
// 13
// 14
// -1

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll b[51];  // b[i]：留下来的数里，最高的 1 在第 i 位的那一个。0 是还没有

bool add(ll x) {
    for (int i = 50; i >= 0; i--) {
        if (!(x >> i & 1)) continue;
        if (!b[i]) {
            b[i] = x;
            return true;
        }
        x ^= b[i];
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n;
    bool zero = false;  // 有没有哪几个数，异或起来是 0
    for (int i = 1; i <= n; i++) {
        ll x;
        cin >> x;
        if (!add(x)) zero = true;
    }
    // 收拾干净：b[j] 管第 j 位，别的数的第 j 位都要变成 0
    for (int i = 0; i <= 50; i++)
        for (int j = 0; j < i; j++)
            if (b[i] >> j & 1) b[i] ^= b[j];
    vector<ll> v;  // 留下来的数，从小到大
    for (int i = 0; i <= 50; i++)
        if (b[i]) v.push_back(b[i]);
    cin >> q;
    while (q--) {
        ll k;
        cin >> k;
        if (zero) k--;        // 0 是第 1 小的，别的都往后挪一个
        if (k >> v.size()) {  // 不算 0，一共只有 2 的 v.size() 次方减 1 个
            cout << "-1\n";
            continue;
        }
        ll ans = 0;
        for (int j = 0; j < (int)v.size(); j++)
            if (k >> j & 1) ans ^= v[j];  // k 的二进制里，哪几位是 1，就选哪几个
        cout << ans << "\n";
    }
    return 0;
}
