// n 个节点，高度不超过 m 的二叉树，一共有多少种不同的样子，对 10^9 + 7 取余
// 对应原库：class067/Code05_NodenHeightNotLargerThanm.java
// 测试链接：https://www.nowcoder.com/practice/aaefe5896cce4204b276e213e725f3ea （整个文件直接提交）
//
// 输入：一行两个整数 n m（1 <= n, m <= 50），可能有多行，读到文件结束
// 输出：每行一个答案
// 样例输入：
// 3 3
// 3 2
// 样例输出：
// 5
// 1

#include <bits/stdc++.h>
using namespace std;

const int N = 51, MOD = 1000000007;
long long f[N][N];  // f[i][j]：i 个节点，高度不超过 j，有多少种

int main() {
    // 0 个节点是空树，算 1 种，不管高度限制是多少。有节点但是高度不能超过 0，是 0 种，全局数组本来就是 0
    for (int j = 0; j < N; j++) f[0][j] = 1;
    // f[i][j] 用到的，节点更少，高度也更小，所以都从小到大填就行，两层循环谁在外面都可以
    for (int j = 1; j < N; j++)
        for (int i = 1; i < N; i++)
            for (int k = 0; k < i; k++)  // 根占 1 个，左边 k 个，右边就是 i - 1 - k 个。左右可以随便搭配，所以是乘
                f[i][j] = (f[i][j] + f[k][j - 1] * f[i - 1 - k][j - 1]) % MOD;
    // 所有的答案先算好，不管问多少次，都是直接查
    int n, m;
    while (cin >> n >> m) cout << f[n][m] << "\n";
    return 0;
}
