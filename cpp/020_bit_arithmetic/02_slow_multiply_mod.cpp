// 龟速乘：计算 a * b % mod，中间过程不溢出
// 对应原库：class033/BitOperationAddMinusMultiplyDivide.java 的 multiply 方法
//
// 输入：三个整数 a b mod（long long 范围，1 <= mod <= 4e18）
// 输出：a * b % mod，结果保证在 0 ~ mod-1
// 样例输入：
// 1000000000000000000 1000000000000000000 998244353998244353
// 样例输出：
// 32753320032753321

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// 为什么需要它？a、b 都是 1e18 时，a * b 约 1e36，long long 最大只有约 9e18，直接乘就溢出了。
// 乘法拆成一串加法，每加一次就取一次模，中间的数始终小于 mod，相加不超过 2 * mod
ll multiply(ll a, ll b, ll mod) {
    // C++ 里负数取余的结果还是负数（-7 % 3 = -1），所以要加上 mod 再取余，变成非负
    a = (a % mod + mod) % mod;
    b = (b % mod + mod) % mod;
    ll ans = 0;
    while (b) {
        // 和上一个文件的乘法一样：b 的这一位是 1，就把当前的 a 加进答案
        if (b & 1) ans = (ans + a) % mod;
        a = (a + a) % mod;  // a 依次变成 a、2a、4a、8a ……
        b >>= 1;
    }
    return ans;
}
// 为什么叫"龟速"？本来 1 条乘法指令的事，它要循环 log2(b) 次，最多 60 多次

int main() {
    ll a, b, mod;
    cin >> a >> b >> mod;
    ll ans = multiply(a, b, mod);
    // 竞赛里更常用 __int128：128 位整数，直接乘再取余，又短又快。
    // 限制：是 GCC 的扩展，MSVC 不支持，也不能直接用 cin / cout 读写
    ll quick = (ll)((__int128)a * b % mod);
    if (quick < 0) quick += mod;
    assert(ans == quick);
    cout << ans << "\n";
    return 0;
}
