// 逆序二进制：把 32 位整体左右颠倒（不是 0 变 1、1 变 0）
// 对应原库：class031/Code05_ReverseBits.java
// 测试链接：https://leetcode.cn/problems/reverse-bits/
//
// 输入：一个无符号 32 位整数
// 输出：颠倒之后的无符号整数
// 样例输入：
// 43261596
// 样例输出：
// 964176192

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
uint32_t reverseBits(uint32_t n) {
    // 分治的思想，用 8 位举例，要把 abcdefgh 变成 hgfedcba：
    //   1 个一组，相邻两组交换：ba dc fe hg
    //   2 个一组，相邻两组交换：dcba hgfe
    //   4 个一组，相邻两组交换：hgfedcba
    // 32 位就再多做 8 个一组、16 个一组。
    //
    // 怎么一次交换所有的相邻组？用掩码把"左边那些组"和"右边那些组"分别挑出来，
    // 一个往右移，一个往左移，再用 | 拼起来。
    //   0xa = 1010，0x5 = 0101：挑出每 2 位里的左边 1 位、右边 1 位
    //   0xc = 1100，0x3 = 0011：挑出每 4 位里的左边 2 位、右边 2 位
    //   0xf0、0x0f：挑出每 8 位里的左边 4 位、右边 4 位
    n = ((n & 0xaaaaaaaa) >> 1) | ((n & 0x55555555) << 1);
    n = ((n & 0xcccccccc) >> 2) | ((n & 0x33333333) << 2);
    n = ((n & 0xf0f0f0f0) >> 4) | ((n & 0x0f0f0f0f) << 4);
    n = ((n & 0xff00ff00) >> 8) | ((n & 0x00ff00ff) << 8);
    n = (n >> 16) | (n << 16);
    return n;
    // 参数是无符号数，右移左边补 0，正好对应 Java 的 >>>
}
// ===== 提交区结束 =====

// 笨办法：一位一位地取出来，放到对面。用来核对上面的写法
uint32_t slow(uint32_t n) {
    uint32_t ans = 0;
    for (int i = 0; i < 32; i++) ans |= ((n >> i) & 1) << (31 - i);
    return ans;
}

int main() {
    uint32_t n;
    cin >> n;
    assert(reverseBits(n) == slow(n));
    cout << reverseBits(n) << "\n";
    return 0;
}
