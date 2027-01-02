// 快读快写：数据量特别大（百万级以上）时用，竞赛俗称"卡常"
// 对应原库：class019/Code06_FastReaderWriter.java
//
// 输入：第一行 n，第二行 n 个整数（可以是负数，long long 范围）
// 输出：第一行原样输出这 n 个数，第二行输出它们的和
// 样例输入：
// 4
// 10 -3 0 9000000000
// 样例输出：
// 10 -3 0 9000000000
// 9000000007
//
// 注意：在终端手动输入时，要用 Ctrl+D（Linux/Mac）或 Ctrl+Z 回车（Windows）表示输入结束，
// 或者用文件重定向 ./a < in.txt，因为 fread 会尽量把缓冲区读满才返回。

#include <bits/stdc++.h>
using namespace std;

// 为什么能变快？每次向系统要数据都有固定开销。
// 一次要一大块（64KB）放在自己的数组里，再慢慢从数组里取，就把这个开销摊薄到几乎没有。
const int BUF = 1 << 16;
char ibuf[BUF], obuf[BUF];
size_t ipos = 0, ilen = 0, opos = 0;

// 取一个字符，自己的缓冲区用完了才去系统再要一块。返回 -1 表示没有数据了
int readChar() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, BUF, stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return ibuf[ipos++];
}

long long readInt() {
    int c = readChar();
    // 跳过空格、换行等无关字符
    while (c != -1 && c != '-' && (c < '0' || c > '9')) c = readChar();
    bool neg = c == '-';
    if (neg) c = readChar();
    // 用 unsigned 来累加：long long 最小值的绝对值比最大值多 1，用 long long 存不下
    unsigned long long x = 0;
    // 数字是一位一位的字符，每来一位，之前的整体乘 10 再加上它：1 → 12 → 123
    while (c >= '0' && c <= '9') x = x * 10 + (c - '0'), c = readChar();
    return neg ? 0ull - x : x;
}

void flushOut() {
    fwrite(obuf, 1, opos, stdout);
    opos = 0;
}

void writeChar(char c) {
    if (opos == BUF) flushOut();
    obuf[opos++] = c;
}

void writeInt(long long x) {
    if (x < 0) writeChar('-');
    // 转成 unsigned 再取负，这样最小的 long long（取负会溢出）也能正确输出
    unsigned long long y = x < 0 ? 0ull - (unsigned long long)x : x;
    char tmp[20];
    int len = 0;
    // %10 先拿到的是个位，顺序是反的，所以先存起来再倒着输出。
    // 用 do-while 是因为 y 是 0 时也要输出一个 '0'
    do tmp[len++] = '0' + y % 10, y /= 10; while (y);
    while (len) writeChar(tmp[--len]);
}

int main() {
    int n = readInt();
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        long long x = readInt();
        sum += x;
        writeInt(x);
        writeChar(i == n - 1 ? '\n' : ' ');
    }
    writeInt(sum);
    writeChar('\n');
    flushOut();  // 千万别忘！不刷出去，最后留在缓冲区里的内容就丢了
    return 0;
}
