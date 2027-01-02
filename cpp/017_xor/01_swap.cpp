// 用异或交换两个数（知道就行，不推荐用）
// 对应原库：class030/Code01_SwapExclusiveOr.java
//
// 输入：两个整数 a b
// 输出：第一行：交换后的 a b；第二行：演示同一个位置自己和自己交换会出错
// 样例输入：
// -2323 10
// 样例输出：
// 10 -2323
// 自己和自己交换：3 变成了 0

#include <bits/stdc++.h>
using namespace std;

void xorSwap(int& a, int& b) {
    // 设原来 a = 甲，b = 乙
    a = a ^ b;  // a = 甲^乙，b = 乙
    b = a ^ b;  // b = 甲^乙^乙 = 甲
    a = a ^ b;  // a = 甲^乙^甲 = 乙
}

int main() {
    int a, b;
    cin >> a >> b;
    xorSwap(a, b);
    cout << a << " " << b << "\n";

    // 为什么不推荐？如果 a 和 b 是同一块内存（比如 arr[i] 和 arr[j] 且 i == j），
    // 第一句就变成了 x ^ x = 0，数据直接没了。
    // 注意：两个不同的位置、但值相等，是没问题的
    int arr[] = {3, 5};
    xorSwap(arr[0], arr[0]);
    cout << "自己和自己交换：3 变成了 " << arr[0] << "\n";
    // 平时就用标准库的 swap(a, b)，又快又安全
    return 0;
}
