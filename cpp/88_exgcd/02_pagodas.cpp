// n 座塔，编号 1 到 n，a 号和 b 号已经修好了。两个人轮流修
// 每次选两座修好的塔 j 和 k，去修 j + k 号，或者 j - k 号。修好的不能再修。轮到谁，没有塔可以修了，谁就输
// 对应原库：class139/Code02_Pagodas.java
// 测试链接：https://acm.hdu.edu.cn/showproblem.php?pid=5512
//
// 输入：第一行 T，有几组数据；接着 T 行，每行 n a b（n 最大 20000，a 和 b 不一样）
// 输出：每组一行，先手赢是 Yuwgna，后手赢是 Iaka
// 样例输入：
// 3
// 2 1 2
// 3 1 3
// 10 6 8
// 样例输出：
// Case #1: Iaka
// Case #2: Yuwgna
// Case #3: Yuwgna

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    for (int t = 1; t <= T; t++) {
        int n, a, b;
        cin >> n >> a >> b;
        // 编号是最大公约数的倍数的，最后一定全都修好，不管怎么选。别的一座也修不了
        int cnt = n / gcd(a, b);
        // 已经修好了 2 座，还要修 cnt - 2 座，和 cnt 的单双一样。单数次，最后一次是先手修的
        cout << "Case #" << t << ": " << (cnt % 2 == 1 ? "Yuwgna" : "Iaka") << "\n";
    }
    return 0;
}
