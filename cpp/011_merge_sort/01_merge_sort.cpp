// 归并排序：递归版 + 非递归版
// 对应原库：class021/Code01_MergeSort.java、class021/Code02_MergeSort.java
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
int n, a[N], help[N];

// 前提：a[l..m] 有序，a[m+1..r] 有序。结果：a[l..r] 整体有序
void merge_(int l, int m, int r) {
    int i = l, p1 = l, p2 = m + 1;
    // 两堆各自排好的牌，每次比较两堆最上面的那张，谁小拿谁
    // 相等时先拿左边的（用 <= 而不是 <），相同的数就能保持原来的先后顺序，所以归并排序是稳定的
    while (p1 <= m && p2 <= r) help[i++] = a[p1] <= a[p2] ? a[p1++] : a[p2++];
    // 到这里一定有一堆拿完了，另一堆剩下的直接照搬。下面两个 while 只会有一个真正执行
    while (p1 <= m) help[i++] = a[p1++];
    while (p2 <= r) help[i++] = a[p2++];
    // 为什么需要 help 数组？如果直接写回 a，会把还没比较的数覆盖掉
    for (i = l; i <= r; i++) a[i] = help[i];
}
// 名字带下划线，是因为标准库里已经有 std::merge，避免混淆

// 递归版：先让左右两半各自有序，再合并。
// T(n) = 2 * T(n/2) + O(n)，由 master 公式得 O(n log n)
void mergeSort1(int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort1(l, m);
    mergeSort1(m + 1, r);
    merge_(l, m, r);
}

// 非递归版：递归是从大拆到小，再从小合到大；既然最后都是从小往上合，那就直接从小开始。
// step 是"已经有序的小段长度"：1、2、4、8 ……
void mergeSort2() {
    for (int step = 1; step < n; step <<= 1) {
        for (int l = 0; l < n;) {
            int m = l + step - 1;    // 左段的结尾
            if (m + 1 >= n) break;   // 右段一个数都没有，这组本来就有序，不用合并
            int r = min(l + (step << 1) - 1, n - 1);  // 右段可能不够长，不能超过数组末尾
            merge_(l, m, r);
            l = r + 1;  // 下一组
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    // mergeSort1(0, n - 1);
    mergeSort2();  // 两个用哪个都行
    for (int i = 0; i < n; i++) cout << a[i] << " \n"[i == n - 1];
    return 0;
}
