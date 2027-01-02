// 特殊输入：很大的 long long、科学计数法、字符串、cin 和 getline 混用
// 对应原库：class019/Code05_Kattio.java
//
// 原库这一课讲的是：Java 的 StreamTokenizer 读很大的 long、读科学计数法会出错，要换 Kattio。
// 原因是 StreamTokenizer 内部一律先读成 double。
// C++ 的 cin / scanf 会按变量的类型去读，没有这个问题，所以不需要额外的工具类。
// 但"用 double 存大整数会丢精度"这个坑在 C++ 里同样存在，下面演示。
//
// 输入：一个大整数、一个科学计数法小数、一个单词、一整行带空格的话
// 样例输入：
// 131237128371723187
// 5.6920E+0001
// hello
// this is a whole line
// 样例输出：
// long long 读到：131237128371723187
// 经过 double 之后：131237128371723184
// 科学计数法：56.92
// 单词：hello
// 整行：[this is a whole line]

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long x;
    cin >> x;  // 超过约 21 亿（2^31-1）的整数必须用 long long
    cout << "long long 读到：" << x << "\n";
    // double 只有 53 位用来存有效数字，大约 15~16 位十进制，再多的尾数就存不下了。
    // 所以大整数千万不要用 double 中转，也不要用返回 double 的 pow 去算整数幂
    cout << "经过 double 之后：" << (long long)(double)x << "\n";

    double d;
    cin >> d;  // 5.6920E+0001 就是 5.6920 * 10^1
    cout << "科学计数法：" << d << "\n";

    string word;
    cin >> word;  // 遇到空格或换行就停
    cout << "单词：" << word << "\n";

    // cin >> 读完单词后，后面的换行符还留在输入里。
    // 如果直接 getline，读到的是单词后面剩下的那个空行，这是非常常见的 bug。
    // cin >> ws 的作用：把接下来的空白字符（空格、换行）全部跳过
    string line;
    getline(cin >> ws, line);
    cout << "整行：[" << line << "]\n";
    return 0;
}
