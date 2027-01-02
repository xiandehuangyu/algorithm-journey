// n 块矿石，每块有编号和魔力。挑几块，里面不能有哪几块的编号异或起来是 0。魔力加起来最大是多少？
// 对应原库：class136/Code03_Elements.java
// 测试链接：https://www.luogu.com.cn/problem/P4570
//
// 输入：第一行 n（最大 1000）；接着 n 行，每行编号（最大 10^18）和魔力（最大 10^4）
// 输出：最大是多少
// 样例输入：
// 3
// 1 10
// 2 20
// 3 30
// 样例输出：
// 50

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll b[60];  // b[i]：留下来的数里，最高的 1 在第 i 位的那一个。0 是还没有

bool add(ll x) {
    for (int i = 59; i >= 0; i--) {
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
    int n;
    cin >> n;
    vector<pair<int, ll>> a(n);  // 魔力写在前面，排序的时候先比它
    for (auto& [val, id] : a) cin >> id >> val;
    sort(a.rbegin(), a.rend());  // 魔力大的在前面
    int ans = 0;
    for (auto [val, id] : a)
        if (add(id)) ans += val;  // 留不下来，就是前面挑的能凑出它，再挑它就会有异或起来是 0 的
    cout << ans << "\n";
    return 0;
}
