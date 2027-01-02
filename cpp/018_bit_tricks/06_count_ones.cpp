// 二进制里有几个 1；汉明距离
// 对应原库：class031/Code06_CountOnesBinarySystem.java
// 测试链接：https://leetcode.cn/problems/hamming-distance/
//
// 输入：两个整数 x y
// 输出：x 和 y 的二进制有几位不同
// 样例输入：
// 1 4
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
int cntOnes(unsigned n) {
    int cnt = 0;
    while (n) {
        n -= n & -n;  // 去掉最右边的 1。有几个 1，就循环几次
        cnt++;
    }
    return cnt;
}

int hammingDistance(int x, int y) {
    // 异或：不同为 1。所以有几位不同，就是 x ^ y 里有几个 1
    return cntOnes(x ^ y);
}
// ===== 提交区结束 =====

// 选学：分治。不管有几个 1，都是固定 5 步
int cntOnes2(unsigned n) {
    // 把 32 位看成 32 个小格子，每个格子里的数就是"这一格有几个 1"（0 或 1）。
    // 然后相邻两格相加，合并成更大的格子：
    //   2 位一格，存的是这 2 位里有几个 1
    //   4 位一格，存的是这 4 位里有几个 1 …… 最后 32 位一格，就是总数
    // 就像小组长统计人数报给大组长，大组长再往上报。
    // 掩码的作用是把左右两格分开，免得相加时互相干扰
    n = (n & 0x55555555) + ((n >> 1) & 0x55555555);
    n = (n & 0x33333333) + ((n >> 2) & 0x33333333);
    n = (n & 0x0f0f0f0f) + ((n >> 4) & 0x0f0f0f0f);
    n = (n & 0x00ff00ff) + ((n >> 8) & 0x00ff00ff);
    n = (n & 0x0000ffff) + ((n >> 16) & 0x0000ffff);
    return n;
}

int main() {
    int x, y;
    cin >> x >> y;
    int ans = hammingDistance(x, y);
    assert(ans == cntOnes2(x ^ y));
    // 竞赛里直接用编译器自带的函数，又短又快。long long 要用 __builtin_popcountll
    assert(ans == __builtin_popcount(x ^ y));
    cout << ans << "\n";
    return 0;
}
