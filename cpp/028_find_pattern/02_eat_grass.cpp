// n 份草，A 和 B 轮流吃，A 先。每次吃的数量必须是 4 的幂（1、4、16……），谁吃完最后一份谁赢
// 对应原库：class042/Code02_EatGrass.java
//
// 输入：一个整数 n（0 <= n <= 1e9。n = 0 时，A 没有草可吃，算 B 赢）
// 输出：A 或 B
// 样例输入：
// 7
// 样例输出：
// B

#include <bits/stdc++.h>
using namespace std;

// 剩下 rest 份草，轮到我吃，我能不能赢
// 不需要记住现在轮到 A 还是 B：两个人的规则一样，只看"轮到谁谁能赢"就够了，比原库的写法少一个参数
bool f(int rest) {
    if (rest == 0) return false;  // 上一个人刚好吃完，我输了
    for (int p = 1; p <= rest; p *= 4) {
        if (!f(rest - p)) return true;  // 只要有一种吃法，能让对手输，我就赢
    }
    return false;  // 怎么吃，对手都能赢
}

string win(int n) { return n % 5 == 0 || n % 5 == 2 ? "B" : "A"; }

int main() {
    int n;
    cin >> n;
    cout << win(n) << "\n";
    for (int i = 0; i <= 30; i++) assert(win(i) == (f(i) ? "A" : "B"));
    return 0;
}
