// 二分搜索 1：有序数组中，num 存在吗？
// 对应原库：class006/Code01_FindNumber.java
//
// 输入：无，main 里是对数器（对数器见第 03 章），直接运行即可
// 输出：测试通过 / 出错

#include <bits/stdc++.h>
using namespace std;

const int N = 105;
int n, a[N];

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
int rnd(int l, int r) { return l + rng() % (r - l + 1); }

// 暴力：从头看到尾，慢但一定对
bool brute(int num) {
    for (int i = 0; i < n; i++)
        if (a[i] == num) return true;
    return false;
}

// 二分：答案如果存在，一定在 [l, r] 里。每次看中间，砍掉不可能的一半
bool exist(int num) {
    int l = 0, r = n - 1;
    // 为什么是 l <= r？l == r 时范围里还有 1 个数没看，不能停
    // 空数组时 r = -1，循环不会进去，直接返回 false，不用特判
    while (l <= r) {
        // 为什么不写 (l + r) / 2？l、r 都很大时 l + r 会超过 int 上限而溢出
        int m = l + (r - l) / 2;
        if (a[m] == num) return true;
        if (a[m] > num) r = m - 1;  // 中间都比 num 大，右半边更大，全不要了
        else l = m + 1;             // 中间都比 num 小，左半边更小，全不要了
        // 必须是 m-1 / m+1：m 已经看过了，不排除它的话，范围可能不再缩小，变成死循环
    }
    return false;
}

int main() {
    const int TIMES = 200000;
    for (int t = 1; t <= TIMES; t++) {
        n = rnd(0, 30);
        for (int i = 0; i < n; i++) a[i] = rnd(1, 50);
        sort(a, a + n);  // 二分的前提：有序
        int num = rnd(0, 51);
        // 同时和标准库 binary_search 对比
        if (exist(num) != brute(num) || exist(num) != binary_search(a, a + n, num)) {
            cout << "出错了！num = " << num << "，数组：";
            for (int i = 0; i < n; i++) cout << a[i] << " ";
            cout << "\n";
            return 0;
        }
    }
    cout << "测试通过，共 " << TIMES << " 组\n";
    return 0;
}
