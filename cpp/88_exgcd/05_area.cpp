// 机器人从 (0, 0) 出发，走 n 段直线，每一段横着走 dx、竖着走 dy，最后回到 (0, 0)，路线不会交叉，逆时针绕一圈
// 围出来的多边形：里面有几个格点，边上有几个格点，面积是多少
// 对应原库：class140/Code04_Area.java
// 测试链接：http://poj.org/problem?id=1265
//
// 输入：第一行 T，有几组数据；每组先是 n（3 到 100），接着 n 行，每行 dx dy，绝对值不超过 100
// 输出：每组先打印 Scenario #几:，下一行是三个数：里面几个、边上几个、面积（一位小数），后面空一行
// 样例输入：
// 1
// 7
// 5 0
// 1 3
// -2 2
// -1 0
// 0 -3
// -3 1
// 0 -3
// 样例输出：
// Scenario #1:
// 12 16 19.0

#include <cstdlib>
#include <iostream>
using namespace std;

int gcd_(int a, int b) { return b == 0 ? a : gcd_(b, a % b); }

int main() {
    int T;
    cin >> T;
    for (int t = 1; t <= T; t++) {
        int n, x = 0, y = 0;
        int edge = 0, s = 0;  // 边上有几个格点；面积的 2 倍
        cin >> n;
        for (int i = 1; i <= n; i++) {
            int dx, dy;
            cin >> dx >> dy;
            // 这一段有 gcd + 1 个点，两头的点，会和前后两段重复，所以每段只算 gcd 个
            edge += gcd_(abs(dx), abs(dy));
            s += x * (y + dy) - (x + dx) * y;  // 原点和这一段，围成的三角形，面积的 2 倍
            x += dx;
            y += dy;
        }
        // 面积 = 里面的点 + 边上的点 / 2 - 1，两边都乘 2，就没有小数了
        int in = (s - edge + 2) / 2;
        cout << "Scenario #" << t << ":\n";
        cout << in << " " << edge << " " << s / 2 << (s % 2 ? ".5" : ".0") << "\n\n";
    }
    return 0;
}
