// n 堆石子，两个人轮流拿，每次选一堆，拿走任意多颗（至少 1 颗）。拿到最后一颗的人输。先手能不能赢
// 对应原库：class095/Code04_AntiNimGame.java
// 测试链接：https://www.luogu.com.cn/problem/P4279 （整个文件直接提交）
//
// 输入：第一行 t，表示有几组；每组第一行 n，第二行 n 个数，是每堆有几颗
// 输出：每组一行，先手赢输出 John，后手赢输出 Brother
// 样例输入：
// 2
// 3
// 3 5 1
// 1
// 1
// 样例输出：
// John
// Brother

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, x = 0, big = 0;  // big：有几堆不止 1 颗
        cin >> n;
        while (n--) {
            int a;
            cin >> a;
            x ^= a;
            big += a > 1;
        }
        // 有一堆不止 1 颗：和普通的 Nim 一样，x 不是 0，先手赢
        // 每堆都是 1 颗：没得选，一人拿一堆。有偶数堆（x 是 0）时，最后一颗是后手拿的，先手赢
        bool win = big ? x != 0 : x == 0;
        cout << (win ? "John" : "Brother") << "\n";
    }
    return 0;
}
