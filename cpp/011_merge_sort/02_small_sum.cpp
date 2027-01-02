// 归并分治 1：小和问题
// 对应原库：class022/Code01_SmallSum1.java、class022/Code01_SmallSum2.java
// 测试链接：https://www.nowcoder.com/practice/edfe05a1d45c4ea89101d936cac32469 （整个文件直接提交）
//
// 每个数左边所有"小于等于它"的数加起来，再把所有位置的结果加起来，就是小和。
// 例：[1,3,5,2,4,6] → 0 + 1 + (1+3) + 1 + (1+3+2) + (1+3+5+2+4) = 27
//
// 输入：第一行 n，第二行 n 个整数（可能有多组，读到文件结束）
// 输出：小和
// 样例输入：
// 6
// 1 3 5 2 4 6
// 样例输出：
// 27

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
int n, a[N], help[N];

// 前提：a[l..m] 有序，a[m+1..r] 有序
// 返回：右边每个数，和左边所有数配对产生的小和。并且让 a[l..r] 整体有序
long long merge_(int l, int m, int r) {
    // 第一部分：统计。
    // 关键：左右都有序，所以右边的 j 往后走（数变大），左边能算进来的只会变多，
    // i 不用每次从头开始，只往右走，总共 O(r-l+1) 步就统计完了。
    // 如果没有"有序"这个条件，每个 j 都要把左边扫一遍，就退化成 O(n^2) 了。
    long long ans = 0, sum = 0;  // sum：左边目前 <= a[j] 的所有数之和
    for (int j = m + 1, i = l; j <= r; j++) {
        while (i <= m && a[i] <= a[j]) sum += a[i++];
        ans += sum;
    }
    // sum 也用 long long：1e5 个数的和，数值稍大一点就会超过 int

    // 第二部分：普通的归并，一个字都不用改，为上一层提供"有序"这个条件
    int i = l, p1 = l, p2 = m + 1;
    while (p1 <= m && p2 <= r) help[i++] = a[p1] <= a[p2] ? a[p1++] : a[p2++];
    while (p1 <= m) help[i++] = a[p1++];
    while (p2 <= r) help[i++] = a[p2++];
    for (i = l; i <= r; i++) a[i] = help[i];
    return ans;
}

// 整体的小和 = 左半内部的 + 右半内部的 + 跨左右的。
// 任何一对 (i, j) 恰好属于这三类中的一类，所以不会漏，也不会重复
long long smallSum(int l, int r) {
    if (l >= r) return 0;
    int m = l + (r - l) / 2;
    // C++ 不规定 a + b 谁先算，但是 merge_ 必须最后执行，所以一定要分开写！
    // Java 规定了从左到右，原库才能写成一行 smallSum(...) + smallSum(...) + merge(...)
    long long ans = smallSum(l, m);
    ans += smallSum(m + 1, r);
    ans += merge_(l, m, r);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n) {
        for (int i = 0; i < n; i++) cin >> a[i];
        cout << smallSum(0, n - 1) << "\n";
    }
    return 0;
}
