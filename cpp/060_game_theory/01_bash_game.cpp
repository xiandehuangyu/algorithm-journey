// 一共 n 颗石子，两个人轮流拿，每次拿 1 到 m 颗，拿到最后一颗的人赢。两个人都很聪明，谁赢
// 对应原库：class095/Code01_BashGame.java
// 测试链接：无（m 固定是 3 的时候，就是力扣 292：https://leetcode.cn/problems/nim-game/ ）
//
// 输入：一行，n 和 m
// 输出：先手赢输出 First，后手赢输出 Second
// 样例输入：
// 10 3
// 样例输出：
// First

#include <bits/stdc++.h>
using namespace std;

// 笨办法，用来打表：win[i] 是还剩 i 颗时，轮到的人能不能赢
vector<bool> winTable(int n, long long m) {
    vector<bool> win(n + 1);  // win[0] 是 false：最后一颗已经被对手拿走了
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= i && j <= m; j++)
            if (!win[i - j]) win[i] = true;  // 拿 j 颗，留给对手的是必败
    return win;
}

// 看表找到的规律：还剩 m + 1 的倍数时，轮到谁，谁输
// 因为不管他拿几颗 x，另一个人都拿 m + 1 - x 颗，每一轮正好拿走 m + 1 颗
bool firstWins(long long n, long long m) { return n % (m + 1) != 0; }

int main() {
    long long n, m;
    cin >> n >> m;
    cout << (firstWins(n, m) ? "First" : "Second") << "\n";
    // 用笨办法核对规律
    vector<bool> win = winTable(100, m);
    for (int i = 0; i <= 100; i++) assert(win[i] == firstWins(i, m));
    return 0;
}
