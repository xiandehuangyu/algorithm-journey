// 最多线段重合问题（手写堆版本）
// 对应原库：class027/Code02_MaxCover.java 的 main、compute 部分
// 测试链接：https://www.nowcoder.com/practice/1ae8d0b6bb4e4bcdbf64ec491f63fc37 （整个文件直接提交）
//
// 给 n 条线段，问最多有多少条线段重合在一起。只有端点碰到（如 [1,4] 和 [4,5]）不算重合
//
// 输入：第一行 n，接下来 n 行每行 开始 结束（可能有多组，读到文件结束）
// 输出：最多的重合数
// 样例输入：
// 3
// 1 2
// 2 3
// 1 3
// 样例输出：
// 2

#include <bits/stdc++.h>
using namespace std;

const int N = 10005;
int n;
pair<int, int> line_[N];  // first 开始，second 结束

// 手写小根堆，把第 13 章大根堆里的大于小于反过来即可。
// 竞赛里绝大多数时候直接用 priority_queue；这里手写一遍，是为了巩固堆的两个核心操作
int heap[N], sz;  // 不能叫 size：标准库里有 std::size，全局变量重名会编译报错

void push(int x) {
    int i = sz++;
    heap[i] = x;  // 新数放在最后，然后往上调整
    while (heap[i] < heap[(i - 1) / 2]) {
        swap(heap[i], heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void pop() {
    // 不能直接删掉堆顶，会留下一个洞。把最后一个数换上来补洞，再往下调整
    swap(heap[0], heap[--sz]);
    int i = 0, l = 1;
    while (l < sz) {
        int best = l + 1 < sz && heap[l + 1] < heap[l] ? l + 1 : l;
        if (heap[best] >= heap[i]) break;
        swap(heap[best], heap[i]);
        i = best;
        l = i * 2 + 1;
    }
}

int compute() {
    // 关键观察：重合最多的那一段，它的左边界一定是某条线段的"开始"。
    // 所以只要对每条线段的开始位置，数一下有多少条线段盖住了它，取最大值。
    //
    // 按开始位置排序后依次处理，相当于一根竖线从左往右扫：
    // 堆里放的是"还没结束的线段"的结束位置。来了一条新线段，
    // 先把在它开始之前就结束的踢掉，剩下的全都盖住了它的开始位置，个数就是堆的大小
    sz = 0;  // 多组数据，每组要把堆清空
    sort(line_, line_ + n);  // pair 默认先比 first，正好就是按开始位置排
    int ans = 0;
    for (int i = 0; i < n; i++) {
        // <= 而不是 <：端点相接不算重合，所以结束位置等于新的开始位置，也要踢掉
        while (sz && heap[0] <= line_[i].first) pop();
        push(line_[i].second);
        ans = max(ans, sz);
    }
    return ans;
    // 每条线段最多进堆一次、出堆一次，总共 O(n log n)
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> n) {
        for (int i = 0; i < n; i++) cin >> line_[i].first >> line_[i].second;
        cout << compute() << "\n";
    }
    return 0;
}
