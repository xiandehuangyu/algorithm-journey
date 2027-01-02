// 对每个位置，求右边第一个比它大的数的下标（从 1 开始）。没有就是 0
// 对应原库：class052/Code06_MonotonicStackLuogu.java
// 测试链接：https://www.luogu.com.cn/problem/P5788
//
// 输入：第一行 n；第二行 n 个整数（1 <= n <= 3e6，1 <= 每个数 <= 1e9）
// 输出：一行 n 个数
// 样例输入：
// 5
// 1 4 2 3 5
// 样例输出：
// 2 5 4 5 0

#include <bits/stdc++.h>
using namespace std;

const int N = 3000005;
int a[N], stk[N], ans[N];

// 300 万个数，用第 09 章的快读
int gc() {
    static char buf[1 << 16];
    static int len = 0, pos = 0;
    if (pos == len) {
        len = fread(buf, 1, sizeof(buf), stdin), pos = 0;
        if (len == 0) return -1;
    }
    return buf[pos++];
}

int read() {
    int c = gc();
    while (c != -1 && c < '0') c = gc();
    int x = 0;
    while (c >= '0') x = x * 10 + (c - '0'), c = gc();
    return x;
}

int main() {
    int n = read(), top_ = 0;
    for (int i = 1; i <= n; i++) a[i] = read();
    for (int i = 1; i <= n; i++) {
        while (top_ && a[stk[top_ - 1]] < a[i]) ans[stk[--top_]] = i;
        stk[top_++] = i;
    }
    // 输出也有 300 万个数，先拼成一个长字符串，再一次性输出
    string out;
    for (int i = 1; i <= n; i++) out += to_string(ans[i]), out += i < n ? ' ' : '\n';
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
