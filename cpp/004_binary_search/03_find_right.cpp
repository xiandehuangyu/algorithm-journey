// 二分搜索 3：有序数组中，<= num 的最右位置（没有就返回 -1）
// 对应原库：class006/Code03_FindRight.java
//
// 例：[1, 2, 2, 2, 5]，num = 2 → 下标 3；num = 4 → 下标 3；num = 0 → -1
//
// 输入：无，main 里是对数器，直接运行即可
// 输出：测试通过 / 出错

#include <bits/stdc++.h>
using namespace std;

const int N = 105;
int n, a[N];

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
int rnd(int l, int r) { return l + rng() % (r - l + 1); }

int brute(int num) {
    for (int i = n - 1; i >= 0; i--)
        if (a[i] <= num) return i;
    return -1;
}

// 和 findLeft 完全对称：满足条件时记答案，然后去"更想要的方向"继续找
int findRight(int num) {
    int l = 0, r = n - 1, ans = -1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (a[m] <= num) {
            ans = m;    // 满足，先保底
            l = m + 1;  // 想要更靠右的，所以去右边
        } else {
            r = m - 1;  // 太大了，去左边
        }
    }
    return ans;
}

int main() {
    const int TIMES = 200000;
    for (int t = 1; t <= TIMES; t++) {
        n = rnd(0, 30);
        for (int i = 0; i < n; i++) a[i] = rnd(1, 50);
        sort(a, a + n);
        int num = rnd(0, 51);
        // upper_bound 找的是 > num 的最左位置，它的前一个就是 <= num 的最右位置。
        // 如果 upper_bound 返回 0，减 1 正好是 -1，表示没有，不用特判。
        int stl = (int)(upper_bound(a, a + n, num) - a) - 1;
        if (findRight(num) != brute(num) || findRight(num) != stl) {
            cout << "出错了！num = " << num << "，数组：";
            for (int i = 0; i < n; i++) cout << a[i] << " ";
            cout << "\n";
            return 0;
        }
    }
    cout << "测试通过，共 " << TIMES << " 组\n";
    return 0;
}
