// n 堆石子，两个人轮流拿，每次选一堆，拿走任意多颗（至少 1 颗）。没有石子可以拿的人输。先手能不能赢
// 对应原库：class095/Code03_NimGame.java
// 测试链接：https://www.luogu.com.cn/problem/P2197 （整个文件直接提交）
//
// 输入：第一行 t，表示有几组；每组第一行 n，第二行 n 个数，是每堆有几颗
// 输出：每组一行，能赢输出 Yes，不能输出 No
// 样例输入：
// 2
// 3
// 3 4 5
// 3
// 1 4 5
// 样例输出：
// Yes
// No

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, x = 0;
        cin >> n;
        while (n--) {
            int a;
            cin >> a;
            x ^= a;
        }
        // x 是 0：不管怎么拿，都会变成不是 0
        // x 不是 0：一定有一种拿法，把 0 留给对手
        // 全部拿完的时候 x 是 0，所以拿到 0 的人，会一直拿到 0，最后没有石子可以拿
        cout << (x ? "Yes" : "No") << "\n";
    }
    return 0;
}
