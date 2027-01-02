// 数据流的中位数：数字一个一个地来，随时能问当前所有数字的中位数
// 对应原库：class035/Code05_MedianFinder.java
// 测试链接：https://leetcode.cn/problems/find-median-from-data-stream/
//
// 输入：第一行 q；接下来 q 行：add x / median（保证 median 时至少有一个数）
// 输出：每个 median 输出一行，保留一位小数
// 样例输入：
// 5
// add 1
// add 2
// median
// add 3
// median
// 样例输出：
// 1.5
// 2.0

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
struct MedianFinder {
    // 小的一半放大根堆，大的一半放小根堆，两个堆顶就是最中间的两个数。
    // C++ 的 priority_queue 默认是大根堆，和 Java 相反；小根堆要写 greater
    priority_queue<int> lo;                             // 小的一半，堆顶是其中最大的
    priority_queue<int, vector<int>, greater<int>> hi;  // 大的一半，堆顶是其中最小的
    // 一直保持：lo 和 hi 一样多，或者 lo 多一个。这样总数是奇数时，中位数一定在 lo 的堆顶

    void addNum(int num) {
        if (lo.empty() || num <= lo.top()) lo.push(num);
        else hi.push(num);
        // 加了一个数，两边可能不平衡了，最多挪一个就能恢复。
        // 注意 size() 是无符号数，写成 lo.size() - hi.size() < 0 永远不成立，所以把减法改成加法来比较
        if (lo.size() > hi.size() + 1) hi.push(lo.top()), lo.pop();
        else if (lo.size() < hi.size()) lo.push(hi.top()), hi.pop();
    }

    double findMedian() {
        if (lo.size() > hi.size()) return lo.top();
        return (lo.top() + hi.top()) / 2.0;  // 写 2.0 而不是 2，否则是整数除法，1.5 会变成 1
    }
};
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    MedianFinder m;
    cout << fixed << setprecision(1);
    while (q--) {
        string op;
        int x;
        cin >> op;
        if (op == "add") cin >> x, m.addNum(x);
        else cout << m.findMedian() << "\n";
    }
    return 0;
}
