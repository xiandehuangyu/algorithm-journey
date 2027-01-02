// 随机快速排序：经典版（不推荐）+ 荷兰国旗改进版（推荐）
// 对应原库：class023/Code01_QuickSort.java、class023/Code02_QuickSort.java
// 测试链接：
//   https://www.luogu.com.cn/problem/P1177 （整个文件直接提交）
//   https://leetcode.cn/problems/sort-an-array/ （填函数风格，算法相同）
//
// 输入：第一行 n，第二行 n 个整数
// 输出：从小到大排好序，空格隔开
// 样例输入：
// 5
// 4 2 4 5 1
// 样例输出：
// 1 2 4 4 5

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, a[N];

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

// ---------- 经典版 ----------
// 把 a[l..r] 划分成：<= x 的在左，> x 的在右，并且让左边区域的最后一个数恰好是 x
// 返回这个 x 的位置，它已经站在了最终该在的位置上
int partition1(int l, int r, int x) {
    int p = l;       // a[l..p-1] 是 <= x 的区域
    int xi = l;      // 记住区域里某一个 x 在哪，最后要把它换到区域末尾
    for (int i = l; i <= r; i++) {
        if (a[i] <= x) {
            swap(a[p], a[i]);  // 把它收进左边区域
            if (a[p] == x) xi = p;
            p++;
        }
    }
    swap(a[xi], a[p - 1]);
    return p - 1;
}

// 为什么不推荐？每次只能确定 1 个数的位置。
// 如果数组里全是相同的数，每次划分都是"左边 n-1 个，右边 0 个"，
// 递归深度变成 n，时间 O(n^2)，还可能爆栈，随机也救不了
void quickSort1(int l, int r) {
    if (l >= r) return;
    int mid = partition1(l, r, a[l + rng() % (r - l + 1)]);
    quickSort1(l, mid - 1);
    quickSort1(mid + 1, r);
}

// ---------- 改进版 ----------
int first_, last_;  // 划分结束后，a[first_..last_] 全是 x

// 荷兰国旗问题：把 a[l..r] 划分成三段 < x、== x、> x
void partition2(int l, int r, int x) {
    first_ = l, last_ = r;
    // 过程中始终保持：
    //   a[l .. first_-1]  < x
    //   a[first_ .. i-1] == x
    //   a[i .. last_]     还没看
    //   a[last_+1 .. r]   > x
    int i = l;
    while (i <= last_) {
        if (a[i] == x) {
            i++;
        } else if (a[i] < x) {
            // 换过来的 a[first_] 是已经看过的（等于 x），所以 i 可以放心往前走
            swap(a[first_++], a[i++]);
        } else {
            // 换过来的 a[last_] 是还没看过的，所以 i 不能动，下一轮要继续检查它
            swap(a[i], a[last_--]);
        }
    }
}

void quickSort2(int l, int r) {
    if (l >= r) return;
    // 为什么要随机选？固定选最左或最右，出题人造一个有序数组就能让它变成 O(n^2)。
    // 随机之后，没有哪一组数据能稳定卡住它，期望复杂度 O(n log n)
    partition2(l, r, a[l + rng() % (r - l + 1)]);
    // first_、last_ 是全局变量，下面递归时会被改掉，要先存一份
    int lo = first_, hi = last_;
    quickSort2(l, lo - 1);
    quickSort2(hi + 1, r);  // 中间等于 x 的一整段都已就位，不再参与
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    // quickSort1(0, n - 1);
    quickSort2(0, n - 1);
    for (int i = 0; i < n; i++) cout << a[i] << " \n"[i == n - 1];
    return 0;
}
