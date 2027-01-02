// 【热身】同一份排序代码，从 Java 翻译成 C++ 是什么样子
// 对应原库：class001/LanguageConversion.java
// 相关题目：https://leetcode.cn/problems/sort-an-array/
//
// 现在看不懂排序的思路完全没关系，第 11、12、13 章会分别细讲。
// 这里只感受一件事：思路不变，换语言只是换"写法"。
//
// 输入：第一行 n，第二行 n 个整数
// 输出：三行，依次是归并排序、随机快排、堆排序的结果（三行应该完全一样）
// 样例输入：
// 5
// 5 2 3 1 2
// 样例输出：
// 1 2 2 3 5
// 1 2 2 3 5
// 1 2 2 3 5

#include <bits/stdc++.h>
using namespace std;

// 竞赛习惯：按题目给的最大数据量，把数组开成全局的，并且多开几个位置防越界。
// 为什么开全局？1) 全局数组自动清零；2) 局部大数组会撑爆栈空间，全局不会。
const int N = 100005;

int n;
int src[N];   // 原始数据，每次排序前从这里复制一份
int a[N];     // 真正被排序的数组
int help[N];  // 归并排序要用的辅助数组

// 对应 Java 的 Math.random()。mt19937 是 C++ 里又快又好的随机数生成器
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

// ---------- 归并排序（第 11 章） ----------
void mergeRange(int l, int m, int r) {
    int i = l, p1 = l, p2 = m + 1;
    while (p1 <= m && p2 <= r) help[i++] = a[p1] <= a[p2] ? a[p1++] : a[p2++];
    while (p1 <= m) help[i++] = a[p1++];
    while (p2 <= r) help[i++] = a[p2++];
    for (i = l; i <= r; i++) a[i] = help[i];
}

void mergeSort() {
    for (int step = 1; step < n; step <<= 1) {
        for (int l = 0; l + step < n; l += step << 1) {
            // l+step < n 保证了右半组至少有一个数，否则这一组不用合并
            mergeRange(l, l + step - 1, min(l + (step << 1) - 1, n - 1));
        }
    }
}

// ---------- 随机快速排序（第 12 章） ----------
int first_, last_;  // 等于 x 的区域的左右边界

void split3(int l, int r, int x) {
    first_ = l, last_ = r;
    for (int i = l; i <= last_;) {
        if (a[i] == x) i++;
        else if (a[i] < x) swap(a[first_++], a[i++]);
        else swap(a[i], a[last_--]);
    }
}

void quickSort(int l, int r) {
    if (l >= r) return;
    split3(l, r, a[l + rng() % (r - l + 1)]);
    // 全局变量会被下一层递归改掉，所以先存到局部变量里
    int lo = first_, hi = last_;
    quickSort(l, lo - 1);
    quickSort(hi + 1, r);
}

// ---------- 堆排序（第 13 章） ----------
void heapify(int i, int size) {
    int l = i * 2 + 1;
    while (l < size) {
        int best = l + 1 < size && a[l + 1] > a[l] ? l + 1 : l;
        if (a[best] <= a[i]) break;
        swap(a[best], a[i]);
        i = best;
        l = i * 2 + 1;
    }
}

void heapSort() {
    for (int i = n - 1; i >= 0; i--) heapify(i, n);
    for (int size = n; size > 1;) {
        swap(a[0], a[--size]);
        heapify(0, size);
    }
}

void print() {
    for (int i = 0; i < n; i++) cout << a[i] << " \n"[i == n - 1];
    // " \n"[i == n-1]：不是最后一个就输出空格，是最后一个就输出换行。
    // 字符串字面量本身就是字符数组，下标 0 是空格，下标 1 是换行。
}

int main() {
    // 竞赛开场两行：关掉 C++ 流和 C 流的同步，让 cin/cout 变快（原因见第 09 章）
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 0; i < n; i++) cin >> src[i];

    copy(src, src + n, a);
    mergeSort();
    print();

    copy(src, src + n, a);
    quickSort(0, n - 1);
    print();

    copy(src, src + n, a);
    heapSort();
    print();
    return 0;
}
