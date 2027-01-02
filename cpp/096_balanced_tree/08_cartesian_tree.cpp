// 1～n 排成一排，第 i 个位置上的数是 p[i]。建一棵树，第 i 个点就是第 i 个位置：
// 看位置，左小右大；看数，头最小。求每个点的左孩子、右孩子
// 对应原库：class151/Code01_DescartesTree1.java、class151/Code01_DescartesTree2.java
// 测试链接：https://www.luogu.com.cn/problem/P5854
//
// 输入：第一行 n（最大 10^7）。第二行 n 个数，1～n 每个一次
// 输出：两个数。i × (左孩子 + 1) 全部异或起来是多少，i × (右孩子 + 1) 全部异或起来是多少
// 样例输入：
// 5
// 4 1 3 2 5
// 样例输出：
// 19 21

#include <bits/stdc++.h>
using namespace std;

const int N = 10000005;

int a[N];
int ls[N], rs[N];  // 左孩子、右孩子是第几个位置，0 表示没有
int st[N], top;    // 栈：从头开始，一直往右走的那条路

// 1000 万个数，用第 09 章的快读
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

// 从左到右，一个一个放进来。新来的位置最靠右，所以只会接在最右边那条路上
void build(int n) {
    for (int i = 1; i <= n; i++) {
        int last = 0;
        // 比我大的，都弹出来，到我的左边去
        while (top && a[st[top]] > a[i]) last = st[top--];
        ls[i] = last;              // 最后弹出来的，是那一块的头
        if (top) rs[st[top]] = i;  // 没弹出来的，最下面的那个，让我当右孩子
        st[++top] = i;
    }
}

int main() {
    int n = read();
    for (int i = 1; i <= n; i++) a[i] = read();
    build(n);
    long long x = 0, y = 0;
    for (int i = 1; i <= n; i++) {
        x ^= (long long)i * (ls[i] + 1);
        y ^= (long long)i * (rs[i] + 1);
    }
    cout << x << " " << y << "\n";
    return 0;
}
