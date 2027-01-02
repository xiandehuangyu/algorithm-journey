// 最大公约数、最小公倍数
// 对应原库：class041/Code01_GcdAndLcm.java
//
// 输入：两个整数 a b（1 <= a, b <= 1e9）
// 输出：一行两个数，最大公约数和最小公倍数
// 样例输入：
// 48 18
// 样例输出：
// 6 144

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// 辗转相除法。a < b 也没关系：a % b 还是 a，第一次递归就变成了 gcd(b, a)，自动交换了
ll gcd_(ll a, ll b) { return b == 0 ? a : gcd_(b, a % b); }

// 先除后乘：a * b 可能溢出，而 a / gcd 一定能整除，先除掉，中间的数就不会超过最后的答案
ll lcm_(ll a, ll b) { return a / gcd_(a, b) * b; }

int main() {
    ll a, b;
    cin >> a >> b;
    cout << gcd_(a, b) << " " << lcm_(a, b) << "\n";
    // C++17 的 <numeric> 里自带 gcd 和 lcm，比赛时直接用。更老的编译器可以用 __gcd(a, b)
    // 名字后面加下划线，就是为了不和自带的冲突
    assert(gcd_(a, b) == gcd(a, b) && lcm_(a, b) == lcm(a, b));
    return 0;
}
