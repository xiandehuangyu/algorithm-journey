// 设计循环双端队列：两头都能进、都能出
// 对应原库：class016/CircularDeque.java
// 测试链接：https://leetcode.cn/problems/design-circular-deque/
//
// 输入：第一行 k q（容量、操作数），接下来 q 行：
//   insertFront x / insertLast x / deleteFront / deleteLast / getFront / getRear / isEmpty / isFull
// 输出：每个操作的返回值占一行（true/false 用 1/0 表示）
// 样例输入：
// 3 9
// insertLast 1
// insertLast 2
// insertFront 3
// insertFront 4
// getRear
// isFull
// deleteLast
// insertFront 4
// getFront
// 样例输出：
// 1
// 1
// 1
// 0
// 2
// 1
// 1
// 1
// 4

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区1开始（提交时把名字改成 MyCircularDeque） =====
struct MyCircularDeque1 {
    // 直接用标准库的 deque，对应 Java 的 LinkedList 当 Deque 用
    deque<int> dq;
    int limit;
    MyCircularDeque1(int k) : limit(k) {}

    bool isEmpty() { return dq.empty(); }
    bool isFull() { return (int)dq.size() == limit; }
    bool insertFront(int x) { return isFull() ? false : (dq.push_front(x), true); }
    bool insertLast(int x) { return isFull() ? false : (dq.push_back(x), true); }
    bool deleteFront() { return isEmpty() ? false : (dq.pop_front(), true); }
    bool deleteLast() { return isEmpty() ? false : (dq.pop_back(), true); }
    int getFront() { return isEmpty() ? -1 : dq.front(); }
    int getRear() { return isEmpty() ? -1 : dq.back(); }
};
// ===== 提交区1结束 =====

// ===== 提交区2开始（提交时把名字改成 MyCircularDeque） =====
struct MyCircularDeque2 {
    vector<int> q;
    // 注意和 02_circular_queue 的区别：这里 l、r 都直接指着有效元素（左闭右闭），
    // 因为两头地位对等，l 是最左的元素，r 是最右的元素，左右写法对称，更好记
    int l = 0, r = 0, cnt = 0, limit;
    MyCircularDeque2(int k) : q(k), limit(k) {}

    // 环上往左、往右走一步，单独写成函数，后面就不会写错
    int L(int i) { return i == 0 ? limit - 1 : i - 1; }
    int R(int i) { return i == limit - 1 ? 0 : i + 1; }

    bool isEmpty() { return cnt == 0; }
    bool isFull() { return cnt == limit; }

    bool insertFront(int x) {
        if (isFull()) return false;
        // 空的时候为什么要特殊处理？左闭右闭的写法里，只有一个元素时 l == r。
        // 如果空的时候也只移动 l，那么 l 和 r 就不会指向同一格，r 会指着一个无效位置
        if (isEmpty()) l = r = 0;
        else l = L(l);
        q[l] = x;
        cnt++;
        return true;
    }

    bool insertLast(int x) {
        if (isFull()) return false;
        if (isEmpty()) l = r = 0;
        else r = R(r);
        q[r] = x;
        cnt++;
        return true;
    }

    bool deleteFront() {
        if (isEmpty()) return false;
        l = R(l);  // 左边界往里缩
        cnt--;
        return true;
    }

    bool deleteLast() {
        if (isEmpty()) return false;
        r = L(r);  // 右边界往里缩
        cnt--;
        return true;
    }

    int getFront() { return isEmpty() ? -1 : q[l]; }
    int getRear() { return isEmpty() ? -1 : q[r]; }
};
// ===== 提交区2结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k, q;
    cin >> k >> q;
    MyCircularDeque1 d1(k);
    MyCircularDeque2 d2(k);
    while (q--) {
        string op;
        cin >> op;
        int x, r1, r2;
        if (op == "insertFront") cin >> x, r1 = d1.insertFront(x), r2 = d2.insertFront(x);
        else if (op == "insertLast") cin >> x, r1 = d1.insertLast(x), r2 = d2.insertLast(x);
        else if (op == "deleteFront") r1 = d1.deleteFront(), r2 = d2.deleteFront();
        else if (op == "deleteLast") r1 = d1.deleteLast(), r2 = d2.deleteLast();
        else if (op == "getFront") r1 = d1.getFront(), r2 = d2.getFront();
        else if (op == "getRear") r1 = d1.getRear(), r2 = d2.getRear();
        else if (op == "isEmpty") r1 = d1.isEmpty(), r2 = d2.isEmpty();
        else r1 = d1.isFull(), r2 = d2.isFull();
        assert(r1 == r2);  // 两种实现互相验证
        cout << r2 << "\n";
    }
    return 0;
}
