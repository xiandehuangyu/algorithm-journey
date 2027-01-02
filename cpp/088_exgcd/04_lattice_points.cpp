// 横竖都是整数的点，叫格点。给两个格点，连成一条线段，这条线段上一共有几个格点（两头也算）
// 对应原库：class140/Code03_HowManyPoints.java
// 测试链接：https://lightoj.com/problem/how-many-points
//
// 输入：第一行 T，有几组数据；接着 T 行，每行 x1 y1 x2 y2，绝对值不超过 10^9
// 输出：每组一行，有几个格点
// 样例输入：
// 2
// 0 0 12 8
// -1 3 5 3
// 样例输出：
// Case 1: 5
// Case 2: 7

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    for (int t = 1; t <= T; t++) {
        ll x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        // 横着一共走 dx，竖着一共走 dy，最多能平均分成几小段，每段走的都是整数？就是它们的最大公约数
        ll g = gcd(abs(x1 - x2), abs(y1 - y2));
        cout << "Case " << t << ": " << g + 1 << "\n";  // g 段，有 g + 1 个点
    }
    return 0;
}
