// n 个砝码，每个是 1、2 或者 3 克，只知道有些砝码谁重谁轻。把 A、B 放在天平左边，再选两个放在右边。
// 有几种选法，一定是左边重；几种，一定一样重；几种，一定是右边重（说不准的不算）
// 对应原库：class142/Code05_Balance.java
// 测试链接：https://www.luogu.com.cn/problem/P2474
//
// 输入：第一行 n A B（n 最大 50）；接着 n 行，每行 n 个字符，第 i 行第 j 个：+ 是 i 比 j 重，- 是轻，= 是一样重，? 是不知道
// 输出：三个数，左边重、一样重、右边重，各有几种选法
// 样例输入：
// 6 2 5
// ?+????
// -?+???
// ?-????
// ????+?
// ???-?+
// ????-?
// 样例输出：
// 1 4 1

#include <bits/stdc++.h>
using namespace std;

const int N = 55;
int n, A, B, d[N][N];  // d[i][j]：i 最多比 j 重几克

int main() {
    cin >> n >> A >> B;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) {
            char ch;
            cin >> ch;
            if (i == j || ch == '=') d[i][j] = 0;
            else if (ch == '-') d[i][j] = -1;  // i 比 j 轻，至少轻 1 克
            else d[i][j] = 2;                  // 都是 1 到 3 克，再重也只能重 2 克
        }
    // i 最多比 k 重这么多，k 最多比 j 重那么多，加起来，i 就不可能比 j 更重了（Floyd）
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    int c1 = 0, c2 = 0, c3 = 0;
    for (int i = 1; i <= n; i++)
        for (int j = i + 1; j <= n; j++) {
            if (i == A || i == B || j == A || j == B) continue;
            // 左边减右边，可以写成 (A - i) + (B - j)，也可以写成 (A - j) + (B - i)，两个上限，取小的
            int l = min(d[A][i] + d[B][j], d[A][j] + d[B][i]);  // 左边最多比右边重几克
            int r = min(d[i][A] + d[j][B], d[i][B] + d[j][A]);  // 右边最多比左边重几克
            if (r < 0) c1++;                                    // 右边最多，都还是比左边轻
            else if (l < 0) c3++;
            else if (l == 0 && r == 0) c2++;  // 谁也不能比谁重
        }
    cout << c1 << " " << c2 << " " << c3 << "\n";
    return 0;
}
