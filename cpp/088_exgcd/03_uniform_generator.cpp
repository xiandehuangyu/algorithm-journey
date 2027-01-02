// 从 0 开始，每次加 step，再对 mod 取余。0 到 mod - 1，能不能每个数都得到
// 对应原库：class139/Code03_UniformGenerator.java
// 测试链接：https://www.luogu.com.cn/problem/UVA408
// 测试链接：https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=349
//
// 输入：每行 step mod（最大 100000），读到文件结束
// 输出：step 占 10 格，mod 占 10 格，4 个空格，再是 Good Choice（能）或者 Bad Choice（不能），后面空一行
// 样例输入：
// 3 5
// 15 20
// 样例输出：
//          3         5    Good Choice
//
//         15        20    Bad Choice

#include <iomanip>
#include <iostream>
using namespace std;

int gcd_(int a, int b) { return b == 0 ? a : gcd_(b, a % b); }

int main() {
    int step, mod;
    while (cin >> step >> mod) {
        // 走了 x 步，绕了 y 圈，就在 step * x - mod * y。这样能得到的，是最大公约数的倍数
        // 最大公约数是 1，才能每个都得到
        cout << setw(10) << step << setw(10) << mod << "    ";
        cout << (gcd_(step, mod) == 1 ? "Good Choice" : "Bad Choice") << "\n\n";
    }
    return 0;
}
