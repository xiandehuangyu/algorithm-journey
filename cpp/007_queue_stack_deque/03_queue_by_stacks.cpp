// 用两个栈实现队列
// 对应原库：class014/ConvertQueueAndStack.java 的 MyQueue
// 测试链接：https://leetcode.cn/problems/implement-queue-using-stacks/
//
// 输入：第一行 q，接下来 q 行：push x / pop / peek / empty（保证不会对空队列 pop、peek）
// 输出：除 push 外，每个操作的返回值占一行
// 样例输入：
// 6
// push 1
// push 2
// peek
// pop
// empty
// pop
// 样例输出：
// 1
// 1
// 0
// 2

#include <bits/stdc++.h>
using namespace std;

// ===== 提交区开始 =====
struct MyQueue {
    // 一个栈把顺序反过来一次，两个栈反两次，就回到了原来的顺序，也就是先进先出
    stack<int> in, out;

    // 把 in 倒进 out。两条规则缺一不可：
    // 1) out 空了才能倒。否则新来的会压在老的上面，老的反而后出，顺序就乱了
    // 2) 要倒就一次倒完。否则留在 in 底部的老数据，会比已经倒过去的更晚出来
    void move() {
        if (out.empty()) {
            while (!in.empty()) out.push(in.top()), in.pop();
        }
    }

    void push(int x) { in.push(x); }

    int pop() {
        move();
        int x = out.top();
        out.pop();
        return x;
    }

    int peek() {
        move();
        return out.top();
    }

    bool empty() { return in.empty() && out.empty(); }
    // 均摊复杂度 O(1)：每个数一辈子最多进 in 一次、出 in 一次、进 out 一次、出 out 一次
};
// ===== 提交区结束 =====

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    MyQueue que;
    while (q--) {
        string op;
        cin >> op;
        if (op == "push") {
            int x;
            cin >> x;
            que.push(x);
        } else if (op == "pop") cout << que.pop() << "\n";
        else if (op == "peek") cout << que.peek() << "\n";
        else cout << que.empty() << "\n";
    }
    return 0;
}
