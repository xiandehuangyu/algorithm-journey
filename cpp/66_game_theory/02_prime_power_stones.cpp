// 一共 n 颗石子，两个人轮流拿，每次拿的数量，必须是一个质数的几次方（1、2、3、4、5、7、8、9、11……）
// 拿到最后一颗的人赢。先手能不能赢
// 对应原库：class095/Code02_PrimePowerStones.java
// 测试链接：https://www.luogu.com.cn/problem/P4018 （整个文件直接提交）
//
// 输入：第一行 t，表示有几组；接下来 t 行，每行一个 n
// 输出：每组一行，先手赢输出 October wins!，后手赢输出 Roy wins!
// 样例输入：
// 2
// 14
// 12
// 样例输出：
// October wins!
// Roy wins!

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        // 1、2、3、4、5 都能拿，所以不是 6 的倍数时，先手能把余数拿走，给对手留下 6 的倍数
        // 6 的倍数里有 2 和 3 两种质数，不会是一个质数的几次方，所以对手拿完，一定不是 6 的倍数
        cout << (n % 6 ? "October wins!" : "Roy wins!") << "\n";
    }
    return 0;
}
