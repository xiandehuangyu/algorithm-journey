// 一些非负整数。任意两个数相减，得到的差（取正的）如果还没有，就加进来。一直做到不能再加，最后有几个数
// 对应原库：class090/Code06_AbsoluteValueAddToArray.java
// 测试链接：无
//
// 输入：第一行 n，第二行 n 个数
// 输出：最后有几个数
// 样例输入：
// 3
// 6 6 10
// 样例输出：
// 7

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, x, mx = 0, g = 0;
    cin >> n;
    map<int, int> cnt;  // 每个数有几个
    for (int i = 0; i < n; i++) {
        cin >> x;
        cnt[x]++;
        mx = max(mx, x);
        g = gcd(g, x);  // 所有数的最大公约数。gcd(0, x) 是 x，所以从 0 开始
    }
    if (mx == 0) {  // 全是 0，相减还是 0，已经有了
        cout << n << "\n";
        return 0;
    }
    int ans = mx / g;  // g 的 1 倍、2 倍……一直到最大的数，最后都会有，先每种算一个
    bool same = false;
    for (auto [v, c] : cnt)
        if (v > 0) {
            ans += c - 1;  // 一开始就重复的，多出来的也要算
            if (c > 1) same = true;
        }
    if (cnt.count(0)) ans += cnt[0];  // 一开始就有 0，不会再加
    else if (same) ans++;             // 没有 0，但是有两个一样的数，相减会多出一个 0
    cout << ans << "\n";
    return 0;
}
