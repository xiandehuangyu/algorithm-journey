// 两个人轮流从 1 到 n 里选数，选过的不能再选。所有选过的数加起来，谁先让它达到 m，谁就赢。两个人都很聪明，先选的能不能赢
// 对应原库：class080/Code01_CanIWin.java
// 测试链接：https://leetcode.cn/problems/can-i-win/
//
// 输入：一行，n 和 m
// 输出：能赢输出 true，不能输出 false
// 样例输入：
// 10 11
// 样例输出：
// false

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
vector<signed char> dp;  // 每种情况算过没有：0 没算过，1 能赢，-1 不能赢

// s 的第 i 位是 1，表示数字 i + 1 已经被选了。还差 rest 达到目标。现在要选的人，能不能赢
// 只用 s 当 dp 的下标：选了哪些数定了，加起来是多少就定了，rest 也就定了
bool f(int n, int s, int rest) {
    if (dp[s]) return dp[s] == 1;
    bool win = false;
    for (int i = 0; i < n && !win; i++) {
        if (s >> i & 1) continue;  // 选过了
        // 选 i + 1 就达到了，或者选完以后对方不能赢，那么我就能赢
        if (i + 1 >= rest || !f(n, s | 1 << i, rest - (i + 1))) win = true;
    }
    dp[s] = win ? 1 : -1;
    return win;
}

bool canIWin(int maxChoosableInteger, int desiredTotal) {
    int n = maxChoosableInteger;
    if (desiredTotal <= 0) return true;               // 题目规定
    if (n * (n + 1) / 2 < desiredTotal) return false;  // 全部选完也达不到，没有人赢
    dp.assign(1 << n, 0);
    return f(n, 0, desiredTotal);
}
// ===== 提交区结束 =====

int main() {
    int n, m;
    cin >> n >> m;
    cout << (canIWin(n, m) ? "true" : "false") << "\n";
    return 0;
}
