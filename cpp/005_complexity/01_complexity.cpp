// 时间复杂度：几个"看代码结构会判断错"的例子
// 对应原库：class007/Complexity.java
//
// 输入：无，直接运行

#include <bits/stdc++.h>
using namespace std;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

// 例 1：只有一个 while，但它是 O(n^2) 的冒泡排序
// 把两层循环的变量 end 和 i 放到一个循环里手动控制，做的事情一点没少
void bubbleSort(vector<int>& a) {
    int end = (int)a.size() - 1, i = 0;
    while (end > 0) {
        if (a[i] > a[i + 1]) swap(a[i], a[i + 1]);
        if (i < end - 1) {
            i++;  // 这一轮还没走完
        } else {
            end--;  // 这一轮走完了，最大值已归位，开始下一轮
            i = 0;
        }
    }
}

int main() {
    cout << "===== 1. 一个循环的冒泡排序，仍然是 O(n^2) =====\n";
    vector<int> a = {64, 31, 78, 0, 5, 7, 103};
    bubbleSort(a);
    for (int x : a) cout << x << " ";
    cout << "\n";

    cout << "===== 2. 带随机的流程，要看期望复杂度 =====\n";
    // 生成长度为 n、值在 0~v-1、相邻两数不相等的数组：抽到和前一个一样的就重抽。
    // 最坏情况是一直抽到相同的，永远停不下来，所以谈"最坏"没有意义。
    // 每次抽中"不同的"概率是 (v-1)/v，平均抽 v/(v-1) 次就行，v=4 时约 1.33 次，
    // 所以期望复杂度是 O(n)。
    const int n = 10, v = 4;
    long long tries = 0;
    vector<int> b(n);
    b[0] = rng() % v;
    for (int i = 1; i < n; i++) {
        do b[i] = rng() % v, tries++; while (b[i] == b[i - 1]);
    }
    for (int x : b) cout << x << " ";
    cout << "\n生成后面 " << n - 1 << " 个数一共抽了 " << tries << " 次\n";

    cout << "===== 3. 动态数组扩容，均摊 O(1) =====\n";
    // C++ 的动态数组是 vector（对应 Java 的 ArrayList）。
    // capacity 是实际申请的空间，装满才扩容，看看它多久才扩一次
    vector<int> vec;
    size_t cap = vec.capacity();
    int grow = 0;
    long long copied = 0;
    for (int i = 0; i < 1000000; i++) {
        if (vec.size() == vec.capacity()) copied += vec.size();  // 扩容要把老数据搬过去
        vec.push_back(i);
        if (vec.capacity() != cap) {
            cap = vec.capacity();
            grow++;
        }
    }
    cout << "加入 1000000 个数，只扩容了 " << grow << " 次，搬运总数 " << copied
         << "，平均每次加入搬 " << (double)copied / 1000000 << " 个\n";

    cout << "===== 4. 都是两层 for，次数差了约 1000 倍 =====\n";
    // 用 volatile 是为了防止编译器发现循环没用，直接优化掉，测不出时间
    const int M = 20000;
    volatile int sink = 0;

    long long cnt1 = 0;
    auto t0 = chrono::steady_clock::now();
    for (int i = 1; i <= M; i++)
        for (int j = i; j <= M; j += i) sink = j, cnt1++;  // M/1 + M/2 + ... + M/M，O(n log n)
    auto t1 = chrono::steady_clock::now();

    long long cnt2 = 0;
    for (int i = 1; i <= M; i++)
        for (int j = i; j <= M; j++) sink = j, cnt2++;  // M + (M-1) + ... + 1，O(n^2)
    auto t2 = chrono::steady_clock::now();

    cout << "n = " << M << "\n";
    cout << "j += i（调和级数）：" << cnt1 << " 次，"
         << chrono::duration<double, milli>(t1 - t0).count() << " 毫秒\n";
    cout << "j++   （等差数列）：" << cnt2 << " 次，"
         << chrono::duration<double, milli>(t2 - t1).count() << " 毫秒\n";
    return 0;
}
