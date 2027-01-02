// 基数排序：不比较大小的排序
// 对应原库：class028/Code01_RadixSort.java、class028/Code02_RadixSort.java
// 测试链接：
//   https://www.luogu.com.cn/problem/P1177 （整个文件直接提交）
//   https://leetcode.cn/problems/sort-an-array/ （填函数风格，算法相同）
//
// 输入：第一行 n，第二行 n 个整数（可以有负数）
// 输出：从小到大排好序，空格隔开
// 样例输入：
// 5
// 4 2 4 5 1
// 样例输出：
// 1 2 4 4 5

#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
const int BASE = 10;  // 用几进制来拆，可以随便改。换成 256 或 65536 会更快，因为轮数变少

int n;
// 用 long long：下面要减去最小值，如果最小值是很大的负数，相减的结果会超过 int
long long a[N], help[N];
int cnt[BASE];

// x 在 BASE 进制下有几位，决定要做几轮
int bits(long long x) {
    int ans = 0;
    while (x > 0) ans++, x /= BASE;
    return ans;
}

// 要求 a 中没有负数
void radixSort(int rounds) {
    // offset 是当前处理的位：1 表示个位，10 表示十位，100 表示百位……
    // 为什么从低位开始？后处理的影响更大。先按个位排好，再按十位排；
    // 十位相同的，会保持之前按个位排好的顺序。所以最后处理的必须是最重要的最高位
    long long offset = 1;
    while (rounds--) {
        fill(cnt, cnt + BASE, 0);
        // 取某一位：先除以 offset，把想要的那一位移到个位，再 % BASE 取出来
        for (int i = 0; i < n; i++) cnt[a[i] / offset % BASE]++;
        // 变成前缀和：cnt[d] = 这一位 <= d 的数有几个。
        // 于是这一位是 d 的数，应该放在 help 的 [cnt[d-1], cnt[d]-1] 这个范围
        for (int d = 1; d < BASE; d++) cnt[d] += cnt[d - 1];
        // 为什么一定要从右往左遍历？
        // 每次都是放在自己范围的最后一格（先减 1 再放），所以靠右的先放、放在靠右的位置，
        // 这样这一位相同的数，前后顺序不变（稳定）。从左往右就会把上一轮的结果弄反
        for (int i = n - 1; i >= 0; i--) help[--cnt[a[i] / offset % BASE]] = a[i];
        copy(help, help + n, a);
        offset *= BASE;
    }
    // 用前缀和分区，只要一个 cnt 数组和一个 help 数组，不用真的准备 10 个桶
}

void solve() {
    if (n == 0) return;
    // 负数取余会得到负数下标，所以先把所有数减去最小值，平移成非负数，最后再加回来
    long long mn = *min_element(a, a + n);
    for (int i = 0; i < n; i++) a[i] -= mn;
    radixSort(bits(*max_element(a, a + n)));
    for (int i = 0; i < n; i++) a[i] += mn;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    solve();
    for (int i = 0; i < n; i++) cout << a[i] << " \n"[i == n - 1];
    return 0;
}
