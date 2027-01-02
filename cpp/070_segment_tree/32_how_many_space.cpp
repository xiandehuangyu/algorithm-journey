// 线段树有 n 个数，格子的编号最大会到几？试一遍，看看为什么要开 4 倍
// 对应原库：class110/HowManySpace.java
//
// 输入：无，直接运行
// 输出：n 从 1 试到 10000，每个都算出最大的编号，看看是 n 的几倍
// 样例输出：
// n = 5，最大的编号是 9
// n = 8，最大的编号是 15
// n = 10，最大的编号是 25
// 试到 10000，倍数最大的是 n = 8256，编号到了 32513，是 3.9381 倍

#include <bits/stdc++.h>
using namespace std;

// 第 i 格管着 l 到 r，它下面最大的编号是几。和建树走的路一模一样，只是不存东西
int biggest(int i, int l, int r) {
    if (l == r) return i;
    int mid = (l + r) >> 1;
    return max(biggest(i << 1, l, mid), biggest(i << 1 | 1, mid + 1, r));
}

int main() {
    for (int n : {5, 8, 10}) cout << "n = " << n << "，最大的编号是 " << biggest(1, 1, n) << "\n";
    int best = 1;
    for (int n = 1; n <= 10000; n++)
        if ((double)biggest(1, 1, n) / n > (double)biggest(1, 1, best) / best) best = n;
    int id = biggest(1, 1, best);
    cout << "试到 10000，倍数最大的是 n = " << best << "，编号到了 " << id << "，是 " << fixed << setprecision(4) << (double)id / best << " 倍\n";
    return 0;
}
