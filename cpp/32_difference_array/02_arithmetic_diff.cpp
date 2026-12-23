// 一开始 n 个数都是 0。m 次操作，每次给 l 到 r 依次加上一个等差数列，第一项是 s，最后一项是 e。
// 所有操作做完后，输出所有数的异或和，以及最大值
// 对应原库：class047/Code02_ArithmeticSequenceDifference.java
// 测试链接：https://www.luogu.com.cn/problem/P4231
//
// 输入：第一行 n m；接下来 m 行，每行 l r s e
//       1 <= n <= 1e7，1 <= m <= 3e5，1 <= l < r <= n，所有的输入、输出都在 0 到 9e18 之间
// 输出：一行两个数，异或和、最大值
// 样例输入：
// 5 2
// 1 5 2 10
// 2 4 1 1
// 样例输出：
// 3 10

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

const int N = 10000005;
// 用 unsigned long long，是因为中间过程会超过 long long。比如 s = 0，e = 9e18，r = l + 1，那么 d + e = 1.8e19。
// 有符号的数，溢出是未定义行为；无符号的数，溢出规定为"对 2^64 取余"，
// 加减怎么溢出都没关系，只要最后真正的答案在范围内，结果就是对的
ull d2[N];

// 题目要求不能用 cin。这是第 09 章的快读：一次读进来一大块，再自己拼成数字
int gc() {
    static char buf[1 << 16];
    static int len = 0, pos = 0;
    if (pos == len) {
        len = fread(buf, 1, sizeof(buf), stdin), pos = 0;
        if (len == 0) return -1;
    }
    return buf[pos++];
}

ll read() {
    int c = gc();
    while (c != -1 && c < '0') c = gc();  // 跳过空格和换行。输入里没有负数，不用判断负号
    ll x = 0;
    while (c >= '0') x = x * 10 + (c - '0'), c = gc();
    return x;
}

// 给 l..r 加上首项 s、末项 e、公差 d 的等差数列，只需要改四个位置，之后做两次前缀和
void add(int l, int r, ll s, ll e, ll d) {
    d2[l] += s;
    d2[l + 1] += (ull)d - s;
    d2[r + 1] -= (ull)d + e;
    d2[r + 2] += e;
}

int main() {
    int n = read(), m = read();
    while (m--) {
        int l = read(), r = read();
        ll s = read(), e = read();
        // 公差可能是负数，所以这里必须用有符号的数来除，不能用 ull
        add(l, r, s, e, (e - s) / (r - l));
    }
    // 两次前缀和放在一个循环里做。a 是第一次前缀和（一次差分），b 是第二次前缀和（真正的数）
    ull a = 0, b = 0, x = 0, mx = 0;
    for (int i = 1; i <= n; i++) {
        a += d2[i];
        b += a;
        x ^= b;
        mx = max(mx, b);
    }
    printf("%llu %llu\n", x, mx);
    return 0;
}
