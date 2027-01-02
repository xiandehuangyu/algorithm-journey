// 选择排序、冒泡排序、插入排序
// 对应原库：class004/SelectBubbleInsert.java
//
// 输入：第一行 n，第二行 n 个整数
// 输出：三行，依次是选择、冒泡、插入排序的结果
// 样例输入：
// 5
// 5 2 3 1 2
// 样例输出：
// 1 2 2 3 5
// 1 2 2 3 5
// 1 2 2 3 5
//
// 三个都是 O(n^2)，n 在 1e4 左右以内能用，再大要换第 11~13 章的排序（或直接 std::sort）

#include <bits/stdc++.h>
using namespace std;

const int N = 10005;
int n, src[N], a[N];

// 选择排序：每一轮从"还没排好的部分"选出最小的，放到这部分的最前面
void selectionSort() {
    // 为什么到 n-2 就停？前 n-1 个都放好了，最后一个自然就是最大的
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (a[j] < a[minIdx]) minIdx = j;
        }
        // 只记下标、最后换一次，而不是边找边换，这样每轮最多交换 1 次
        swap(a[i], a[minIdx]);
    }
}

// 冒泡排序：相邻两个数比较，大的往右换。一轮下来，最大的数一定"滚"到最右边
void bubbleSort() {
    for (int end = n - 1; end > 0; end--) {
        // 每一轮结束后 end 位置就定了，下一轮不用再管它，所以 end--
        for (int i = 0; i < end; i++) {
            // 用 > 而不是 >=：相等时不交换，相同的数就能保持原来的先后顺序（稳定性）
            if (a[i] > a[i + 1]) swap(a[i], a[i + 1]);
        }
    }
}

// 插入排序：像打牌理牌，左手的牌始终有序，新抓一张就往左滑到合适的位置
void insertionSort() {
    for (int i = 1; i < n; i++) {
        // j 从 i-1 往左走，只要左边的数更大就交换。
        // j >= 0 必须写在前面：&& 有短路，先确认下标合法，才能去访问 a[j]
        for (int j = i - 1; j >= 0 && a[j] > a[j + 1]; j--) swap(a[j], a[j + 1]);
    }
}

void print() {
    for (int i = 0; i < n; i++) cout << a[i] << " \n"[i == n - 1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 0; i < n; i++) cin >> src[i];

    copy(src, src + n, a), selectionSort(), print();
    copy(src, src + n, a), bubbleSort(), print();
    copy(src, src + n, a), insertionSort(), print();
    return 0;
}
