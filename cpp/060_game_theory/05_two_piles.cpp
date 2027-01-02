// 两堆石子，a 颗和 b 颗，两个人轮流拿，每次选一堆，拿 1 到 m 颗，拿到最后一颗的人赢。谁赢
// 对应原库：class096/Code03_TwoStonesBashGame.java、class096/Code01_BashGameSG.java、class096/Code02_NimGameSG.java
// 测试链接：无
//
// 输入：一行，a、b、m
// 输出：先手赢输出 First，后手赢输出 Second
// 样例输入：
// 7 10 3
// 样例输出：
// First

#include <bits/stdc++.h>
using namespace std;

// 一堆石子，每次拿 1 到 m 颗。sg[i] 是还剩 i 颗时的 SG 值：
// 走一步能到的局面，它们的 SG 值里，没出现过的最小的自然数
vector<int> sgTable(int n, int m) {
    vector<int> sg(n + 1);
    for (int i = 1; i <= n; i++) {
        vector<bool> seen(m + 1);  // 每个 i 都要重新记。最多 m 种走法，所以 SG 值不会超过 m
        for (int j = 1; j <= min(i, m); j++) seen[sg[i - j]] = true;
        while (seen[sg[i]]) sg[i]++;
    }
    return sg;
}

int main() {
    int a, b, m;
    cin >> a >> b >> m;
    vector<int> sg = sgTable(max(a, b), m);
    bool win = (sg[a] ^ sg[b]) != 0;  // 两堆是两个小游戏，SG 值异或起来
    // 把 sg 打印出来，能看到 sg[i] 就是 i % (m + 1)，所以不用算表也行
    assert(win == (a % (m + 1) != b % (m + 1)));
    // m 很大的时候，想拿几颗都行，就变成了 Nim。这时 sg[i] = i，所以 Nim 是直接把颗数异或起来
    cout << (win ? "First" : "Second") << "\n";
    return 0;
}
