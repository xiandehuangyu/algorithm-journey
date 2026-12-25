// 有多少个连续的一段，乘起来是负数；有多少个，乘起来是正数。没有 0
// 对应原库：class127/Code03_MultiplyPositiveNegative1.java、class127/Code03_MultiplyPositiveNegative2.java
// 测试链接：https://www.luogu.com.cn/problem/CF1215B
//
// 输入：第一行 n；第二行 n 个数，都不是 0
// 输出：两个数，负数的有几段，正数的有几段
// 样例输入：
// 5
// 5 -3 3 -1 1
// 样例输出：
// 8 7

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    // 以上一个数结尾的那些段里，a 段是正的，b 段是负的
    long long a = 0, b = 0, pos = 0, neg = 0;
    while (n--) {
        int x;
        cin >> x;
        if (x < 0) swap(a, b);  // 每一段都接上 x：x 是负的，正的都变负，负的都变正
        (x > 0 ? a : b)++;      // 还有只有 x 自己的一段
        pos += a, neg += b;
    }
    cout << neg << " " << pos << "\n";
    return 0;
}
