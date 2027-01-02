// n 个数，选几个出来（也可以一个都不选），全部异或起来，最大是多少？
// 对应原库：class136/Code01_MaximumXor.java、class136/ShowDetails.java
// 测试链接：https://www.luogu.com.cn/problem/P3812
//
// 输入：第一行 n（最大 50）；第二行 n 个数，都比 2 的 50 次方小
// 输出：最大是多少
// 样例输入：
// 4
// 1 5 9 4
// 样例输出：
// 13

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll b[51];  // b[i]：留下来的数里，最高的 1 在第 i 位的那一个。0 是还没有

void add(ll x) {
    for (int i = 50; i >= 0; i--) {  // 从高位到低位
        if (!(x >> i & 1)) continue;
        if (!b[i]) {
            b[i] = x;  // 这个位置还空着，x 就留在这里
            return;
        }
        x ^= b[i];  // 已经有了。异或一下，x 的第 i 位变成 0，再往低位看
    }
    // 走到这里，x 变成了 0：留下来的数已经能凑出它，不用留
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    while (n--) {
        ll x;
        cin >> x;
        add(x);
    }
    ll ans = 0;
    // 从高位往低位定。异或上 b[i]，只会改第 i 位和更低的位，所以变大了就要，变小了就不要
    for (int i = 50; i >= 0; i--) ans = max(ans, ans ^ b[i]);
    cout << ans << "\n";
    return 0;
}
