// 二分搜索 2：有序数组中，>= num 的最左位置（没有就返回 -1）
// 对应原库：class006/Code02_FindLeft.java
//
// 例：[1, 2, 2, 2, 5]，num = 2 → 下标 1；num = 3 → 下标 4；num = 6 → -1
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
    for (int i = 0; i < n; i++)
        if (a[i] >= num) return i;
    return -1;
}

int findLeft(int num) {
    int l = 0, r = n - 1, ans = -1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (a[m] >= num) {
            // m 满足条件，但左边可能还有更靠左的。
            // 先把 m 记下来当"保底答案"，再去左边找更好的。
            // 如果左边一个都没有，ans 就不会再变，正好就是最左的那个。
            ans = m;
            r = m - 1;
        } else {
            // m 不满足，它左边的更小，更不满足，只能去右边
            l = m + 1;
        }
    }
    // 从来没满足过，ans 还是初始值 -1，刚好表示"没有"
    return ans;
}

int main() {
    const int TIMES = 200000;
    for (int t = 1; t <= TIMES; t++) {
        n = rnd(0, 30);
        for (int i = 0; i < n; i++) a[i] = rnd(1, 50);
        sort(a, a + n);
        int num = rnd(0, 51);
        // 标准库的 lower_bound 就是找 >= num 的最左位置，区别是没找到时返回末尾 n
        int stl = lower_bound(a, a + n, num) - a;
        if (stl == n) stl = -1;
        if (findLeft(num) != brute(num) || findLeft(num) != stl) {
            cout << "出错了！num = " << num << "，数组：";
            for (int i = 0; i < n; i++) cout << a[i] << " ";
            cout << "\n";
            return 0;
        }
    }
    cout << "测试通过，共 " << TIMES << " 组\n";
    return 0;
}
