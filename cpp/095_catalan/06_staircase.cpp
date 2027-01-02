// 一个 n 层的阶梯，从上到下，每一层是 1、2、……、n 格，左边对齐。用正好 n 个长方形拼出来，有多少种？不取余
// 对应原库：class147/Code08_TreehouseLadder.java
// 测试链接：https://www.luogu.com.cn/problem/P2532
//
// 输入：n（最大 500）
// 输出：有多少种，可能有 297 位
// 样例输入：
// 3
// 样例输出：
// 5

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll B = 1e9;  // 每一格放 9 位

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<ll> a = {1};  // 一个很长的数，a[0] 是最低的 9 位
    // 第 i 个卡特兰数 = 前一个 × (4i - 2) ÷ (i + 1)。先乘再除，正好除得尽
    for (int i = 1; i <= n; i++) {
        ll up = 0;  // 乘：从低到高，up 是要进上去的
        for (ll& x : a) {
            up += x * (4 * i - 2);
            x = up % B;
            up /= B;
        }
        if (up > 0) a.push_back(up);
        ll rest = 0;  // 除：从高到低，rest 是上面剩下的余数
        for (int j = (int)a.size() - 1; j >= 0; j--) {
            rest = rest * B + a[j];
            a[j] = rest / (i + 1);
            rest %= i + 1;
        }
        if (a.back() == 0) a.pop_back();  // 最高的一格变成 0 了，去掉
    }
    cout << a.back();
    for (int j = (int)a.size() - 2; j >= 0; j--) cout << setw(9) << setfill('0') << a[j];  // 不够 9 位的，前面补 0
    cout << "\n";
    return 0;
}
