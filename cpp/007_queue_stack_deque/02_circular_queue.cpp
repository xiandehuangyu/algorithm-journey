// 设计循环队列（环形队列）
// 对应原库：class013/QueueStackAndCircularQueue.java 的 MyCircularQueue
// 测试链接：https://leetcode.cn/problems/design-circular-queue/
//
// 输入：第一行 k q（容量、操作数），接下来 q 行，每行一个操作：
//   enQueue x / deQueue / Front / Rear / isEmpty / isFull
// 输出：每个操作的返回值占一行（true/false 用 1/0 表示）
// 样例输入：
// 3 10
// enQueue 1
// enQueue 2
// enQueue 3
// enQueue 4
// Rear
// isFull
// deQueue
// enQueue 4
// Rear
// Front
// 样例输出：
// 1
// 1
// 1
// 0
// 3
// 1
// 1
// 1
// 4
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
struct MyCircularQueue {
    vector<int> q;
    int l, r, cnt, limit;  // l 队头位置，r 下一个空位，cnt 当前个数，limit 容量

    MyCircularQueue(int k) : q(k), l(0), r(0), cnt(0), limit(k) {}

    // 为什么专门用一个 cnt 记个数？
    // 环形结构里，空的时候 l == r，满的时候也是 l == r，光看 l 和 r 分不清。
    // 多记一个个数，空就是 0，满就是 limit，不需要任何技巧。
    bool isEmpty() { return cnt == 0; }
    bool isFull() { return cnt == limit; }

    bool enQueue(int x) {
        if (isFull()) return false;
        q[r] = x;
        // 走到最后一格，下一步绕回 0。等价于 (r + 1) % limit，但取模比判断慢一些
        r = r == limit - 1 ? 0 : r + 1;
        cnt++;
        return true;
    }

    bool deQueue() {
        if (isEmpty()) return false;
        // 不用真的清除数据，l 移走之后，那一格以后会被新数据覆盖
        l = l == limit - 1 ? 0 : l + 1;
        cnt--;
        return true;
    }

    int Front() { return isEmpty() ? -1 : q[l]; }

    int Rear() {
        if (isEmpty()) return -1;
        // r 指的是空位，队尾是它的前一格。r 是 0 的话，前一格就是最后一格
        return q[r == 0 ? limit - 1 : r - 1];
    }
};
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k, q;
    cin >> k >> q;
    MyCircularQueue que(k);
    while (q--) {
        string op;
        cin >> op;
        if (op == "enQueue") {
            int x;
            cin >> x;
            cout << que.enQueue(x) << "\n";
        } else if (op == "deQueue") cout << que.deQueue() << "\n";
        else if (op == "Front") cout << que.Front() << "\n";
        else if (op == "Rear") cout << que.Rear() << "\n";
        else if (op == "isEmpty") cout << que.isEmpty() << "\n";
        else cout << que.isFull() << "\n";
    }
    return 0;
}
