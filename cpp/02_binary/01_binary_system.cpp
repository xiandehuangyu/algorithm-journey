// 二进制和位运算的基本操作演示
// 对应原库：class003/BinarySystem.java
//
// 输入：无，直接运行，对照输出和注释一起看
//
// 如果换成 long long（64 位），一定要写 1LL << 48 而不是 1 << 48：
// 因为单独的 1 是 int，只有 32 位，左移 48 位早就越界了，结果没有意义。

#include <bits/stdc++.h>
using namespace std;

// 打印 int 的 32 位二进制，左边是高位，右边是低位
void printBinary(int x) {
    for (int i = 31; i >= 0; i--) {
        // 想看第 i 位是 0 还是 1：把它移到最右边，再 & 1 只留下这一位。
        // 先转成 unsigned，移位时高位一定补 0，含义最干净。
        cout << (((unsigned)x >> i) & 1);
        // 另一种写法是 (x & (1u << i)) != 0。
        // 注意不能写成 (x & (1u << i)) == 1：第 i 位是 1 时结果是 2 的 i 次方，不一定是 1。
    }
    cout << "\n";
}

void show(const string& name, int x) {
    cout << name << " = " << x << "\n";
    printBinary(x);
}

bool returnTrue() {
    cout << "  进入了 returnTrue\n";
    return true;
}

bool returnFalse() {
    cout << "  进入了 returnFalse\n";
    return false;
}

int main() {
    cout << "===== 1. 正数、负数的二进制 =====\n";
    int a = 78;
    show("a", a);
    show("b", -6);  // 负数用补码：|b| - 1 再按位取反

    cout << "===== 2. 直接用二进制、十六进制写常量 =====\n";
    show("0b1001110", 0b1001110);
    show("0x4e", 0x4e);  // 一个十六进制位正好对应 4 个二进制位：4=0100, e=1110

    cout << "===== 3. 取反和相反数 =====\n";
    show("~a", ~a);
    show("~a + 1", ~a + 1);  // 相反数 = 取反再加 1

    cout << "===== 4. 最小值的相反数还是自己 =====\n";
    int f = INT_MIN;
    show("INT_MIN", f);
    // C++ 特有的坑：有符号整数溢出是"未定义行为"，直接写 -f 编译器可以乱来。
    // 想要 Java 那种"溢出就绕回来"的效果，要转成 unsigned 计算，再转回 int。
    show("-INT_MIN", (int)(0u - (unsigned)f));
    show("~INT_MIN + 1", (int)(~(unsigned)f + 1u));

    cout << "===== 5. 或 | 与 & 异或 ^ =====\n";
    int g = 0b0001010, h = 0b0001100;
    show("g", g);
    show("h", h);
    show("g | h", g | h);  // 有 1 就是 1
    show("g & h", g & h);  // 都是 1 才是 1
    show("g ^ h", g ^ h);  // 不同才是 1，也叫"无进位相加"

    cout << "===== 6. | & 和 || && 的区别 =====\n";
    // || && 有"短路"：左边已经能决定结果，右边就不算了。
    // | & 没有短路，两边一定都会算。
    // 变量存一下再用，这样能清楚看到两个函数是否都被调用。
    cout << "true | false：\n";
    bool t1 = returnTrue() | returnFalse();
    cout << "  结果 " << t1 << "\n";
    cout << "true || false：（右边不会执行）\n";
    bool t2 = returnTrue() || returnFalse();
    cout << "  结果 " << t2 << "\n";
    cout << "false & true：\n";
    bool t3 = returnFalse() & returnTrue();
    cout << "  结果 " << t3 << "\n";
    cout << "false && true：（右边不会执行）\n";
    bool t4 = returnFalse() && returnTrue();
    cout << "  结果 " << t4 << "\n";

    cout << "===== 7. 左移 =====\n";
    int i = 0b0011010;
    show("i", i);
    show("i << 1", i << 1);  // 整体左移，右边补 0
    show("i << 2", i << 2);
    show("i << 3", i << 3);

    cout << "===== 8. 右移 =====\n";
    // Java 有两种右移：>> 用符号位补，>>> 用 0 补。
    // C++ 只有一个 >>，补什么看类型：
    //   int 是用符号位补（等于 Java 的 >>）
    //   unsigned 是用 0 补（等于 Java 的 >>>）
    show("i >> 2", i >> 2);
    show("(unsigned)i >> 2", (int)((unsigned)i >> 2));  // 非负数两种右移一样
    int j = (int)0b11110000000000000000000000000000u;
    show("j", j);
    show("j >> 2", j >> 2);                             // 左边补 1，还是负数
    show("(unsigned)j >> 2", (int)((unsigned)j >> 2));  // 左边补 0，变成正数

    cout << "===== 9. 非负数的移位就是乘除 2 的幂 =====\n";
    int k = 10;
    cout << k << " << 1 = " << (k << 1) << "\n";
    cout << k << " << 2 = " << (k << 2) << "\n";
    cout << k << " << 3 = " << (k << 3) << "\n";
    cout << k << " >> 1 = " << (k >> 1) << "\n";
    cout << k << " >> 2 = " << (k >> 2) << "\n";
    cout << k << " >> 3 = " << (k >> 3) << "\n";
    // 上面每个移位都加了括号，因为 << 在 cout 里也是输出运算符，不加括号会被当成输出。
    // 负数不要这么用：-3 / 2 = -1（向 0 取整），-3 >> 1 = -2（向下取整），结果不同。
    cout << "-3 / 2 = " << -3 / 2 << "，-3 >> 1 = " << (-3 >> 1) << "\n";
    return 0;
}
