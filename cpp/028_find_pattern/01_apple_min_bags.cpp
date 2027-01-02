// 有能装 8 个和 6 个苹果的袋子，每个袋子都必须装满。买 n 个苹果，最少用几个袋子，做不到输出 -1
// 对应原库：class042/Code01_AppleMinBags1.java、Code01_AppleMinBags2.java
// 测试链接：https://www.nowcoder.com/practice/73e0552b78474a9086781e47f4e01d73
//
// 输入：一个整数 n
// 输出：最少的袋子数，或者 -1
// 样例输入：
// 20
// 样例输出：
// 3

#include <bits/stdc++.h>
using namespace std;

// 暴力：每次试着用一个 8 的，或者一个 6 的。只用来打表，n 稍微大一点就很慢
const int INF = 1e9;
int f(int rest) {
    if (rest < 0) return INF;  // 装不满，这条路不行。用一个很大的数表示，取 min 时自然不会选它
    if (rest == 0) return 0;
    return min(f(rest - 8), f(rest - 6)) + 1;  // INF 加 1 几百次也到不了 int 的上限，所以不用特判
}

int brute(int n) {
    int ans = f(n);
    return ans >= INF ? -1 : ans;
}

// 看着表写出来的。开头的几个没有规律，直接列出来；18 以后，每 8 个数一组，每组多一个袋子
int bags(int n) {
    if (n % 2) return -1;
    if (n < 18) {
        if (n == 0) return 0;
        if (n == 6 || n == 8) return 1;
        if (n == 12 || n == 14 || n == 16) return 2;
        return -1;
    }
    return (n - 18) / 8 + 3;
}

int main() {
    int n;
    cin >> n;
    cout << bags(n) << "\n";
    // 规律是看出来的，不是证明出来的，所以一定要和暴力对比
    for (int i = 0; i <= 100; i++) assert(bags(i) == brute(i));
    return 0;
}
