// 堆结构和堆排序
// 对应原库：class025/Code01_HeapSort.java、class025/Code02_HeapSort.java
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

// 堆 = 用数组表示的完全二叉树。下标 i 的：
//   父亲 (i-1)/2，左孩子 2i+1，右孩子 2i+2
// 大根堆：每个节点都 >= 自己的孩子，所以 a[0] 是最大值
const int N = 100005;
int n, a[N];

// 向上调整：i 位置来了一个新数，比父亲大就和父亲交换，一直往上，直到不比父亲大
void heapInsert(int i) {
    // 为什么没有判断 i > 0？i 是 0 时，(0-1)/2 在 C++ 里等于 0（向 0 取整），
    // 变成 a[0] > a[0]，不成立，循环自动停下
    while (a[i] > a[(i - 1) / 2]) {
        swap(a[i], a[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// 向下调整：i 位置的数变小了，和更大的那个孩子比，比不过就交换，一直往下
// size 是堆的大小，也就是只有 a[0..size-1] 属于堆，后面的不归堆管
void heapify(int i, int size) {
    int l = i * 2 + 1;
    while (l < size) {  // 左孩子都没有，右孩子一定也没有，就停
        // 选出更大的那个孩子。为什么一定要选更大的？
        // 它要上来当父亲，必须压得住另一个孩子，否则换完之后仍然不是大根堆
        int best = l + 1 < size && a[l + 1] > a[l] ? l + 1 : l;
        if (a[best] <= a[i]) break;  // 孩子都不比自己大，已经满足要求
        swap(a[best], a[i]);
        i = best;
        l = i * 2 + 1;
    }
}

// 写法一：从上往下建堆，一个一个加入，O(n log n)
void heapSort1() {
    for (int i = 0; i < n; i++) heapInsert(i);
    for (int size = n; size > 1;) {
        swap(a[0], a[--size]);
        heapify(0, size);
    }
}

// 写法二：从下往上建堆，O(n)，更快
void heapSort2() {
    // 为什么从下往上只要 O(n)？
    // 树的下面节点多、上面节点少。从下往上时，节点最多的底层只需要往下走 0~1 步，
    // 只有很少的上层节点要走很远；从上往下则相反，节点最多的底层要往上走最远
    for (int i = n - 1; i >= 0; i--) heapify(i, n);
    // 建好之后，堆顶是最大值：把它换到最后一格，堆的大小减 1，这一格就定下来了；
    // 换上来的数往往比较小，从堆顶往下调整，恢复成大根堆，再重复
    for (int size = n; size > 1;) {
        swap(a[0], a[--size]);
        heapify(0, size);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];
    // heapSort1();
    heapSort2();
    for (int i = 0; i < n; i++) cout << a[i] << " \n"[i == n - 1];
    return 0;
}
