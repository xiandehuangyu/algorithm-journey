// 一共 n 颗石子，两个人轮流拿。先手第一次想拿几颗都行，以后每次最少拿 1 颗，最多拿对手上一次的 2 倍
// 拿到最后一颗的人赢。先手第一次最少拿几颗，能保证赢
// 对应原库：class095/Code05_FibonacciGame.java
// 测试链接：https://www.luogu.com.cn/problem/P6487 （整个文件直接提交）
//
// 输入：一个整数 n，最大 10 的 15 次方
// 输出：先手第一次最少拿几颗
// 样例输入：
// 12
// 样例输出：
// 1

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;
    vector<long long> f = {1, 2};
    while (f.back() < n) f.push_back(f[f.size() - 1] + f[f.size() - 2]);
    // 从大到小，能减就减，把 n 拆成几个斐波那契数。最后减的那个最小，就是答案
    // 这样拆，不会有两个相邻的：减掉 f[i] 以后，剩下的一定比 f[i - 1] 小
    // 不相邻，大的就比小的 2 倍还多。先手拿走最小的，后手就不能一次拿完下一段
    long long ans = 0;
    for (int i = (int)f.size() - 1; i >= 0; i--)
        if (f[i] <= n) {
            ans = f[i];
            n -= f[i];
        }
    cout << ans << "\n";
    return 0;
}
